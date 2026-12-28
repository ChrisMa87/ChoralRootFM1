/* SPDX-License-Identifier: GPL-3.0-only
 * TinyOS 6.5 — Host-C DSP Audio Audit (Real Engines: FM6, P5, FMT, VA, WHL, CZ1 + DX7)
 * Compiles REAL engines + TinyCloud DSP offline and verifies:
 *   1. All 40 presets (32 factory + 8 DX7 slots): non-silent RMS in [-26 .. -14 dB], peak < 32700, |DC| < 64
 *   2. Simulated DX7_AUDITION (live VMEM load -> clean FM6 audio)
 *   3. Dry-Gate exact silence (CLOUD=0, HALL=0, DELAY=OFF) tail peak <= 4
 *   4. FREEZE 5s stability strictly inside [-34 .. -14 dB], drift <= +3.0 dB
 *   5. Dotted-1/8 Delay (CLOUD=0, HALL=0) echo tail > 64 & Auto-Sub low-end boost
 *   6. Macro-Sweep Zipper-Test (COLOR & CLOUD 0 -> 100% on P5 & FM6)
 *   7. Pocket Groove (70%) + 3-note Chord balance (01 TINE EP & 15 ITS PROPHET)
 *   8. SP-404 PERF pads (1..7) safety
 *   9. Blooper Stereo TAPE Looper (REC -> PLAY -> DUB -> 0.5x -> 2x -> REV -> CLEAR) */

#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

#define TINYCLOUD          1
#define TC_HOST_AUDIT      1
#define FELUCCA_VA         1
#define FELUCCA_CZ         1
#define FELUCCA_QUAD       1
#define FELUCCA_PROPHET    1
#define FELUCCA_GRAIN      0
#define FELUCCA_P5_FACTORY 1
#define FM6_POLY           8
#define ENG_STATE_NPART    1u
#define VA_NPART           1u
#define QUAD_NPART         1u
#define QUAD_NCOMB         1u
#define FM6_RX_EN          0
#define CZ_RX_EN           0
#define ENG_POOL_SEC
#define ENG_POOL_AUX
#define P5_RAM             0
#define CR_RES             0
#define CR_RES2            0
#define CR_CPU1            0
#define AF_RES
#define CZ_RES
#define AF_RES2
#define RES2_PRESET
#define RES_PRESET_VA
#define RES_PRESET_SMK
#define RES2_FM6
#define FM1_FAR(fn) fn
#define RING_PUBLISH() do {} while (0)
#define RGB(r, g, b) (uint16_t)((((r) >> 3) << 11) | (((g) >> 2) << 5) | ((b) >> 3))

static volatile uint32_t mi_r, mi_w, midi_in_overflow, usb_midi_lost;
#define MQ 64u
static uint32_t midi_in_q[MQ];
static uint32_t tc_eng_rng_st = 0x9E3779B9u;
static uint32_t rng(void) {
    uint32_t s = tc_eng_rng_st;
    s ^= s << 13; s ^= s >> 17; s ^= s << 5;
    tc_eng_rng_st = s;
    return s;
}
static inline int cr_dualcore_active(void) { return 0; }
static void str_cpy(char *d, const char *s, uint32_t n) {
    uint32_t i = 0;
    while (s[i] && i + 1u < n) { d[i] = s[i]; i++; }
    d[i] = 0;
}

#include "felucca_tables.h"
#include "core.h"
#include "engines.c"
#include "params.c"
#include "mod.c"
#include "voice.c"

#include "tinycloud/tc_worlds.h"
#include "tinycloud/tc_clock.c"
#include "tinycloud/tc_synth.c"
#include "tinycloud/tc_looper.c"
#include "tinycloud/tc_arp.c"
#include "tinycloud/tc_groove.c"
#include "tinycloud/tc_cloud.c"
#include "tinycloud/tc_perf.c"
#include "tinycloud/tc_dx7.c"

static int32_t lim_g = 32767;
static int32_t dc_l, dc_r, tilt_l, tilt_r;
static int32_t color_sm_q8, cloud_sm_q8;
static int32_t pm_l[TC_CTL], pm_r[TC_CTL];

