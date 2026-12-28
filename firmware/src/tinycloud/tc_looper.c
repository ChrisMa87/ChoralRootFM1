/* SPDX-License-Identifier: GPL-3.0-only
 * TinyOS 3.2 — MPC-Synced MIDI Chord-Looper with Live-Overdub-Split
 * Static 768-event ring (6,144 B in .bss, 0 B audio RAM) on 96 PPQN grid.
 * Looper voices play on TC_SRC_LOOP, completely isolated from TC_SRC_LIVE / TC_SRC_ARP. */

#define TC_LOOP_MAX_EV 768u
enum { TC_LP_EMPTY = 0, TC_LP_ARM_REC, TC_LP_REC, TC_LP_PLAY, TC_LP_OVERDUB, TC_LP_STOPPED };
enum { TC_LEV_OFF = 0, TC_LEV_ON = 1, TC_LEV_AT = 2 };

typedef struct {
    uint16_t tick;      /* 0..len_ticks-1 (96 PPQN -> 384 ticks/bar, max 8 bars = 3072) */
    uint8_t  type;      /* TC_LEV_OFF / ON / AT */
    uint8_t  note;      /* MIDI note 0..127 */
    uint8_t  vel;       /* velocity 0..127 or AT 0..127 */
    uint8_t  pad;
} tc_lev_t;

static tc_lev_t tc_loop_ev[TC_LOOP_MAX_EV];
static struct {
    uint16_t count;
    uint16_t len_ticks;      /* 384 * bars */
    uint16_t pos_tick;       /* 0..len_ticks-1 */
    uint16_t rec_elapsed;    /* ticks since REC started */
    uint8_t  state;          /* TC_LP_* */
    uint8_t  bars;           /* 1, 2, 4, 8 */
    uint8_t  cur_bar;        /* 1..bars */
    uint8_t  at_div;         /* thinned AT recorder */
    int16_t  loop_at_q15;    /* played-back aftertouch */
    uint8_t  prev_ext_play;
    uint8_t  pad;
} tc_lp;

static void tc_looper_init(void)
{
    memset(&tc_lp, 0, sizeof tc_lp);
    tc_lp.state = TC_LP_EMPTY;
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
    tc_synth_all_off_src(1u << TC_SRC_LOOP);
    tc_lp.count = 0;
    tc_lp.len_ticks = 0;
    tc_lp.pos_tick = 0;
    tc_lp.rec_elapsed = 0;
    tc_lp.bars = 0;
    tc_lp.cur_bar = 1;
    tc_lp.loop_at_q15 = 0;
    tc_lp.state = TC_LP_EMPTY;
}

static void tc_looper_rec_note(uint8_t note, uint8_t vel, int is_on)
{
    if (tc_lp.state != TC_LP_REC && tc_lp.state != TC_LP_OVERDUB)
        return;
    if (tc_lp.count >= TC_LOOP_MAX_EV)
        return;
    tc_lev_t *e = &tc_loop_ev[tc_lp.count++];
    e->tick = (tc_lp.state == TC_LP_REC) ? tc_lp.rec_elapsed : tc_lp.pos_tick;
    e->type = is_on ? TC_LEV_ON : TC_LEV_OFF;
    e->note = note;
    e->vel  = vel;
}

static void tc_looper_rec_tap(void)
{
    switch (tc_lp.state) {
    case TC_LP_EMPTY:
        tc_lp.count = 0;
        tc_lp.rec_elapsed = 0;
        tc_lp.pos_tick = 0;
        tc_lp.cur_bar = 1;
        tc_lp.state = TC_LP_ARM_REC;
        break;
    case TC_LP_ARM_REC:
        tc_lp.state = TC_LP_EMPTY;
        break;
    case TC_LP_REC: {
        uint16_t bars = tc_loop_snap_bars(tc_lp.rec_elapsed);
        tc_lp.bars = (uint8_t)bars;
        tc_lp.len_ticks = (uint16_t)(bars * 384u);
        tc_lp.pos_tick = tc_lp.rec_elapsed % tc_lp.len_ticks;
        tc_lp.state = TC_LP_PLAY;
        break;
    }
    case TC_LP_PLAY:
    case TC_LP_STOPPED:
        tc_lp.state = TC_LP_OVERDUB;
        break;
    case TC_LP_OVERDUB:
        tc_lp.state = TC_LP_PLAY;
        break;
    }
}

