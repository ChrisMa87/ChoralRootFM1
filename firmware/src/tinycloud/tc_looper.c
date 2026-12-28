/* SPDX-License-Identifier: GPL-3.0-only
 * TinyOS 3.4 — MPC-Synced Dual-Slot MIDI Chord-Looper (Part A <-> Part B)
 * Two static 768-event slots (~9.2 KiB in .bss, 0 B audio RAM) on 96 PPQN grid.
 * Looper voices play on TC_SRC_LOOP, completely isolated from TC_SRC_LIVE / TC_SRC_ARP. */

#define TC_LOOP_MAX_EV 768u
enum { TC_LP_EMPTY = 0, TC_LP_ARM_REC, TC_LP_REC, TC_LP_PLAY, TC_LP_OVERDUB, TC_LP_STOPPED };
enum { TC_LEV_OFF = 0, TC_LEV_ON = 1, TC_LEV_AT = 2 };

typedef struct {
    uint16_t tick;      /* 0..len_ticks-1 (96 PPQN -> 384 ticks/bar, max 8 bars = 3072) */
    uint8_t  type;      /* TC_LEV_OFF / ON / AT */
    uint8_t  note;      /* MIDI note 0..127 */
    uint8_t  vel;       /* velocity 0..127 or AT 0..127 */
    uint8_t  world;     /* recorded instrument id (0..23) for Multi-Timbral looping! */
    uint8_t  take_id;   /* 1=base take, 2+=overdub takes for non-destructive undo */
    uint8_t  pad;
} tc_lev_t;

typedef struct {
    tc_lev_t ev[TC_LOOP_MAX_EV]; /* 768 * 8 = 6,144 B per slot -> 12,288 B total in .bss */
    uint16_t count;
    uint16_t len_ticks;      /* 384 * bars */
    uint16_t pos_tick;       /* 0..len_ticks-1 */
    uint16_t rec_elapsed;    /* ticks since REC started */
    uint8_t  state;          /* TC_LP_* */
    uint8_t  bars;           /* 1, 2, 4, 8 */
    uint8_t  cur_bar;        /* 1..bars */
    uint8_t  cur_take;       /* active recording/overdub take id */
    uint8_t  max_take;       /* highest take id present in slot */
    uint8_t  snap_color;     /* timbre snapshot captured at REC/OVERDUB */
    uint8_t  snap_alive;
    uint8_t  snap_layer;
    uint8_t  snap_mallet;
    uint8_t  snap_trem;
} tc_loop_slot_t;

static struct {
    tc_loop_slot_t slot[2];
    uint8_t  active_slot;    /* 0 = A, 1 = B */
    uint8_t  pending_slot;   /* != active_slot while Bar-1 switch armed */
    uint8_t  at_div;         /* thinned AT recorder */
    uint8_t  prev_ext_play;
    int16_t  loop_at_q15;    /* played-back aftertouch */
    uint16_t pad;
} tc_lp;

static void tc_looper_init(void)
{
    memset(&tc_lp, 0, sizeof tc_lp);
    tc_lp.active_slot = 0;
    tc_lp.pending_slot = 0;
    tc_lp.slot[0].state = TC_LP_EMPTY;
    tc_lp.slot[1].state = TC_LP_EMPTY;
}

static uint16_t tc_loop_snap_bars(uint32_t ticks)
{
    if (tc.loop_bars == 2u) return 2u;
    if (tc.loop_bars == 4u) return 4u;
    if (tc.loop_bars == 8u) return 8u;
    /* AUTO: snap cleanly to 1, 2, 4 or 8 bars (384 ticks/bar) */
    if (ticks <= 576u)  return 1u;
    if (ticks <= 1152u) return 2u;
    if (ticks <= 2304u) return 4u;
    return 8u;
}

static void tc_looper_clear(void)
{
    tc_loop_slot_t *s = &tc_lp.slot[tc_lp.active_slot];
    tc_synth_all_off_src(1u << TC_SRC_LOOP);
    s->count = 0;
    s->len_ticks = 0;
    s->pos_tick = 0;
    s->rec_elapsed = 0;
    s->bars = 0;
    s->cur_bar = 1;
    s->cur_take = 0;
    s->max_take = 0;
    s->state = TC_LP_EMPTY;
    tc_lp.pending_slot = tc_lp.active_slot;
    tc_lp.loop_at_q15 = 0;
}

static void tc_looper_undo_last_take(void)
{
    tc_loop_slot_t *s = &tc_lp.slot[tc_lp.active_slot];
    uint32_t i, w = 0;
    uint8_t target, new_max = 0;
    if (s->count == 0u || s->max_take <= 1u) {
        tc_looper_clear();
        return;
    }
    target = s->max_take;
    for (i = 0; i < s->count; i++) {
        if (s->ev[i].take_id == target) continue;
        if (w != i) s->ev[w] = s->ev[i];
        if (s->ev[w].take_id > new_max) new_max = s->ev[w].take_id;
        w++;
    }
    s->count = (uint16_t)w;
    s->max_take = new_max;
    s->cur_take = new_max;
    tc_synth_all_off_src(1u << TC_SRC_LOOP);
    tc_lp.loop_at_q15 = 0;
    if (s->count == 0u) tc_looper_clear();
    tc.ui_dirty_cc = 1;
}