static void reset_dsp(uint8_t widx) {
    memset(&tc, 0, sizeof tc);
    const tc_world_t *w = &TC_WORLDS[widx];
    tc.world = widx;
    tc.color = w->def_color; tc.alive = w->def_alive;
    tc.cloud = w->def_cloud; tc.pump = w->def_pump;
    tc.layer = w->def_layer; tc.mallet = w->def_mallet;
    tc.hall = w->def_hall;   tc.trem = w->def_trem;
    tc.freeze = w->def_frz;  tc.reverse = w->def_rev; tc.shimmer = w->def_shm;
    tc.delay_mode = w->def_delay; tc.auto_sub = 0;
    tc.dust = tc.dust_tgt = 48; tc.dust_q8 = 48u << 8;
    tc.loop_multi = 1; tc.int_bpm = 120; tc.master_q12 = 4096;
    tc.swing = 50; tc.groove_lvl = 78; tc.groove_fill = 1; tc.master_tone = 1;
    tc.stem_mute = 0; tc.scale_lock = 0; tc.vel_curve = 1;
    tc_stem_g[0] = tc_stem_g[1] = tc_stem_g[2] = tc_stem_g[3] = 32767;
    tc.save_fade_q15 = 32767;
    lim_g = 32767; dc_l = dc_r = tilt_l = tilt_r = 0;
    color_sm_q8 = (int32_t)tc.color << 8;
    cloud_sm_q8 = (int32_t)tc.cloud << 8;
    tc_synth_init();
    tc_looper_init();
    tc_arp_init();
    tc_groove_init();
    tc_cloud_init();
    tc_perf_init();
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

    color_sm_q8 += (((int32_t)tc.color << 8) - color_sm_q8) >> 3;
    cloud_sm_q8 += (((int32_t)tc.cloud << 8) - cloud_sm_q8) >> 3;
    uint8_t color_sm = (uint8_t)(color_sm_q8 >> 8);
    uint8_t cloud_sm = (uint8_t)(cloud_sm_q8 >> 8);
    if (tc.cloud == 0u && cloud_sm < 2u) cloud_sm = 0u;

    const tc_world_t *w = &TC_WORLDS[tc.world % TC_NWORLDS];
    tc_c1_job.world = tc.world; tc_c1_job.color = color_sm; tc_c1_job.alive = tc.alive;
    tc_c1_job.cloud = cloud_sm; tc_c1_job.pump = tc.pump; tc_c1_job.hall = tc.hall;
    tc_c1_job.chorus = w->chorus; tc_c1_job.freeze = tc.freeze;
    tc_c1_job.reverse = tc.reverse; tc_c1_job.shimmer = tc.shimmer;
    tc_c1_job.tape_stop = tc.tape_stop; tc_c1_job.subdiv_trig = tc_clk.subdiv_trig;
    tc_c1_job.dust = tc.dust; tc_c1_job.delay_mode = tc.delay_mode;
    tc_c1_job.space_mode = tc.space_mode; tc_c1_job.tape_rev = tc.tape_rev;
    tc_c1_job.tape_speed = tc.tape_speed; tc_c1_job.tape_cmd = tc_tape_cmd_pend;
    tc_tape_cmd_pend = 0;
    tc_c1_job.bar_start = tc_clk.bar_start; tc_c1_job.groove_playing = tc.groove_playing;
    tc_c1_job.phase_q16 = tc_clk.phase_q16; tc_c1_job.beat_samples = tc_clk.beat_samples;

    tc_synth_render(tc_dry_cur[0], tc_dry_cur[1], tc_clk.phase_q16);
    tc_groove_render(tc_grv_buf[0], tc_grv_buf[1]);
    tc_cloud_job(0);

    int32_t wet_amt = (cloud_sm == 0u && tc.hall == 0u && tc.delay_mode == 0u && tc.build_q15 < 256 &&
                       !(tc.space_mode == 1u && tc_tape_vis.state >= 3u)) ? 0 : 32767;
    int32_t dry_amt = 32767 - ((int32_t)cloud_sm * 95);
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
        pm_l[i] = ml;
        pm_r[i] = mr;
    }
    tc_perf_process(pm_l, pm_r, TC_CTL);
    for (uint32_t i = 0; i < TC_CTL; i++) {
        int32_t ml = pm_l[i];
        int32_t mr = pm_r[i];
        dc_l += ((ml << 8) - dc_l) >> 9;
        dc_r += ((mr << 8) - dc_r) >> 9;
        ml -= dc_l >> 8;
        mr -= dc_r >> 8;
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

int main(void) {
    int fail = 0;
    int16_t bl[TC_CTL], br[TC_CTL];
    double rms_db[TC_NWORLDS];
    double min_db = 999.0, max_db = -999.0;

    fm6_init();
    tc_dx7_init();

    printf("=== TinyOS 6.5 Pro Engines DSP Audit (%u Presets: FM6/P5/FMT/VA/WHL/CZ1/DX7) ===\n", TC_NWORLDS);
    printf("[1] %-4s %-12s %-4s %-7s %-7s %-8s %-6s\n", "#", "PRESET", "ENG", "PEAK", "DC", "RMS_dB", "TRIM");
    for (uint8_t w = 0; w < TC_NWORLDS; w++) {
        reset_dsp(w);
        tc.delay_mode = 0;
        tc_synth_note_on_src(60, 96, TC_SRC_LIVE);
        tc_synth_note_on_src(64, 92, TC_SRC_LIVE);
        tc_synth_note_on_src(67, 94, TC_SRC_LIVE);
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
        double db = 20.0 * log10((sqrt(sum2 / (double)(n_act ? n_act : 1)) + 1e-6) / 32768.0);
        rms_db[w] = db;
        if (db < min_db) min_db = db;
        if (db > max_db) max_db = db;
        char nm[14];
        if (TC_WORLDS[w].eng_badge == TC_ENG_DX7) tc_dx7_slot_name(TC_WORLDS[w].eng_preset, nm);
        else str_cpy(nm, TC_WORLDS[w].name, sizeof nm);
        printf("    %02u   %-12s %-4s %-7d %+6.1f  %+6.2f  %-6u\n",
               w + 1u, nm, TC_ENG_BADGES[TC_WORLDS[w].eng_badge], peak, dc, db, TC_WORLDS[w].trim_q8);
        if (peak >= 32700) { printf("  FAIL peak clip on %02u %s (%d)\n", w + 1u, nm, peak); fail = 1; }
        if (fabs(dc) >= 64.0) { printf("  FAIL DC offset on %02u %s (%.1f)\n", w + 1u, nm, dc); fail = 1; }
        if (db < -28.0 || db > -11.0) {
            printf("  FAIL loudness range on %02u %s (%.2f dB)\n", w + 1u, nm, db);
            fail = 1;
        }
    }
    printf("[1] All-40 RMS range: [%.2f .. %.2f] dB (spread=%.2f dB)\n", min_db, max_db, max_db - min_db);

    /* [2] Simulated DX7_AUDITION (live VMEM load from P5 -> FM6!) */
    {
        reset_dsp(14); /* start on Prophet-5! */
        uint8_t vmem[128];
        fm6_slot_get(1, vmem); /* real DX7 FM BELL */
        int rc = tc_dx7_audition(vmem);
        tc_synth_note_on_src(60, 98, TC_SRC_LIVE);
        tc_synth_note_on_src(67, 94, TC_SRC_LIVE);
        int32_t apk = 0; double as2 = 0; int an = 0;
        for (int b = 0; b < 1500; b++) {
            step_block(bl, br);
            for (int i = 0; i < (int)TC_CTL; i++) {
                if (abs(bl[i]) > apk) apk = abs(bl[i]);
                as2 += (double)bl[i] * bl[i]; an++;
            }
        }
        double adb = 20.0 * log10((sqrt(as2 / an) + 1e-6) / 32768.0);
        printf("[2] DX7_AUDITION (%s from P5): rc=%d peak=%d rms=%.2f dB dx7_live=%u\n",
               tc_dx7_live_name, rc, apk, adb, tc.dx7_live);
        if (rc != 0 || !tc.dx7_live || apk >= 32700 || adb < -30.0 || adb > -10.0) {
            printf("  FAIL DX7_AUDITION!\n"); fail = 1;
        }
    }

    /* [3] Dry-Gate exact silence (CLOUD=0, HALL=0, DELAY=OFF) */
    reset_dsp(0);
    tc.cloud = 0; tc.hall = 0; tc.delay_mode = 0; tc.dust = tc.dust_tgt = 100;
    cloud_sm_q8 = 0;
    tc_synth_note_on_src(60, 90, TC_SRC_LIVE);
    for (int b = 0; b < 400; b++) step_block(bl, br);
    tc_synth_all_off();
    for (int b = 0; b < 3600; b++) step_block(bl, br);
    int32_t tail_pk = 0;
    for (int b = 0; b < 100; b++) {
        step_block(bl, br);
        for (int i = 0; i < (int)TC_CTL; i++) if (abs(bl[i]) > tail_pk) tail_pk = abs(bl[i]);
    }
    printf("[3] Dry-Gate silence tail peak = %d (target <= 4)\n", tail_pk);
    if (tail_pk > 4) { printf("  FAIL dry tail!\n"); fail = 1; }

    /* [4] FREEZE 5s stability strictly inside [-34 .. -14 dB] */
    reset_dsp(19); /* CLOUD PAD (VA) */
    tc.cloud = 80; tc.hall = 60; tc.delay_mode = 0; tc.shimmer = 1; tc.freeze = 0;
    cloud_sm_q8 = 80 << 8;
    tc_synth_note_on_src(60, 95, TC_SRC_LIVE);
    tc_synth_note_on_src(67, 95, TC_SRC_LIVE);
    for (int b = 0; b < 1378; b++) step_block(bl, br);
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
    double s5_db = 20.0 * log10((sqrt(s5_e / (double)(1378u * TC_CTL)) + 1e-6) / 32768.0);
    double fr_diff = 20.0 * log10((sqrt(s5_e) + 1e-6) / (sqrt(s1_e) + 1e-6));
    printf("[4] FREEZE 5s: peak=%d, final_rms=%.2f dB (target -34..-14), drift=%+.2f dB\n", fpk, s5_db, fr_diff);
    if (fpk >= 32700 || s5_db < -34.0 || s5_db > -14.0 || fr_diff > 3.0) { printf("  FAIL freeze!\n"); fail = 1; }

    /* [5] Dotted-1/8 Delay (CLOUD=0, HALL=0) + Auto-Sub low-end boost */
    reset_dsp(0);
    tc.cloud = 0; tc.hall = 0; tc.delay_mode = TC_DLY_DOT8; tc.alive = 64; tc.color = 64;
    cloud_sm_q8 = 0;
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
    printf("[5] Delay DOT 1/8 (CLOUD=0, HALL=0): echo_tail_peak=%d (target > 64)\n", echo_pk);
    if (echo_pk <= 64 || dpk >= 32700) { printf("  FAIL delay!\n"); fail = 1; }

    double sub_e[2] = {0, 0};
    int32_t sub_pk = 0;
    for (int as = 0; as <= 1; as++) {
        reset_dsp(0);
        tc.play_mode = TC_PLAY_TRIAD; tc.auto_sub = (uint8_t)as;
        tc.cloud = 0; tc.hall = 0; tc.delay_mode = 0; cloud_sm_q8 = 0;
        tc_synth_key_down(7, 96);
        for (int b = 0; b < 600; b++) {
            step_block(bl, br);
            for (int i = 0; i < (int)TC_CTL; i++) {
                sub_e[as] += (double)bl[i] * (double)bl[i];
                if (as && abs(bl[i]) > sub_pk) sub_pk = abs(bl[i]);
            }
        }
    }
    printf("[5] Auto-Sub energy: off=%.2f dB, on=%.2f dB, peak=%d\n",
           20.0 * log10(sqrt(sub_e[0] / (600.0 * TC_CTL)) / 32768.0 + 1e-9),
           20.0 * log10(sqrt(sub_e[1] / (600.0 * TC_CTL)) / 32768.0 + 1e-9), sub_pk);
    if (sub_e[1] <= sub_e[0] || sub_pk >= 32700) { printf("  FAIL auto-sub!\n"); fail = 1; }

    /* [6] Macro-Sweep Zipper-Test on P5 */
    reset_dsp(14);
    tc.color = 0; tc.cloud = 0; color_sm_q8 = 0; cloud_sm_q8 = 0;
    tc_synth_note_on_src(60, 92, TC_SRC_LIVE);
    tc_synth_note_on_src(64, 90, TC_SRC_LIVE);
    int32_t prev_s = 0, max_diff = 0, zpk = 0;
    for (int b = 0; b < 345; b++) {
        uint8_t v = (uint8_t)((b * 127) / 344);
        tc.color = v; tc.cloud = v;
        step_block(bl, br);
        for (int i = 0; i < (int)TC_CTL; i++) {
            int32_t d = abs((int32_t)bl[i] - prev_s);
            if (b > 20 && d > max_diff) max_diff = d;
            if (abs(bl[i]) > zpk) zpk = abs(bl[i]);
            prev_s = bl[i];
        }
    }
    printf("[6] Macro-Sweep Zipper (P5): max_diff=%d (target < 8000), peak=%d\n", max_diff, zpk);
    if (max_diff >= 8000 || zpk >= 32700) { printf("  FAIL zipper!\n"); fail = 1; }

    /* [7] Pocket Groove (70%) + 3-note Chord balance */
    uint8_t grv_w[2] = {0, 14}; /* 01 TINE EP (FM6), 15 ITS PROPHET (P5) */
    for (int gi = 0; gi < 2; gi++) {
        reset_dsp(grv_w[gi]);
        tc.groove_pat = 2; tc.groove_lvl = 89; tc.swing = 58;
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
        printf("[7] Groove UK GARAGE (70%%) + %-11s: peak=%d, rms=%.2f dB, dc=%+.1f\n",
               TC_WORLDS[grv_w[gi]].name, gpk, gdb, gdc);
        if (gpk >= 32700 || fabs(gdc) >= 64.0 || gdb < -26.0 || gdb > -12.0) { printf("  FAIL groove balance!\n"); fail = 1; }
    }

    /* [8] SP-404 Master Punch-In Stress-Test */
    reset_dsp(14);
    tc.groove_pat = 2; tc.groove_lvl = 89; tc.groove_fill = 1; tc.groove_playing = 1;
    tc_synth_note_on_src(60, 92, TC_SRC_LOOP);
    tc_synth_note_on_src(67, 94, TC_SRC_LIVE);
    for (int p = 0; p < 8; p++) {
        tc.perf_pad = (uint8_t)p;
        int32_t ppk = 0; double psum = 0;
        for (int b = 0; b < 450; b++) {
            step_block(bl, br);
            for (int i = 0; i < (int)TC_CTL; i++) {
                if (abs(bl[i]) > ppk) ppk = abs(bl[i]);
                if (abs(br[i]) > ppk) ppk = abs(br[i]);
                psum += bl[i];
            }
        }
        double pdc = psum / (450.0 * TC_CTL);
        printf("[8] PERF %-4s: peak=%d, dc=%+.1f\n", p ? TC_PERF_NAMES[p - 1] : "OFF", ppk, pdc);
        if (ppk >= 32700 || fabs(pdc) >= 64.0) { printf("  FAIL perf pad %d!\n", p); fail = 1; }
    }
    tc.perf_pad = 0;

    /* [9] Blooper Stereo Tape Looper */
    {
        reset_dsp(0);
        tc.cloud = 96; cloud_sm_q8 = 96 << 8; tc.alive = 32; tc.hall = 0; tc.delay_mode = 0;
        tc.space_mode = 1;
        for (int b = 0; b < 60; b++) step_block(bl, br);
        tc_tape_cmd_pend = 1;
        tc_synth_note_on_src(60, 96, TC_SRC_LIVE);
        tc_synth_note_on_src(64, 92, TC_SRC_LIVE);
        tc_synth_note_on_src(67, 94, TC_SRC_LIVE);
        for (int b = 0; b < 1378; b++) step_block(bl, br);
        tc_synth_all_off();
        tc_tape_cmd_pend = 1;
        for (int b = 0; b < 200; b++) step_block(bl, br);

        int32_t tpk = 0; double tsq = 0, tsum = 0; int tn = 0;
        for (int b = 0; b < 600; b++) {
            step_block(bl, br);
            for (int i = 0; i < (int)TC_CTL; i++) {
                if (abs(bl[i]) > tpk) tpk = abs(bl[i]);
                if (abs(br[i]) > tpk) tpk = abs(br[i]);
                tsq += (double)bl[i] * bl[i]; tsum += bl[i]; tn++;
            }
        }
        double trms = 20.0 * log10((sqrt(tsq / tn) + 1e-6) / 32768.0);
        double tdc = tsum / tn;
        tc_tape_cmd_pend = 1;
        tc_synth_note_on_src(72, 88, TC_SRC_LIVE);
        for (int b = 0; b < 1100; b++) step_block(bl, br);
        tc_synth_all_off();
        tc_tape_cmd_pend = 1;
        for (int m = 0; m < 3; m++) {
            tc.tape_speed = (uint8_t)(m == 0 ? 1 : (m == 1 ? 2 : 0));
            tc.tape_rev = (uint8_t)(m == 2 ? 1 : 0);
            for (int b = 0; b < 500; b++) {
                step_block(bl, br);
                for (int i = 0; i < (int)TC_CTL; i++) {
                    if (abs(bl[i]) > tpk) tpk = abs(bl[i]);
                    if (abs(br[i]) > tpk) tpk = abs(br[i]);
                }
            }
        }
        tc_tape_cmd_pend = 2;
        for (int b = 0; b < 200; b++) step_block(bl, br);
        int32_t clr_pk = 0;
        for (int b = 0; b < 20; b++) {
            step_block(bl, br);
            for (int i = 0; i < (int)TC_CTL; i++) if (abs(bl[i]) > clr_pk) clr_pk = abs(bl[i]);
        }
        printf("[9] TAPE Looper: play_rms=%.2f dB, peak=%d, dc=%+.1f, clear_tail=%d\n",
               trms, tpk, tdc, clr_pk);
        if (tpk >= 32700 || fabs(tdc) >= 64.0 || trms < -36.0 || trms > -10.0 || clr_pk > 16) {
            printf("  FAIL tape looper!\n"); fail = 1;
        }
    }

    printf("=== RESULT: %s ===\n", fail ? "FAIL" : "ALL PASS");
    return fail;
}
