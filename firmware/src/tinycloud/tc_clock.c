/* SPDX-License-Identifier: GPL-3.0-only
 * TinyOS 3.0 — Audio-ISR Master-Clock + 0xF8 Sample-PLL + MIDI/CC Router */

typedef struct {
    uint32_t phase_q16;       /* 0..65535 within quarter note */
    uint32_t phase_rem;       /* fractional accumulator for zero drift */
    uint32_t beat_samples;    /* samples per quarter note (~22050 @ 120 BPM) */
    uint32_t tick_samples_q8; /* smoothed samples per 0xF8 pulse (Q8) */
    uint32_t sample_cnt;      /* monotonic audio sample counter */
    uint32_t last_f8_sample;  /* sample timestamp of previous 0xF8 */
    uint32_t ext_timeout;     /* samples remaining before EXT -> INT fallback */
    int32_t  pll_step_q16;    /* per-block PLL phase correction */
    uint8_t  pll_blocks;      /* blocks left to apply pll_step_q16 */
    uint8_t  f8_seen;         /* 0/1/2+ pulses received */
    uint8_t  tick24;          /* 0..23 MIDI clock pulse within beat */
    uint8_t  ext_locked;      /* 1 = locked to incoming 0xF8 clock */
    uint8_t  playing;         /* 1 = transport running */
    uint8_t  beat_pulse;      /* 1 on beat edge */
    uint8_t  beat_led_cnt;    /* decays every block for PLAY LED & UI dot */
    uint8_t  subdiv_trig;     /* bit0=1/4, bit1=1/8, bit2=1/16, bit3=1/8D */
    uint8_t  last_sub8;
    uint8_t  last_sub16;
    uint8_t  last_sub8d;
    uint8_t  q96;             /* 0..95 tick within quarter note */
    uint8_t  last_q96;
    uint8_t  tick96_step;     /* 96-PPQN ticks elapsed this block */
    uint8_t  beat_in_bar;     /* 0..3 */
    uint8_t  bar_start;       /* 1 on beat 1 edge */
    uint32_t running_tick96;  /* monotonic 96-PPQN counter */
    uint16_t bpm_x10;         /* instant BPM x 10 (e.g. 925 = 92.5 BPM) */
    uint16_t bpm_display;     /* integer BPM with hysteresis for flicker-free UI */
    uint8_t  cc_prev_sw[4];   /* edge-guard state for CC 21..24 */
    uint8_t  cc_prev_arp;     /* rising-edge guard for CC 26 */
    uint8_t  cc_prev_scene;   /* band edge-guard for CC 27 */
    uint8_t  cc_prev_hold;    /* rising-edge guard for CC 32 */
    uint8_t  cc_prev_slot;    /* rising-edge guard for CC 33 */
    uint8_t  cc_prev_mutate;  /* rising-edge guard for CC 35 */
    uint8_t  cc_prev_sub;     /* rising-edge guard for CC 40 */
    uint8_t  cc_prev_undo;    /* rising-edge guard for CC 41 */
    uint8_t  cc_prev_song;    /* band edge-guard for CC 43 */
    uint8_t  cc_prev_tmode;   /* rising-edge guard for CC 45 */
    uint8_t  cc_prev_trec;    /* rising-edge guard for CC 46 */
    uint8_t  sustain;         /* CC 64 sustain pedal */
    uint8_t  midi_rx_flash;   /* brief UI indicator */
} tc_clock_t;

static tc_clock_t tc_clk;

static void tc_clock_init(void)
{
    uint32_t bpm = tc.int_bpm ? tc.int_bpm : 120u;
    tc_clk.beat_samples = (TC_FS * 60u) / bpm;
    tc_clk.tick_samples_q8 = (tc_clk.beat_samples << 8) / 24u;
    tc_clk.phase_q16 = 0;
    tc_clk.phase_rem = 0;
    tc_clk.ext_locked = 0;
    tc_clk.ext_timeout = 0;
    tc_clk.f8_seen = 0;
    tc_clk.tick24 = 0;
    tc_clk.playing = 0;
    tc_clk.bpm_x10 = (uint16_t)(bpm * 10u);
    tc_clk.bpm_display = (uint16_t)bpm;
    tc_clk.pll_step_q16 = 0;
    tc_clk.pll_blocks = 0;
}

