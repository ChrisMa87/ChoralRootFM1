/* SPDX-License-Identifier: GPL-3.0-only
 * TinyOS 4.0 — Automated Host-C DSP Audio Audit
 * Compiles the REAL TinyCloud DSP modules offline and verifies:
 *   1. All 20 instruments: peak < 32700, |DC| < 64, RMS spread <= 6.0 dB (±3 dB)
 *   2. Dry-Gate (CLOUD=0, HALL=0) & Breathing DUST exact silence in pause
 *   3. 5-second FREEZE=ON stability (no runaway feedback, peak < 32700)
 *   4. A4 = 440.0 Hz tuning (KS & Modal) within ±15 cents
 *   5. Multi-Timbral Loop (01 FELT PIANO loop + 16 DEEP PULSE live) */

#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

#define AF_RES
#define FM1_FAR(fn) fn
#define RING_PUBLISH() do {} while (0)
#define RGB(r, g, b) (uint16_t)((((r) >> 3) << 11) | (((g) >> 2) << 5) | ((b) >> 3))

static uint8_t cr_res_ok = 1;
static volatile uint32_t mi_r, mi_w, midi_in_overflow, usb_midi_lost;
#define MQ 64u
static uint32_t midi_in_q[MQ];
static void str_cpy(char *d, const char *s, uint32_t n) {
    uint32_t i = 0;
    while (s[i] && i + 1u < n) { d[i] = s[i]; i++; }
    d[i] = 0;
}

#include "tinycloud/tc_tables.h"
#include "tinycloud/tc_worlds.h"
#include "tinycloud/tc_clock.c"
#include "tinycloud/tc_synth.c"
#include "tinycloud/tc_looper.c"
#include "tinycloud/tc_arp.c"
#include "tinycloud/tc_groove.c"
#include "tinycloud/tc_cloud.c"

static int32_t lim_g = 32767;
static int32_t dc_l, dc_r;
static int32_t tilt_l, tilt_r;

static void reset_dsp(uint8_t widx) {
    memset(&tc, 0, sizeof tc);
    const tc_world_t *w = &TC_WORLDS[widx];
    tc.world = widx;
    tc.color = w->def_color; tc.alive = w->def_alive;
    tc.cloud = w->def_cloud; tc.pump = w->def_pump;
    tc.layer = w->def_layer; tc.mallet = w->def_mallet;
    tc.hall = w->def_hall;   tc.trem = w->def_trem;
    tc.freeze = w->def_frz;  tc.reverse = w->def_rev; tc.shimmer = w->def_shm;
    tc.dust = tc.dust_tgt = 48; tc.dust_q8 = 48u << 8;
    tc.loop_multi = 1; tc.int_bpm = 120; tc.master_q12 = 4096;
    tc.swing = 50; tc.groove_lvl = 78; tc.master_tone = 1;
    tc.delay_mode = w->def_delay; tc.auto_sub = 0;
    tc.save_fade_q15 = 32767;
    lim_g = 32767; dc_l = 0; dc_r = 0; tilt_l = 0; tilt_r = 0;
    tc_synth_init();
    tc_looper_init();
    tc_arp_init();
    tc_groove_init();
    tc_cloud_init();
    tc_clock_init();
    memset(tc_dry_prev, 0, sizeof tc_dry_prev);
    memset(tc_dry_cur, 0, sizeof tc_dry_cur);
    memset(tc_wet_out, 0, sizeof tc_wet_out);
}