static void tc_looper_slot_toggle(void)
{
    uint8_t tgt = (uint8_t)(tc_lp.active_slot ^ 1u);
    tc_loop_slot_t *cur = &tc_lp.slot[tc_lp.active_slot];
    if (cur->state == TC_LP_PLAY || cur->state == TC_LP_OVERDUB || cur->state == TC_LP_REC) {
        /* Quantize slot swap cleanly to next Bar 1 */
        tc_lp.pending_slot = (tc_lp.pending_slot == tc_lp.active_slot) ? tgt : tc_lp.active_slot;
    } else {
        if (cur->state == TC_LP_ARM_REC) cur->state = TC_LP_EMPTY;
        tc_synth_all_off_src(1u << TC_SRC_LOOP);
        tc_lp.loop_at_q15 = 0;
        tc_lp.active_slot = tgt;
        tc_lp.pending_slot = tgt;
    }
}

static void tc_looper_rec_note(uint8_t note, uint8_t vel, int is_on)
{
    tc_loop_slot_t *s = &tc_lp.slot[tc_lp.active_slot];
    if (s->state != TC_LP_REC && s->state != TC_LP_OVERDUB)
        return;
    if (s->count >= TC_LOOP_MAX_EV)
        return;
    tc_lev_t *e = &s->ev[s->count++];
    e->tick = (s->state == TC_LP_REC) ? s->rec_elapsed : s->pos_tick;
    e->type = is_on ? TC_LEV_ON : TC_LEV_OFF;
    e->note = note;
    e->vel  = vel;
    e->world = tc.world;
    e->take_id = s->cur_take ? s->cur_take : 1u;
    if (e->take_id > s->max_take) s->max_take = e->take_id;
}

static void tc_loop_snap_timbre(tc_loop_slot_t *s)
{
    s->snap_color  = tc.color;
    s->snap_alive  = tc.alive;
    s->snap_layer  = tc.layer;
    s->snap_mallet = tc.mallet;
    s->snap_trem   = tc.trem;
}

static void tc_looper_rec_tap(void)
{
    tc_loop_slot_t *s = &tc_lp.slot[tc_lp.active_slot];
    switch (s->state) {
    case TC_LP_EMPTY:
        s->count = 0;
        s->rec_elapsed = 0;
        s->pos_tick = 0;
        s->cur_bar = 1;
        s->cur_take = 1;
        s->max_take = 1;
        tc_loop_snap_timbre(s);
        s->state = TC_LP_ARM_REC;
        break;
    case TC_LP_ARM_REC:
        s->state = TC_LP_EMPTY;
        break;
    case TC_LP_REC: {
        uint16_t bars = tc_loop_snap_bars(s->rec_elapsed);
        s->bars = (uint8_t)bars;
        s->len_ticks = (uint16_t)(bars * 384u);
        s->pos_tick = s->rec_elapsed % s->len_ticks;
        s->state = TC_LP_PLAY;
        break;
    }
    case TC_LP_PLAY:
    case TC_LP_STOPPED:
        tc_loop_snap_timbre(s);
        s->cur_take = (s->max_take < 250u) ? (uint8_t)(s->max_take + 1u) : 250u;
        s->state = TC_LP_OVERDUB;
        break;
    case TC_LP_OVERDUB:
        s->state = TC_LP_PLAY;
        break;
    }
}

static void tc_looper_play_tap(void)
{
    tc_loop_slot_t *s = &tc_lp.slot[tc_lp.active_slot];
    if (s->state == TC_LP_EMPTY) {
        if (tc.groove_pat > 0u) {
            tc.groove_playing ^= 1u;
            if (tc.groove_playing) tc_groove_reset_bar();
            tc.ui_dirty_cc = 1;
        }
        return;
    }
    if (s->state == TC_LP_ARM_REC)
        return;
    if (s->state == TC_LP_STOPPED) {
        s->pos_tick = 0;
        s->cur_bar = 1;
        s->state = TC_LP_PLAY;
        if (tc.groove_pat > 0u) { tc.groove_playing = 1; tc_groove_reset_bar(); }
    } else if (s->state == TC_LP_REC) {
        uint16_t bars = tc_loop_snap_bars(s->rec_elapsed);
        s->bars = (uint8_t)bars;
        s->len_ticks = (uint16_t)(bars * 384u);
        s->pos_tick = 0;
        s->state = TC_LP_PLAY;
        if (tc.groove_pat > 0u) { tc.groove_playing = 1; tc_groove_reset_bar(); }
    } else {
        tc_synth_all_off_src(1u << TC_SRC_LOOP);
        tc_lp.loop_at_q15 = 0;
        s->state = TC_LP_STOPPED;
        tc.groove_playing = 0;
    }
    tc.ui_dirty_cc = 1;
}