static void tc_clock_set_int_bpm(uint32_t bpm)
{
    if (bpm < 60u) bpm = 60u;
    if (bpm > 180u) bpm = 180u;
    tc.int_bpm = (uint8_t)bpm;
    if (!tc_clk.ext_locked || tc.clk_force_int) {
        tc_clk.beat_samples = (TC_FS * 60u) / bpm;
        tc_clk.tick_samples_q8 = (tc_clk.beat_samples << 8) / 24u;
        tc_clk.bpm_x10 = (uint16_t)(bpm * 10u);
        tc_clk.bpm_display = (uint16_t)bpm;
    }
}

static void tc_clock_update_bpm_display(void)
{
    uint32_t bs = tc_clk.beat_samples;
    if (bs < 8000u) bs = 8000u;
    if (bs > 90000u) bs = 90000u;
    /* 44118 * 60 * 10 = 26470800 (fits cleanly in u32) */
    uint32_t x10 = 26470800u / bs;
    tc_clk.bpm_x10 = (uint16_t)x10;
    /* >= 0.7 BPM hysteresis so fractional BPMs like 92.5 never flicker */
    int32_t disp_x10 = (int32_t)tc_clk.bpm_display * 10;
    int32_t diff = (int32_t)x10 - disp_x10;
    if (diff >= 7 || diff <= -7)
        tc_clk.bpm_display = (uint16_t)((x10 + 5u) / 10u);
}

static void tc_clock_on_f8(void)
{
    if (tc.clk_force_int)
        return;
    uint32_t now = tc_clk.sample_cnt;
    if (tc_clk.f8_seen) {
        uint32_t d = now - tc_clk.last_f8_sample;
        /* Valid range: ~27..367 BPM -> ~300..4000 samples per 0xF8 tick */
        if (d >= 300u && d <= 4000u) {
            if (tc_clk.f8_seen < 3u) {
                tc_clk.tick_samples_q8 = d << 8;
                tc_clk.f8_seen++;
            } else {
                int32_t err = (int32_t)(d << 8) - (int32_t)tc_clk.tick_samples_q8;
                tc_clk.tick_samples_q8 = (uint32_t)((int32_t)tc_clk.tick_samples_q8 + err / 8);
            }
            tc_clk.beat_samples = (tc_clk.tick_samples_q8 * 24u + 128u) >> 8;
            if (tc_clk.beat_samples < 8000u) tc_clk.beat_samples = 8000u;
            if (tc_clk.beat_samples > 90000u) tc_clk.beat_samples = 90000u;
            tc_clock_update_bpm_display();

            /* Phase-locked loop correction toward exact tick24 target */
            tc_clk.tick24 = (uint8_t)((tc_clk.tick24 + 1u) % 24u);
            uint32_t target = ((uint32_t)tc_clk.tick24 * 65536u) / 24u;
            int32_t perr = (int32_t)(int16_t)(target - tc_clk.phase_q16);
            /* Spread correction smoothly across ~16 blocks (avoids jumps) */
            if (perr > 12000 || perr < -12000) {
                tc_clk.phase_q16 = target;
                tc_clk.pll_step_q16 = 0;
                tc_clk.pll_blocks = 0;
            } else {
                tc_clk.pll_step_q16 = perr / 16;
                tc_clk.pll_blocks = 16;
            }
        }
    } else {
        tc_clk.f8_seen = 1;
    }
    tc_clk.last_f8_sample = now;
    tc_clk.ext_locked = 1;
    tc_clk.ext_timeout = TC_FS; /* 1.0 s seamless fallback window */
}