static void step_block(int16_t *out_l, int16_t *out_r) {
    tc_clock_step_block(TC_CTL);
    tc_arp_tick();
    tc_looper_tick();
    tc_groove_tick();

    const tc_world_t *w = &TC_WORLDS[tc.world % TC_NWORLDS];
    tc_c1_job.world = tc.world; tc_c1_job.color = tc.color; tc_c1_job.alive = tc.alive;
    tc_c1_job.cloud = tc.cloud; tc_c1_job.pump = tc.pump; tc_c1_job.hall = tc.hall;
    tc_c1_job.chorus = w->chorus; tc_c1_job.freeze = tc.freeze;
    tc_c1_job.reverse = tc.reverse; tc_c1_job.shimmer = tc.shimmer;
    tc_c1_job.tape_stop = tc.tape_stop; tc_c1_job.subdiv_trig = tc_clk.subdiv_trig;
    tc_c1_job.dust = tc.dust; tc_c1_job.delay_mode = tc.delay_mode; tc_c1_job.phase_q16 = tc_clk.phase_q16;
    tc_c1_job.beat_samples = tc_clk.beat_samples;

    tc_synth_render(tc_dry_cur[0], tc_dry_cur[1], tc_clk.phase_q16);
    tc_groove_render(tc_grv_buf[0], tc_grv_buf[1]);
    tc_cloud_job(0);

    int32_t wet_amt = (tc.cloud == 0u && tc.hall == 0u && tc.delay_mode == 0u && tc.build_q15 < 256) ? 0 : 32767;
    int32_t dry_amt = 32767 - ((int32_t)tc.cloud * 95);
    int32_t pump_g = tc_pump_gain_q15;
    for (uint32_t i = 0; i < TC_CTL; i++) {
        int32_t ml = ((int32_t)tc_dry_cur[0][i] * dry_amt + (int32_t)tc_wet_out[0][i] * wet_amt) >> 15;
        int32_t mr = ((int32_t)tc_dry_cur[1][i] * dry_amt + (int32_t)tc_wet_out[1][i] * wet_amt) >> 15;
        tc_dry_prev[0][i] = tc_dry_cur[0][i];
        tc_dry_prev[1][i] = tc_dry_cur[1][i];
        ml = (ml * pump_g) >> 15;
        mr = (mr * pump_g) >> 15;
        ml += (int32_t)tc_grv_buf[0][i];
        mr += (int32_t)tc_grv_buf[1][i];
        dc_l += ((ml << 8) - dc_l) >> 9;
        dc_r += ((mr << 8) - dc_r) >> 9;
        ml -= dc_l >> 8;
        mr -= dc_r >> 8;
        tilt_l += ((ml - tilt_l) * 4400) >> 15;
        tilt_r += ((mr - tilt_r) * 4400) >> 15;
        if (tc.master_tone == 0u) {
            ml += (tilt_l - ml) >> 2;
            mr += (tilt_r - mr) >> 2;
        } else if (tc.master_tone == 2u) {
            ml += (ml - tilt_l) >> 3;
            mr += (mr - tilt_r) >> 3;
        }
        int32_t pk = abs(ml) > abs(mr) ? abs(ml) : abs(mr);
        if (pk > 24576) {
            int32_t tgt = (24576 * 32767) / (pk + 1);
            if (tgt < lim_g) lim_g += (tgt - lim_g) >> 3;
        } else if (lim_g < 32767) {
            lim_g += (32767 - lim_g) >> 10;
        }
        ml = tc_clamp16(tc_softclip((ml * lim_g) >> 15));
        mr = tc_clamp16(tc_softclip((mr * lim_g) >> 15));
        out_l[i] = (int16_t)ml;
        out_r[i] = (int16_t)mr;
    }
}

static double measure_freq_hz(const int16_t *buf, int len) {
    int best_lag = 0;
    double best_r = -1e30;
    for (int lag = 85; lag <= 115; lag++) {
        double s = 0.0;
        for (int i = 0; i < len - lag; i++) s += (double)buf[i] * (double)buf[i + lag];
        if (s > best_r) { best_r = s; best_lag = lag; }
    }
    if (best_lag <= 85 || best_lag >= 115) return 0.0;
    double r0 = 0, r1 = 0, r2 = 0;
    for (int i = 0; i < len - best_lag - 1; i++) {
        r0 += (double)buf[i] * (double)buf[i + best_lag - 1];
        r1 += (double)buf[i] * (double)buf[i + best_lag];
        r2 += (double)buf[i] * (double)buf[i + best_lag + 1];
    }
    double denom = r0 - 2.0 * r1 + r2;
    double delta = (fabs(denom) > 1e-6) ? 0.5 * (r0 - r2) / denom : 0.0;
    return (double)TC_FS / ((double)best_lag + delta);
}