static void tc_looper_play_tap(void)
{
    if (tc_lp.state == TC_LP_EMPTY || tc_lp.state == TC_LP_ARM_REC)
        return;
    if (tc_lp.state == TC_LP_STOPPED) {
        tc_lp.pos_tick = 0;
        tc_lp.cur_bar = 1;
        tc_lp.state = TC_LP_PLAY;
    } else if (tc_lp.state == TC_LP_REC) {
        uint16_t bars = tc_loop_snap_bars(tc_lp.rec_elapsed);
        tc_lp.bars = (uint8_t)bars;
        tc_lp.len_ticks = (uint16_t)(bars * 384u);
        tc_lp.pos_tick = 0;
        tc_lp.state = TC_LP_PLAY;
    } else {
        tc_synth_all_off_src(1u << TC_SRC_LOOP);
        tc_lp.state = TC_LP_STOPPED;
    }
}

static void tc_looper_tick(void)
{
    /* Sync start/stop to incoming MPC 0xFA / 0xFC */
    if (tc_clk.ext_locked) {
        if (tc_clk.playing && !tc_lp.prev_ext_play && tc_lp.state == TC_LP_STOPPED) {
            tc_lp.pos_tick = 0;
            tc_lp.cur_bar = 1;
            tc_lp.state = TC_LP_PLAY;
        } else if (!tc_clk.playing && tc_lp.prev_ext_play &&
                   (tc_lp.state == TC_LP_PLAY || tc_lp.state == TC_LP_OVERDUB)) {
            tc_synth_all_off_src(1u << TC_SRC_LOOP);
            tc_lp.state = TC_LP_STOPPED;
        }
    }
    tc_lp.prev_ext_play = tc_clk.playing;

    /* Bar-synced armed recording */
    if (tc_lp.state == TC_LP_ARM_REC) {
        if (tc_clk.bar_start || tc_clk.beat_pulse) {
            tc_lp.state = TC_LP_REC;
            tc_lp.rec_elapsed = 0;
            tc_lp.pos_tick = 0;
            tc_lp.cur_bar = 1;
            tc_lp.bars = tc.loop_bars ? tc.loop_bars : 4u;
        } else {
            return;
        }
    }

    uint8_t steps = tc_clk.tick96_step;
    if (!steps) return;

    while (steps--) {
        if (tc_lp.state == TC_LP_REC) {
            if (++tc_lp.at_div >= 12u) {
                tc_lp.at_div = 0;
                if (tc_lp.count < TC_LOOP_MAX_EV && tc.at_q15 > 1024) {
                    tc_lev_t *e = &tc_loop_ev[tc_lp.count++];
                    e->tick = tc_lp.rec_elapsed;
                    e->type = TC_LEV_AT;
                    e->vel = (uint8_t)(tc.at_q15 >> 8);
                }
            }
            tc_lp.rec_elapsed++;
            tc_lp.cur_bar = (uint8_t)(1u + (tc_lp.rec_elapsed / 384u));
            /* Auto-wrap fixed loop length */
            if (tc.loop_bars && tc_lp.rec_elapsed >= (uint16_t)(tc.loop_bars * 384u)) {
                tc_lp.bars = tc.loop_bars;
                tc_lp.len_ticks = (uint16_t)(tc.loop_bars * 384u);
                tc_lp.pos_tick = 0;
                tc_lp.state = TC_LP_PLAY;
            } else if (tc_lp.rec_elapsed >= 3072u) {
                tc_lp.bars = 8u;
                tc_lp.len_ticks = 3072u;
                tc_lp.pos_tick = 0;
                tc_lp.state = TC_LP_PLAY;
            }
        } else if (tc_lp.state == TC_LP_PLAY || tc_lp.state == TC_LP_OVERDUB) {
            if (tc_lp.len_ticks == 0u) return;
            uint32_t i;
            uint16_t pt = tc_lp.pos_tick;
            for (i = 0; i < tc_lp.count; i++) {
                const tc_lev_t *e = &tc_loop_ev[i];
                if (e->tick == pt) {
                    if (e->type == TC_LEV_ON)
                        tc_synth_note_on_src(e->note, e->vel, TC_SRC_LOOP);
                    else if (e->type == TC_LEV_OFF)
                        tc_synth_note_off_src(e->note, TC_SRC_LOOP);
                    else if (e->type == TC_LEV_AT)
                        tc_lp.loop_at_q15 = (int16_t)(e->vel << 8);
                }
            }
            pt++;
            if (pt >= tc_lp.len_ticks) {
                pt = 0;
                if (tc_lp.state == TC_LP_OVERDUB)
                    tc_lp.state = TC_LP_PLAY; /* clean pass finish */
            }
            tc_lp.pos_tick = pt;
            tc_lp.cur_bar = (uint8_t)(1u + (pt / 384u));
        }
    }
}