static void tc_clock_step_block(uint32_t n)
{
    uint32_t bs = tc_clk.beat_samples;
    uint32_t num, adv, rem, prev_ph;
    tc_clk.sample_cnt += n;

    if (tc_clk.ext_locked) {
        if (tc.clk_force_int || tc_clk.ext_timeout <= n) {
            tc_clk.ext_timeout = 0;
            tc_clk.ext_locked = 0;
            tc_clk.f8_seen = 0;
            if (tc.clk_force_int)
                tc_clock_set_int_bpm(tc.int_bpm);
            /* On timeout fallback we keep current beat_samples smoothly (no jump!) */
        } else {
            tc_clk.ext_timeout -= n;
        }
    }

    if (bs < 8000u) bs = 8000u;
    num = n * 65536u + tc_clk.phase_rem;
    adv = num / bs;
    rem = num % bs;
    tc_clk.phase_rem = rem;

    int32_t corr = 0;
    if (tc_clk.pll_blocks) {
        corr = tc_clk.pll_step_q16;
        tc_clk.pll_blocks--;
    }

    prev_ph = tc_clk.phase_q16;
    tc_clk.phase_q16 = (uint32_t)((int32_t)tc_clk.phase_q16 + (int32_t)adv + corr) & 65535u;

    tc_clk.beat_pulse = 0;
    tc_clk.subdiv_trig = 0;
    tc_clk.bar_start = 0;
    if (tc_clk.phase_q16 < prev_ph) {
        tc_clk.beat_pulse = 1;
        tc_clk.subdiv_trig |= 1u; /* 1/4 */
        tc_clk.beat_led_cnt = 140u; /* ~100 ms pulse */
        tc_clk.beat_in_bar = (uint8_t)((tc_clk.beat_in_bar + 1u) & 3u);
        if (tc_clk.beat_in_bar == 0u) tc_clk.bar_start = 1;
    }
    tc_clk.q96 = (uint8_t)((tc_clk.phase_q16 * 96u) >> 16);
    {
        int32_t dq = (int32_t)tc_clk.q96 - (int32_t)tc_clk.last_q96;
        if (dq < 0) dq += 96;
        tc_clk.tick96_step = (uint8_t)(dq > 4 ? 4 : dq);
        tc_clk.last_q96 = tc_clk.q96;
        tc_clk.running_tick96 += tc_clk.tick96_step;
    }
    if (tc_clk.beat_led_cnt)
        tc_clk.beat_led_cnt--;

    uint8_t s8 = (uint8_t)(tc_clk.phase_q16 >> 15);      /* 0..1 */
    uint8_t s16 = (uint8_t)(tc_clk.phase_q16 >> 14);     /* 0..3 */
    /* Dotted 1/8 = 3/4 of a quarter note */
    uint8_t s8d = (uint8_t)((tc_clk.phase_q16 * 4u) / (3u * 65536u));
    if (s8 != tc_clk.last_sub8) {
        tc_clk.last_sub8 = s8;
        tc_clk.subdiv_trig |= 2u; /* 1/8 */
    }
    if (s16 != tc_clk.last_sub16) {
        tc_clk.last_sub16 = s16;
        tc_clk.subdiv_trig |= 4u; /* 1/16 */
    }
    if (s8d != tc_clk.last_sub8d) {
        tc_clk.last_sub8d = s8d;
        tc_clk.subdiv_trig |= 8u; /* 1/8D */
    }
}