int main(void) {
    int fail = 0;
    int16_t bl[TC_CTL], br[TC_CTL];
    double rms_db[TC_NWORLDS];
    double min_db = 999.0, max_db = -999.0;

    printf("=== TinyOS 5.1 Host DSP Audio Audit (%u Instruments) ===\n", TC_NWORLDS);
    printf("%-3s %-14s %-7s %-7s %-8s %-7s\n", "#", "INSTRUMENT", "PEAK", "DC", "RMS_dB", "TRIM");
    for (uint8_t w = 0; w < TC_NWORLDS; w++) {
        reset_dsp(w);
        tc.delay_mode = 0; /* measure intrinsic instrument loudness without delay tail */
        tc_synth_note_on_src(60, 90, TC_SRC_LIVE);
        tc_synth_note_on_src(64, 90, TC_SRC_LIVE);
        tc_synth_note_on_src(67, 90, TC_SRC_LIVE);

        int32_t peak = 0;
        double sum = 0.0, sum2 = 0.0;
        int64_t n_act = 0;
        uint32_t total_blk = (TC_FS * 2u) / TC_CTL;
        uint32_t off_blk = (TC_FS * 3u / 2u) / TC_CTL;
        for (uint32_t b = 0; b < total_blk; b++) {
            if (b == off_blk) tc_synth_all_off();
            step_block(bl, br);
            for (uint32_t i = 0; i < TC_CTL; i++) {
                int32_t m = (bl[i] + br[i]) >> 1;
                if (abs(bl[i]) > peak) peak = abs(bl[i]);
                if (abs(br[i]) > peak) peak = abs(br[i]);
                sum += (double)m;
                if (b < off_blk) { sum2 += (double)m * (double)m; n_act++; }
            }
        }
        double dc = sum / (double)(total_blk * TC_CTL);
        double rms = sqrt(sum2 / (double)(n_act ? n_act : 1));
        double db = 20.0 * log10((rms + 1e-6) / 32768.0);
        rms_db[w] = db;
        if (db < min_db) min_db = db;
        if (db > max_db) max_db = db;
        printf("%02u  %-14s %-7d %+6.1f  %+6.2f  %-7u\n", w + 1u, TC_WORLDS[w].name, peak, dc, db, TC_WORLDS[w].trim_q8);
        if (peak >= 32700) { printf("  FAIL peak clip on %s (%d)\n", TC_WORLDS[w].name, peak); fail = 1; }
        if (fabs(dc) >= 64.0) { printf("  FAIL DC offset on %s (%.1f)\n", TC_WORLDS[w].name, dc); fail = 1; }
    }
    double spread = max_db - min_db;
    printf("RMS range: [%.2f .. %.2f] dB (spread = %.2f dB, target -21.0 +/- 1.5 dB, spread <= 2.50 dB)\n", min_db, max_db, spread);
    if (spread > 2.5 || min_db < -22.5 || max_db > -19.5) {
        double tgt = -21.0;
        printf("  NOTE: Suggested trim_q8 adjustments (target %.2f dB):\n", tgt);
        for (uint8_t w = 0; w < TC_NWORLDS; w++) {
            double g = pow(10.0, (tgt - rms_db[w]) / 20.0);
            int sug = (int)round((double)TC_WORLDS[w].trim_q8 * g);
            if (fabs(tgt - rms_db[w]) > 0.6)
                printf("    %02u %-14s trim %u -> %d (%.2f dB)\n", w + 1u, TC_WORLDS[w].name, TC_WORLDS[w].trim_q8, sug, rms_db[w]);
        }
        fail = 1;
    }

    /* Test 2: Dry-Gate & silence after release */
    reset_dsp(0);
    tc.cloud = 0; tc.hall = 0; tc.delay_mode = 0; tc.dust = tc.dust_tgt = 100;
    tc_synth_note_on_src(60, 90, TC_SRC_LIVE);
    for (int b = 0; b < 400; b++) step_block(bl, br);
    tc_synth_all_off();
    for (int b = 0; b < 2500; b++) step_block(bl, br);
    int32_t tail_pk = 0;
    for (int b = 0; b < 100; b++) {
        step_block(bl, br);
        for (int i = 0; i < (int)TC_CTL; i++) if (abs(bl[i]) > tail_pk) tail_pk = abs(bl[i]);
    }
    printf("Dry-Gate silence tail peak = %d (target < 16)\n", tail_pk);
    if (tail_pk >= 16) { printf("  FAIL dry tail not silent!\n"); fail = 1; }

    /* Test 3: 5-second FREEZE=ON stability (MUST stay audible in [-40 .. -12 dB]!) */
    reset_dsp(14);
    tc.cloud = 80; tc.hall = 60; tc.delay_mode = 0; tc.shimmer = 1; tc.freeze = 0;
    tc_synth_note_on_src(60, 95, TC_SRC_LIVE);
    tc_synth_note_on_src(67, 95, TC_SRC_LIVE);
    for (int b = 0; b < 1378; b++) step_block(bl, br); /* 1.0 s fill */
    tc.freeze = 1;
    tc_synth_all_off();
    double s1_e = 0, s5_e = 0;
    int32_t fpk = 0;
    uint32_t five_s = (TC_FS * 5u) / TC_CTL;
    for (uint32_t b = 0; b < five_s; b++) {
        step_block(bl, br);
        for (uint32_t i = 0; i < TC_CTL; i++) {
            if (abs(bl[i]) > fpk) fpk = abs(bl[i]);
            if (b < 1378u) s1_e += (double)bl[i] * (double)bl[i];
            if (b >= five_s - 1378u) s5_e += (double)bl[i] * (double)bl[i];
        }
    }
    double s5_rms = sqrt(s5_e / (double)(1378u * TC_CTL));
    double s5_db = 20.0 * log10((s5_rms + 1e-6) / 32768.0);
    double fr_diff = 20.0 * log10((sqrt(s5_e) + 1e-6) / (sqrt(s1_e) + 1e-6));
    printf("FREEZE 5s stability: peak=%d, final_rms=%.2f dB (target -40..-12), drift=%+.2f dB\n", fpk, s5_db, fr_diff);
    if (fpk >= 32700 || s5_db < -40.0 || s5_db > -12.0 || fr_diff > 3.0) { printf("  FAIL freeze check!\n"); fail = 1; }

    /* Test 4: A4 = 440.0 Hz Tuning (KS & Modal) */
    uint8_t tune_w[4] = {0, 5, 8, 9};
    int16_t cap[8192];
    for (int t = 0; t < 4; t++) {
        reset_dsp(tune_w[t]);
        tc.cloud = 0; tc.hall = 0; tc.trem = 0; tc.alive = 0; tc.layer = 0;
        tc_synth_note_on_src(69, 96, TC_SRC_LIVE);
        for (int b = 0; b < 40; b++) step_block(bl, br); /* skip attack */
        for (int b = 0; b < 256; b++) {
            step_block(bl, br);
            for (int i = 0; i < (int)TC_CTL; i++) cap[b * TC_CTL + i] = bl[i];
        }
        double hz = measure_freq_hz(cap, 8192);
        double cents = (hz > 10.0) ? (1200.0 * log2(hz / 440.0)) : 999.0;
        printf("Tuning A4 %-14s: %.2f Hz (%+.1f cents, target ±15.0)\n", TC_WORLDS[tune_w[t]].name, hz, cents);
        if (fabs(cents) > 15.0) { printf("  FAIL tuning!\n"); fail = 1; }
    }

    /* Test 5: Multi-Timbral Loop (01 FELT PIANO loop + live 16 DEEP PULSE) */
    reset_dsp(0);
    tc_synth_note_on_world(60, 92, TC_SRC_LOOP, 0, 58, 19, 20, 28, 6);
    tc_synth_note_on_world(64, 88, TC_SRC_LOOP, 0, 58, 19, 20, 28, 6);
    tc.world = 15; /* switch live to 16 DEEP PULSE */
    tc_synth_note_on_src(48, 96, TC_SRC_LIVE);
    int32_t mpk = 0; double msum = 0;
    for (int b = 0; b < 1000; b++) {
        step_block(bl, br);
        for (int i = 0; i < (int)TC_CTL; i++) {
            if (abs(bl[i]) > mpk) mpk = abs(bl[i]);
            msum += bl[i];
        }
    }
    double mdc = msum / (1000.0 * TC_CTL);
    printf("Multi-Timbral (01 loop + 16 live): peak=%d, dc=%+.1f\n", mpk, mdc);
    if (mpk >= 32700 || fabs(mdc) >= 64.0) { printf("  FAIL multi-timbral!\n"); fail = 1; }

    /* Test 6: Pocket Groove (02 UK GARAGE + 03 HOUSE 4x4) at LEVEL=70% + 3-note Chord + Pump */
    for (int gp = 2; gp <= 3; gp++) {
        reset_dsp(10); /* 11 TAPE SWARM with pump */
        tc.groove_pat = (uint8_t)gp; tc.groove_lvl = 89; tc.swing = 58;
        tc.groove_playing = 1;
        tc_synth_note_on_src(60, 92, TC_SRC_LIVE);
        tc_synth_note_on_src(64, 90, TC_SRC_LIVE);
        tc_synth_note_on_src(67, 88, TC_SRC_LIVE);
        int32_t gpk = 0; double gsum = 0, gsum2 = 0;
        uint32_t nblk = (TC_FS * 2u) / TC_CTL;
        for (uint32_t b = 0; b < nblk; b++) {
            step_block(bl, br);
            for (uint32_t i = 0; i < TC_CTL; i++) {
                if (abs(bl[i]) > gpk) gpk = abs(bl[i]);
                gsum += bl[i];
                gsum2 += (double)bl[i] * (double)bl[i];
            }
        }
        double gdc = gsum / (double)(nblk * TC_CTL);
        double gdb = 20.0 * log10((sqrt(gsum2 / (double)(nblk * TC_CTL)) + 1e-6) / 32768.0);
        printf("Groove %02d %-12s (70%%) + Chord: peak=%d, rms=%.2f dB, dc=%+.1f\n", gp, TC_GRV_NAMES[gp - 1], gpk, gdb, gdc);
        if (gpk >= 32700 || fabs(gdc) >= 64.0) { printf("  FAIL groove test!\n"); fail = 1; }
    }

    /* Test 7: Master Warmth Tilt (WARM & AIR) */
    for (int tm = 0; tm <= 2; tm += 2) {
        reset_dsp(0);
        tc.master_tone = (uint8_t)tm;
        tc_synth_note_on_src(60, 96, TC_SRC_LIVE);
        tc_synth_note_on_src(67, 96, TC_SRC_LIVE);
        int32_t tpk = 0; double tsum = 0;
        uint32_t nblk = (TC_FS * 1u) / TC_CTL;
        for (uint32_t b = 0; b < nblk; b++) {
            step_block(bl, br);
            for (uint32_t i = 0; i < TC_CTL; i++) {
                if (abs(bl[i]) > tpk) tpk = abs(bl[i]);
                tsum += bl[i];
            }
        }
        double tdc = tsum / (double)(nblk * TC_CTL);
        printf("Master Tilt %-6s: peak=%d, dc=%+.1f\n", tm == 0 ? "WARM" : "AIR", tpk, tdc);
        if (tpk >= 32700 || fabs(tdc) >= 64.0) { printf("  FAIL tilt test!\n"); fail = 1; }
    }

    /* Test 8: Dotted-1/8 Delay at CLOUD=0, HALL=0 & Smart Auto-Sub */
    reset_dsp(0);
    tc.cloud = 0; tc.hall = 0; tc.delay_mode = TC_DLY_DOT8; tc.alive = 64; tc.color = 64;
    tc_synth_note_on_src(60, 96, TC_SRC_LIVE);
    tc_synth_note_on_src(67, 96, TC_SRC_LIVE);
    for (int b = 0; b < 180; b++) step_block(bl, br);
    tc_synth_all_off();
    for (int b = 0; b < 320; b++) step_block(bl, br);
    int32_t echo_pk = 0, dpk = 0;
    for (int b = 0; b < 300; b++) {
        step_block(bl, br);
        for (int i = 0; i < (int)TC_CTL; i++) {
            int32_t a = abs(bl[i]);
            if (a > echo_pk) echo_pk = a;
            if (a > dpk) dpk = a;
        }
    }
    printf("Delay DOT 1/8 (CLOUD=0, HALL=0): echo_tail_peak=%d (target > 64)\n", echo_pk);
    if (echo_pk <= 64 || dpk >= 32700) { printf("  FAIL delay test!\n"); fail = 1; }

    reset_dsp(0);
    tc.play_mode = TC_PLAY_TRIAD; tc.auto_sub = 1;
    tc_synth_key_down(7, 96); /* C4 TRIAD + C3 auto-sub */
    int32_t spk = 0; double ssum = 0;
    for (int b = 0; b < 800; b++) {
        step_block(bl, br);
        for (int i = 0; i < (int)TC_CTL; i++) {
            if (abs(bl[i]) > spk) spk = abs(bl[i]);
            ssum += bl[i];
        }
    }
    double sdc = ssum / (800.0 * TC_CTL);
    printf("Smart Auto-Sub (TRIAD + -1 OCT): peak=%d, dc=%+.1f\n", spk, sdc);
    if (spk >= 32700 || fabs(sdc) >= 64.0) { printf("  FAIL auto-sub test!\n"); fail = 1; }

    printf("=== RESULT: %s ===\n", fail ? "FAIL" : "ALL PASS");
    return fail;
}