static void tc_looper_tick(void)
{
    tc_loop_slot_t *s = &tc_lp.slot[tc_lp.active_slot];

    /* Sync start/stop to incoming MPC 0xFA / 0xFC */
    if (tc_clk.ext_locked) {
        if (tc_clk.playing && !tc_lp.prev_ext_play && s->state == TC_LP_STOPPED) {
            s->pos_tick = 0;
            s->cur_bar = 1;
            s->state = TC_LP_PLAY;
        } else if (!tc_clk.playing && tc_lp.prev_ext_play &&
                   (s->state == TC_LP_PLAY || s->state == TC_LP_OVERDUB)) {
            tc_synth_all_off_src(1u << TC_SRC_LOOP);
            tc_lp.loop_at_q15 = 0;
            s->state = TC_LP_STOPPED;
        }
    }
    tc_lp.prev_ext_play = tc_clk.playing;

    /* Quantized Bar-1 Part A <-> Part B switch */
    if (tc_lp.pending_slot != tc_lp.active_slot && tc_clk.bar_start) {
        if (s->state == TC_LP_REC) {
            uint16_t bars = tc_loop_snap_bars(s->rec_elapsed);
            s->bars = (uint8_t)bars;
            s->len_ticks = (uint16_t)(bars * 384u);
        }
        if (s->state != TC_LP_EMPTY) {
            s->state = TC_LP_STOPPED;
            s->pos_tick = 0;
            s->cur_bar = 1;
        }
        tc_synth_all_off_src(1u << TC_SRC_LOOP);
        tc_lp.loop_at_q15 = 0;
        tc_lp.active_slot = tc_lp.pending_slot;
        s = &tc_lp.slot[tc_lp.active_slot];
        if (s->count > 0u && s->len_ticks > 0u) {
            s->pos_tick = 0;
            s->cur_bar = 1;
            s->state = TC_LP_PLAY;
        }
        tc.ui_dirty_cc = 1;
    }

    /* Bar-synced armed recording */
    if (s->state == TC_LP_ARM_REC) {
        if (tc_clk.bar_start || tc_clk.beat_pulse) {
            s->state = TC_LP_REC;
            s->rec_elapsed = 0;
            s->pos_tick = 0;
            s->cur_bar = 1;
            s->bars = tc.loop_bars ? tc.loop_bars : 4u;
        } else {
            return;
        }
    }

    uint8_t steps = tc_clk.tick96_step;
    if (!steps) return;

    while (steps--) {
        if (s->state == TC_LP_REC) {
            if (++tc_lp.at_div >= 12u) {
                tc_lp.at_div = 0;
                if (s->count < TC_LOOP_MAX_EV && tc.at_q15 > 1024) {
                    tc_lev_t *e = &s->ev[s->count++];
                    e->tick = s->rec_elapsed;
                    e->type = TC_LEV_AT;
                    e->vel = (uint8_t)(tc.at_q15 >> 8);
                    e->take_id = s->cur_take ? s->cur_take : 1u;
                }
            }
            s->rec_elapsed++;
            s->cur_bar = (uint8_t)(1u + (s->rec_elapsed / 384u));
            /* Auto-wrap fixed loop length */
            if (tc.loop_bars && s->rec_elapsed >= (uint16_t)(tc.loop_bars * 384u)) {
                s->bars = tc.loop_bars;
                s->len_ticks = (uint16_t)(tc.loop_bars * 384u);
                s->pos_tick = 0;
                s->state = TC_LP_PLAY;
            } else if (s->rec_elapsed >= 3072u) {
                s->bars = 8u;
                s->len_ticks = 3072u;
                s->pos_tick = 0;
                s->state = TC_LP_PLAY;
            }
        } else if (s->state == TC_LP_PLAY || s->state == TC_LP_OVERDUB) {
            if (s->len_ticks == 0u) return;
            uint32_t i;
            uint16_t pt = s->pos_tick;
            for (i = 0; i < s->count; i++) {
                const tc_lev_t *e = &s->ev[i];
                if (e->tick == pt) {
                    if (e->type == TC_LEV_ON) {
                        if (e->take_id <= 1u && (tc.stem_mute & 1u)) continue;
                        if (e->take_id > 1u && (tc.stem_mute & 2u)) continue;
                        uint8_t pw = tc.loop_multi ? e->world : tc.world;
                        tc_synth_note_on_world(e->note, e->vel, TC_SRC_LOOP, pw,
                                               s->snap_color, s->snap_alive, s->snap_layer,
                                               s->snap_mallet, s->snap_trem);
                    } else if (e->type == TC_LEV_OFF)
                        tc_synth_note_off_src(e->note, TC_SRC_LOOP);
                    else if (e->type == TC_LEV_AT)
                        tc_lp.loop_at_q15 = (int16_t)(e->vel << 8);
                }
            }
            pt++;
            if (pt >= s->len_ticks) {
                pt = 0;
                if (s->state == TC_LP_OVERDUB)
                    s->state = TC_LP_PLAY; /* clean pass finish */
            }
            s->pos_tick = pt;
            s->cur_bar = (uint8_t)(1u + (pt / 384u));
        }
    }
}