static void tc_midi_cc(uint8_t cc, uint8_t val)
{
    uint8_t on = (val >= 64u);
    switch (cc) {
    case 12: tc.color = val; tc.ui_dirty_cc = 1; break;
    case 13: tc.alive = val; tc.ui_dirty_cc = 1; break;
    case 14: tc.cloud = val; tc.ui_dirty_cc = 1; break;
    case 15: tc.pump  = val; tc.ui_dirty_cc = 1; break;
    case 20: { /* 40 presets (32 factory + 8 user DX7 slots): linear 0..127 -> 0..39 */
        uint8_t w = (uint8_t)(((uint32_t)val * TC_NWORLDS) >> 7);
        if (w >= TC_NWORLDS) w = TC_NWORLDS - 1u;
        if (w != tc.world) {
            tc.cc_world_req = (uint8_t)(w + 1u);
            tc.ui_dirty_cc = 1;
        }
        break;
    }
    case 21: /* Freeze (edge-guarded) */
        if (on != tc_clk.cc_prev_sw[0]) { tc_clk.cc_prev_sw[0] = on; tc.freeze = on; tc.ui_dirty_cc = 1; }
        break;
    case 22: /* Reverse (edge-guarded) */
        if (on != tc_clk.cc_prev_sw[1]) { tc_clk.cc_prev_sw[1] = on; tc.reverse = on; tc.ui_dirty_cc = 1; }
        break;
    case 23: /* Shimmer (edge-guarded) */
        if (on != tc_clk.cc_prev_sw[2]) { tc_clk.cc_prev_sw[2] = on; tc.shimmer = on; tc.ui_dirty_cc = 1; }
        break;
    case 24: /* Tape Stop (edge-guarded momentary) */
        if (on != tc_clk.cc_prev_sw[3]) { tc_clk.cc_prev_sw[3] = on; tc.tape_stop = on; tc.ui_dirty_cc = 1; }
        break;
    case 25: /* Continuous Build-Up Riser (0..127 -> 0..32767) */
        tc.build_cc_q15 = (int16_t)(((int32_t)val * 32767) / 127);
        tc.ui_dirty_cc = 1;
        break;
    case 26: /* Arp On/Off (rising-edge toggle) */
        if (on && !tc_clk.cc_prev_arp) {
            tc.arp_on ^= 1u;
            tc.ui_dirty_cc = 1;
        }
        tc_clk.cc_prev_arp = on;
        break;
    case 27: { /* Scene A-D 1-Bar Smooth-Morph (band edge-guarded) */
        uint8_t sc = (uint8_t)(val >> 5); /* 0..3 */
        if (sc != tc_clk.cc_prev_scene) {
            tc_clk.cc_prev_scene = sc;
            tc.cc_scene_req = (uint8_t)(sc + 1u);
            tc.ui_dirty_cc = 1;
        }
        break;
    }
    case 28: tc.layer  = val; tc.ui_dirty_cc = 1; break;
    case 29: tc.mallet = val; tc.ui_dirty_cc = 1; break;
    case 30: tc.hall   = val; tc.ui_dirty_cc = 1; break;
    case 31: tc.trem   = val; tc.ui_dirty_cc = 1; break;
    case 32: /* Smart Chord-Hold toggle (rising-edge) */
        if (on && !tc_clk.cc_prev_hold) {
            tc_synth_hold_toggle();
            tc.ui_dirty_cc = 1;
        }
        tc_clk.cc_prev_hold = on;
        break;
    case 33: /* Loop Slot A <-> B quantized switch (rising-edge) */
        if (on && !tc_clk.cc_prev_slot) {
            tc_looper_slot_toggle();
            tc.ui_dirty_cc = 1;
        }
        tc_clk.cc_prev_slot = on;
        break;
    case 34: /* Breathing DUST texture intensity (0..127, smoothed) */
        tc.dust_tgt = val;
        tc.ui_dirty_cc = 1;
        break;
    case 35: /* Musical MUTATE (rising-edge) */
        if (on && !tc_clk.cc_prev_mutate) {
            tc.cc_mutate_req = 1;
            tc.ui_dirty_cc = 1;
        }
        tc_clk.cc_prev_mutate = on;
        break;
    case 36: { /* Groove Pattern: 0=OFF, 1..9 (9 = USER) */
        uint8_t p = (uint8_t)(((uint32_t)val * (TC_NGROOVES + 1u)) >> 7);
        if (p > TC_NGROOVES) p = TC_NGROOVES;
        tc.groove_pat = p;
        tc.groove_playing = (p > 0u);
        tc.ui_dirty_cc = 1;
        break;
    }
    case 37: /* Groove Level (0..127) */
        tc.groove_lvl = val;
        tc.ui_dirty_cc = 1;
        break;
    case 38: /* MPC-Style Swing (50..68%) */
        tc.swing = (uint8_t)(50u + (((uint32_t)val * 18u) / 127u));
        tc.ui_dirty_cc = 1;
        break;
    case 39: /* Stereo Delay mode: 0=OFF, 1=DOT 1/8, 2=1/4, 3=PING */
        tc.delay_mode = (uint8_t)(val >> 5);
        tc.ui_dirty_cc = 1;
        break;
    case 40: /* Smart Auto-Sub toggle (rising-edge) */
        if (on && !tc_clk.cc_prev_sub) {
            tc.auto_sub ^= 1u;
            tc.ui_dirty_cc = 1;
        }
        tc_clk.cc_prev_sub = on;
        break;
    case 41: /* Non-destructive Overdub-Undo (rising-edge) */
        if (on && !tc_clk.cc_prev_undo) {
            tc_looper_undo_last_take();
            tc.ui_dirty_cc = 1;
        }
        tc_clk.cc_prev_undo = on;
        break;
    case 42: /* Live Stem-Mute bitmask (bit0=BASE, bit1=DUBS, bit2=DRUMS, bit3=ARP, smooth 6 ms fade) */
        tc.stem_mute = val & 0x0Fu;
        tc.ui_dirty_cc = 1;
        break;
    case 43: { /* Load Flash Song Project 1..4 (band edge-guarded) */
        uint8_t sl = (uint8_t)(val >> 5);
        if (sl != tc_clk.cc_prev_song) {
            tc_clk.cc_prev_song = sl;
            tc.cc_song_req = (uint8_t)(sl + 1u);
            tc.ui_dirty_cc = 1;
        }
        break;
    }
    case 44: /* SP-404 Master Punch-In Pad: 0=OFF, 1..7 */
        tc.perf_pad = (val <= 7u) ? val : (uint8_t)(((uint32_t)val * 8u) >> 7);
        tc.ui_dirty_cc = 1;
        break;
    case 45: /* CLOUD <-> TAPE mode toggle (rising-edge) */
        if (on && !tc_clk.cc_prev_tmode) {
            tc.space_mode ^= 1u;
            tc_tape_cmd_pend = 3u;
            tc.ui_dirty_cc = 1;
        }
        tc_clk.cc_prev_tmode = on;
        break;
    case 46: /* Tape REC / PLAY / DUB / PLAY trigger (rising-edge) */
        if (on && !tc_clk.cc_prev_trec) {
            tc_tape_cmd_pend = 1u;
            tc.ui_dirty_cc = 1;
        }
        tc_clk.cc_prev_trec = on;
        break;
    case 47: /* Tape Speed: 0..42=1.0x, 43..84=0.5x, 85..127=2.0x */
        tc.tape_speed = (val < 43u) ? 0u : (val < 85u ? 1u : 2u);
        tc.ui_dirty_cc = 1;
        break;
    case 48: /* Song-Starter Progression 01..08 */
        tc.prog_idx = (uint8_t)((val >> 4) & 7u);
        tc.ui_dirty_cc = 1;
        break;
    case 64:
        tc_clk.sustain = on;
        break;
    case 120:
    case 123:
        tc_synth_all_off();
        break;
    default:
        break;
    }
}

static void tc_midi_drain_isr(void)
{
    if (midi_in_overflow) {
        midi_in_overflow = 0;
        mi_r = mi_w;
        tc_synth_all_off();
    }
    if (usb_midi_lost) {
        usb_midi_lost = 0;
        tc_synth_all_off();
    }
    while (mi_r != mi_w) {
        uint32_t pkt;
        RING_PUBLISH();
        pkt = midi_in_q[mi_r % MQ];
        RING_PUBLISH();
        mi_r++;

        uint8_t st = (uint8_t)((pkt >> 8) & 0xFFu);
        uint8_t d1 = (uint8_t)((pkt >> 16) & 0x7Fu);
        uint8_t d2 = (uint8_t)((pkt >> 24) & 0x7Fu);

        if (st >= 0xF8u) {
            if (st == 0xF8u) {
                tc_clock_on_f8();
            } else if (st == 0xFAu) {
                tc_clk.phase_q16 = 0;
                tc_clk.phase_rem = 0;
                tc_clk.tick24 = 0;
                tc_clk.q96 = 0;
                tc_clk.last_q96 = 0;
                tc_clk.beat_in_bar = 0;
                tc_clk.bar_start = 1;
                tc_clk.playing = 1;
                tc_clk.beat_pulse = 1;
                tc_clk.beat_led_cnt = 140u;
                tc_clk.subdiv_trig |= 15u;
            } else if (st == 0xFBu) {
                tc_clk.playing = 1;
            } else if (st == 0xFCu) {
                tc_clk.playing = 0;
            }
            continue;
        }

        uint8_t msg = st & 0xF0u;
        uint8_t ch  = st & 0x0Fu;
        if (tc.midi_ch != 0u && ch != (uint8_t)(tc.midi_ch - 1u))
            continue;

        tc_clk.midi_rx_flash = 12;
        if (msg == 0x90u) {
            tc_synth_midi_note(d1, d2);
        } else if (msg == 0x80u) {
            tc_synth_midi_note(d1, 0u);
        } else if (msg == 0xB0u) {
            tc_midi_cc(d1, d2);
        } else if (msg == 0xD0u) {
            tc.midi_at_q15 = (int16_t)(((int32_t)d1 * 32767) / 127);
        }
    }
}
