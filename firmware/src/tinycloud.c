/* SPDX-License-Identifier: GPL-3.0-only
 * TinyOS 6.5 — Pro Engines + DX7 Library & .syx Studio (M-VAVE FM-1)
 * Real synthesis engines: FM6 (DX7), P5 (Prophet-5), FMT (QUAD), VA, WHEEL, CZ-1
 * + 8 Persistent User DX7 Slots + Daylight/Dusk UI + Blooper Tape + Pocket Groove.
 * Flashing/OTA/Bootguard/FM-1_920 identity untouched. */

#define TINYCLOUD        1
#define FELUCCA_FLASH    1
#define FELUCCA_OTA      1
#define FELUCCA_OTA_DRYRUN 0
#define FELUCCA_CDC      0
#define FELUCCA_UAC      0
#define FELUCCA_UART     1
#define FELUCCA_KEYCAPS  0
#define CR_BLE           0
#define CR_USB_HOST      0
#define CR_CPU1          1
#define CR_RES           1
#define CR_RES2          1
#define CV_ROWS          64u   /* 240x64 canvas = 30,720 B in .pool (leaves 24,576 B free!) */

#ifndef FELUCCA_ID
#define FELUCCA_ID "FM-1_920"
#endif
#ifndef FELUCCA_VERSION
#define FELUCCA_VERSION "TinyOS 6.5"
#endif

/* Real synthesis engines on TinyOS (shared union, 1 active engine on Core 0) */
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
#define ENG_POOL_SEC       __attribute__((section(".pool")))
#define ENG_POOL_AUX       /* placed in .bss so .pool keeps >= 17 KiB free */
#ifndef TC_HOST_AUDIT
#define P5_RAM             1
#endif

#define RING_PUBLISH() __asm__ volatile("" ::: "memory")

/* ------------------------------------------------------------- HAL --- */
#include <stdint.h>
#include "fm1_time.h"
#include "fm1_sys.h"
#include "fm1_irq.h"
#include "fm1_guard.h"

static void cr_sense_hook(uint32_t col, uint32_t rowbit, uint32_t v, uint32_t driven);
static int  cr_sense_drive_hook(uint32_t col, uint32_t rowbit);
static int  cr_sense_led_ok_hook(uint32_t col, uint32_t rowbit);
static void cr_sense_probe_hook(uint32_t col, uint32_t v, uint32_t pressed);
#define FM1_INPUT_PROBE(c, v, p)     cr_sense_probe_hook(c, v, p)
#define FM1_INPUT_ANALOG(c, r, v, d) cr_sense_hook(c, r, v, d)
#define FM1_INPUT_DRIVE(c, r)        cr_sense_drive_hook(c, r)
#define FM1_INPUT_LED_OK(c, r)       cr_sense_led_ok_hook(c, r)

#include "fm1_input.h"
#include "fm1_timer.h"
#include "fm1_audio.h"
#include "fm1_adc.h"
#include "fm1_lcd_hw.h"
#include "fm1_cpu1.h"

#define AF_RES         __attribute__((section(".res.font")))
#define CZ_RES         __attribute__((section(".res.cz")))
#define AF_RES2        __attribute__((section(".res2.kern")))
#define RES2_PRESET    __attribute__((section(".res2.preset")))
#define RES_PRESET_VA  __attribute__((section(".res2.preset")))
#define RES_PRESET_SMK __attribute__((section(".res2.preset")))
#define RES2_FM6       __attribute__((section(".res2.fm6")))

static volatile uint32_t fm1_ms;
#define ST_NOW_MS() fm1_ms
#include "cr_bootguard.h"
struct bootguard bootguard __attribute__((section(".noinit")));
uint8_t cr_safe;
#define ST_BLOCKED() (cr_safe)
#include "cr_cpu1.h"

/* ----------------------------------------------------- base, display --- */
#include "libc.c"
#include "lcd.c"
#include "gfx.c"

/* ----------------------------------------------- Real synth engines --- */
#include "felucca_tables.h"
#include "core.h"
/* Minimal shims for the real synthesis engines (no legacy UI/app) */
static uint32_t tc_eng_rng_st = 0x9E3779B9u;
static uint32_t rng(void) {
    uint32_t s = tc_eng_rng_st;
    s ^= s << 13; s ^= s >> 17; s ^= s << 5;
    tc_eng_rng_st = s;
    return s;
}
/* P5 runs strictly 1-core (4 rock-solid voices on Core 0 ~1.5 ms, never 8) */
static inline int cr_dualcore_active(void) { return 0; }
#include "engines.c"
#include "params.c"
#include "mod.c"
#include "cr_sense.c"
#include "voice.c"

/* ------------------------------------------------------ panel, MIDI --- */
static uint8_t fx_lowcut;
#include "panel.c"
#include "usb.c"
#include "midi_uart.c"

/* ----------------------------------------------------- TinyOS 6.5 ----- */
#include "tinycloud/tc_worlds.h"
#include "tinycloud/tc_clock.c"
#include "tinycloud/tc_synth.c"
#include "tinycloud/tc_looper.c"
#include "tinycloud/tc_arp.c"
#include "tinycloud/tc_groove.c"
#include "tinycloud/tc_cloud.c"
#include "tinycloud/tc_perf.c"

/* --------------------------------------------------- Audio DMA & ISR --- */
#define HALF_WORDS (TC_HALF_FRAMES * 2u)
#define OUT_SHIFT  7
static int32_t abuf[2u * HALF_WORDS] __attribute__((aligned(4)));
#define SCOPE_N 256u
static int16_t scope_buf[SCOPE_N];
static uint32_t scope_w;
static uint32_t st_holes;
static int32_t tc_lim_gain_q15 = 32767;
static int32_t tc_build_seq_q15;
static int32_t tc_hpf_lp_l, tc_hpf_lp_r;
static int32_t tc_dc_l, tc_dc_r;
static int32_t tc_tilt_l, tc_tilt_r;
static int32_t tc_color_sm_q8, tc_cloud_sm_q8;
static int32_t tc_pm_l[TC_CTL], tc_pm_r[TC_CTL];
static int32_t tc_rms_env;
static uint32_t tc_prof_c0_peak, tc_prof_c1_peak, tc_prof_halves;

#define DBG_MAGIC 0x44424731u
struct felucca_dbg {
    uint32_t magic, halves, max_us, nested, in_audio, late, timer_irqs, ui_frames;
    uint32_t last_us, cpu_q8, boots;
    uint32_t stage, page, home;
    uint32_t prev_stage, prev_page, prev_home, prev_rst, prev_frames;
} felucca_dbg __attribute__((section(".noinit")));
#define CR_STAGE(n) (felucca_dbg.stage = (n))
static volatile uint32_t t5_nested_ticks;

static int audio_loud(void)
{
    uint32_t i;
    for (i = 0; i < SCOPE_N; i++)
        if (scope_buf[i] > 32 || scope_buf[i] < -32) return 1;
    return 0;
}

static void tc_audio_block(int32_t *out, uint32_t n)
{
    uint32_t i;
    tc_midi_drain_isr();
    tc_synth_drain_events();
    tc_clock_step_block(n);

    /* 1-Bar MPC Scene Smooth-Morph */
    if (tc.morph_active) {
        tc.morph_pos += n;
        if (tc.morph_pos >= tc.morph_len) {
            tc.color  = tc.morph_tgt[0]; tc.alive  = tc.morph_tgt[1];
            tc.cloud  = tc.morph_tgt[2]; tc.pump   = tc.morph_tgt[3];
            tc.layer  = tc.morph_tgt[4]; tc.mallet = tc.morph_tgt[5];
            tc.hall   = tc.morph_tgt[6]; tc.trem   = tc.morph_tgt[7];
            tc.morph_active = 0;
        } else {
            uint32_t q = (tc.morph_pos * 256u) / tc.morph_len;
            #define TC_MORPH_CH(dst, i) do { \
                int32_t a_ = tc.morph_start[i], b_ = tc.morph_tgt[i]; \
                (dst) = (uint8_t)(a_ + (((b_ - a_) * (int32_t)q) >> 8)); \
            } while (0)
            TC_MORPH_CH(tc.color,  0); TC_MORPH_CH(tc.alive,  1);
            TC_MORPH_CH(tc.cloud,  2); TC_MORPH_CH(tc.pump,   3);
            TC_MORPH_CH(tc.layer,  4); TC_MORPH_CH(tc.mallet, 5);
            TC_MORPH_CH(tc.hall,   6); TC_MORPH_CH(tc.trem,   7);
            #undef TC_MORPH_CH
        }
        tc.ui_dirty_cc = 1;
    }

    /* One-Finger Build-Up Riser (SEQ hold over 2/4 bars; 16 ms click-free drop!) */
    if (tc.build_held) {
        uint32_t bsamples = tc_clk.beat_samples * 4u * (uint32_t)(tc.build_bars == 4u ? 4u : 2u);
        uint32_t step = (bsamples > 32u) ? ((n * 32767u) / bsamples) : 128u;
        if (step < 1u) step = 1u;
        tc_build_seq_q15 += (int32_t)step;
        if (tc_build_seq_q15 > 32767) tc_build_seq_q15 = 32767;
    } else if (tc_build_seq_q15 > 0) {
        /* 16 ms snap back to full bass on the Drop (~700 samples -> ~1500/block) */
        tc_build_seq_q15 -= 1500;
        if (tc_build_seq_q15 < 0) tc_build_seq_q15 = 0;
    }
    tc.build_q15 = (int16_t)(tc_build_seq_q15 > tc.build_cc_q15 ? tc_build_seq_q15 : tc.build_cc_q15);

    /* 96-PPQN Arp, Looper & Pocket Groove Companion */
    tc_arp_tick();
    tc_looper_tick();
    tc_groove_tick();
    tc_prog_bar_tick();

    /* Click-free ~6 ms stem-mute gain ramps (BASE, DUBS, DRUMS, ARP) */
    {
        uint32_t sk;
        for (sk = 0; sk < 4u; sk++) {
            int32_t tgt = (tc.stem_mute & (1u << sk)) ? 0 : 32767;
            if (tc_stem_g[sk] < tgt) {
                int32_t nv = (int32_t)tc_stem_g[sk] + 2048;
                tc_stem_g[sk] = (int16_t)(nv > 32767 ? 32767 : nv);
            } else if (tc_stem_g[sk] > tgt) {
                int32_t nv = (int32_t)tc_stem_g[sk] - 2048;
                tc_stem_g[sk] = (int16_t)(nv < 0 ? 0 : nv);
            }
        }
    }

    /* Smooth breathing DUST intensity (CC 34) */
    {
        int32_t dt = ((int32_t)tc.dust_tgt << 8) - (int32_t)tc.dust_q8;
        tc.dust_q8 = (uint16_t)((int32_t)tc.dust_q8 + (dt >> 4));
        tc.dust = (uint8_t)(tc.dust_q8 >> 8);
    }

    /* Smooth Q8 macro glides (~6 ms) to eliminate zipper noise on fast sweeps */
    tc_color_sm_q8 += (((int32_t)tc.color << 8) - tc_color_sm_q8) >> 3;
    tc_cloud_sm_q8 += (((int32_t)tc.cloud << 8) - tc_cloud_sm_q8) >> 3;
    uint8_t color_sm = (uint8_t)(tc_color_sm_q8 >> 8);
    uint8_t cloud_sm = (uint8_t)(tc_cloud_sm_q8 >> 8);
    if (tc.cloud == 0u && cloud_sm < 2u) cloud_sm = 0u;

    /* Core 1 snapshot */
    tc_c1_job.world       = tc.world;
    tc_c1_job.color       = color_sm;
    tc_c1_job.alive       = tc.alive;
    tc_c1_job.cloud       = cloud_sm;
    tc_c1_job.pump        = tc.pump;
    tc_c1_job.hall        = tc.hall;
    tc_c1_job.chorus      = TC_WORLDS[tc.world % TC_NWORLDS].chorus;
    tc_c1_job.freeze      = tc.freeze;
    tc_c1_job.reverse     = tc.reverse;
    tc_c1_job.shimmer     = tc.shimmer;
    tc_c1_job.tape_stop   = tc.tape_stop;
    tc_c1_job.subdiv_trig = tc_clk.subdiv_trig;
    tc_c1_job.ext_playing = tc_clk.playing;
    tc_c1_job.dust        = tc.dust;
    tc_c1_job.delay_mode  = tc.delay_mode;
    tc_c1_job.space_mode  = tc.space_mode;
    tc_c1_job.tape_rev    = tc.tape_rev;
    tc_c1_job.tape_speed  = tc.tape_speed;
    tc_c1_job.tape_cmd    = tc_tape_cmd_pend;
    tc_tape_cmd_pend      = 0;
    tc_c1_job.bar_start   = tc_clk.bar_start;
    tc_c1_job.groove_playing = tc.groove_playing;
    tc_c1_job.at_q15      = tc.at_q15 > tc_lp.loop_at_q15 ? tc.at_q15 : tc_lp.loop_at_q15;
    tc_c1_job.build_q15   = tc.build_q15;
    tc_c1_job.phase_q16   = tc_clk.phase_q16;
    tc_c1_job.beat_samples = tc_clk.beat_samples;

    int c1_posted = 0;
#if CR_CPU1 && !CR_SINGLE_CORE
    if (cr_c1_check())
        c1_posted = cr_c1_run(tc_cloud_job, 0);
#endif
    uint32_t _c0_t0 = fm1_ticks();
    tc_synth_render(tc_dry_cur[0], tc_dry_cur[1], tc_clk.phase_q16);
    tc_groove_render(tc_grv_buf[0], tc_grv_buf[1]);
    uint32_t _c0_us = (fm1_ticks() - _c0_t0) / FM1_TICKS_PER_US;
    if (_c0_us > tc_prof_c0_peak) tc_prof_c0_peak = _c0_us;
    if (c1_posted) (void)cr_c1_wait();
    else           tc_cloud_job(0);
    if (tc_c1_last_us > tc_prof_c1_peak) tc_prof_c1_peak = tc_c1_last_us;

    /* Master mix: CLOUD=0 & HALL=0 & DELAY=OFF -> bit-exact 100% dry! */
    int32_t wet_amt = (cloud_sm == 0u && tc.hall == 0u && tc.delay_mode == 0u && tc.build_q15 < 256 &&
                       !(tc.space_mode == 1u && tc_tape_vis.state >= 3u)) ? 0 : 32767;
    int32_t dry_amt = 32767 - ((int32_t)cloud_sm * 95);
    int32_t hp_k = 140 + ((tc.build_q15 * 7400) >> 15); /* ~30 Hz .. ~1.8 kHz */
    int32_t pump_g  = (int32_t)tc_pump_gain_q15;
    int32_t mst_g   = (int32_t)tc.master_q12;
    int32_t sf_g    = (int32_t)tc.save_fade_q15;

    for (i = 0; i < n; i++) {
        int32_t ml = ((int32_t)tc_dry_cur[0][i] * dry_amt + (int32_t)tc_wet_out[0][i] * wet_amt) >> 15;
        int32_t mr = ((int32_t)tc_dry_cur[1][i] * dry_amt + (int32_t)tc_wet_out[1][i] * wet_amt) >> 15;
        tc_dry_prev[0][i] = tc_dry_cur[0][i];
        tc_dry_prev[1][i] = tc_dry_cur[1][i];

        if (tc.build_q15 > 128) {
            tc_hpf_lp_l += ((ml - tc_hpf_lp_l) * hp_k) >> 15;
            tc_hpf_lp_r += ((mr - tc_hpf_lp_r) * hp_k) >> 15;
            ml -= tc_hpf_lp_l;
            mr -= tc_hpf_lp_r;
        } else {
            tc_hpf_lp_l -= tc_hpf_lp_l >> 6;
            tc_hpf_lp_r -= tc_hpf_lp_r >> 6;
        }

        ml = (ml * pump_g) >> 15;
        mr = (mr * pump_g) >> 15;

        /* Mix Pocket Groove Companion after PUMP so drums punch through! */
        ml += (int32_t)tc_grv_buf[0][i];
        mr += (int32_t)tc_grv_buf[1][i];
        tc_pm_l[i] = ml;
        tc_pm_r[i] = mr;
    }

    /* SP-404 Master Punch-In Performance FX (0 B .pool, smooth 6 ms crossfade) */
    tc_perf_process(tc_pm_l, tc_pm_r, n);

    for (i = 0; i < n; i++) {
        int32_t ml = tc_pm_l[i];
        int32_t mr = tc_pm_r[i];

        /* Transparent ~14 Hz Q8 master DC blocker (zero truncation stick, kills KS DC) */
        tc_dc_l += ((ml << 8) - tc_dc_l) >> 9;
        tc_dc_r += ((mr << 8) - tc_dc_r) >> 9;
        ml -= tc_dc_l >> 8;
        mr -= tc_dc_r >> 8;

        /* Master Warmth Tilt (~1.0 kHz 1-pole shelf: 0=WARM, 1=STUDIO, 2=AIR) */
        tc_tilt_l += ((ml - tc_tilt_l) * 4400) >> 15;
        tc_tilt_r += ((mr - tc_tilt_r) * 4400) >> 15;
        if (tc.master_tone == 0u) {
            ml += (tc_tilt_l - ml) >> 2;
            mr += (tc_tilt_r - mr) >> 2;
        } else if (tc.master_tone == 2u) {
            ml += (ml - tc_tilt_l) >> 3;
            mr += (mr - tc_tilt_r) >> 3;
        }

        /* Peak limiter (fast attack, smooth ~60 ms release) */
        int32_t al = ml < 0 ? -ml : ml;
        int32_t ar = mr < 0 ? -mr : mr;
        int32_t pk = al > ar ? al : ar;
        if (pk > 24576) {
            int32_t tgt = (24576 * 32767) / (pk + 1);
            if (tgt < tc_lim_gain_q15)
                tc_lim_gain_q15 += (tgt - tc_lim_gain_q15) >> 3;
        } else if (tc_lim_gain_q15 < 32767) {
            tc_lim_gain_q15 += (32767 - tc_lim_gain_q15) >> 10;
        }
        ml = tc_softclip((ml * tc_lim_gain_q15) >> 15);
        mr = tc_softclip((mr * tc_lim_gain_q15) >> 15);

        ml = (ml * sf_g) >> 15;
        mr = (mr * sf_g) >> 15;
        ml = tc_clamp16((ml * mst_g) >> 12);
        mr = tc_clamp16((mr * mst_g) >> 12);

        if (i & 1u) scope_buf[scope_w++ & (SCOPE_N - 1u)] = (int16_t)ml;
        {
            int32_t mag = pk > 32767 ? 32767 : pk;
            if (mag > tc_rms_env) tc_rms_env += (mag - tc_rms_env) >> 3;
            else tc_rms_env -= (tc_rms_env - mag) >> 6;
        }
        out[2u * i]      = ml << OUT_SHIFT;
        out[2u * i + 1u] = mr << OUT_SHIFT;
    }
    tc.audio_rms_q15 = (int16_t)(tc_rms_env > 32767 ? 32767 : tc_rms_env);
}

void fm1_alnk0_irq(void)
{
    uint8_t p;
    uint32_t t0;
    felucca_dbg.in_audio = 1;
    p = fm1_audio_pending();
    t0 = fm1_ticks();
    t5_nested_ticks = 0;
    fm1_audio_ack_aux(p);
    if (p & FM1_AUDIO_HALF) {
        uint32_t half, b, all, us;
        int32_t *o;
        fm1_audio_ack_half();
        half = fm1_audio_free_half();
        o = &abuf[half * HALF_WORDS];
        for (b = 0; b < TC_HALF_FRAMES; b += TC_CTL)
            tc_audio_block(o + 2u * b, TC_CTL);
        all = fm1_ticks() - t0;
        us = (all > t5_nested_ticks ? all - t5_nested_ticks : 0u) / FM1_TICKS_PER_US;
        if (fm1_audio_free_half() != half) felucca_dbg.late++;
        felucca_dbg.halves++;
        felucca_dbg.last_us = us;
        if (us > felucca_dbg.max_us) felucca_dbg.max_us = us;
        if (++tc_prof_halves >= 344u) { /* ~1.0 s rolling peak window */
            uint32_t p0 = (tc_prof_c0_peak * 400u) / 2902u; /* 4 blocks per half */
            uint32_t p1 = (tc_prof_c1_peak * 400u) / 2902u;
            tc.cpu0_pct = (uint8_t)(p0 > 100u ? 100u : p0);
            tc.cpu1_pct = (uint8_t)(p1 > 100u ? 100u : p1);
            tc.audio_drops = (uint8_t)(felucca_dbg.late > 255u ? 255u : felucca_dbg.late);
            tc_prof_c0_peak = 0;
            tc_prof_c1_peak = 0;
            tc_prof_halves = 0;
        }
    }
    felucca_dbg.in_audio = 0;
}
extern void isr_alnk0(void);

static void tc_audio_init(void)
{
    uint32_t i;
    for (i = 0; i < 2u * HALF_WORDS; i++) abuf[i] = 0;
    fm1_audio_init(abuf, HALF_WORDS, isr_alnk0, 3);
}

/* --------------------------------------------------- Flash, OTA, UI --- */
#define FL_UID 1
#include "fm1_flash.h"
#include "storage_hw.c"
#include "storage.c"
#include "ota.c"
#include "ota_hw.c"
#include "tinycloud/tc_song.c"
#include "tinycloud/tc_dx7.c"
#include "tinycloud/tc_ui.c"
#include "tinycloud/tc_studio.c"

/* ---------------------------------------------------------- TIMER5 ---- */
void fm1_timer5_irq(void)
{
    static uint32_t sub, owed;
    uint32_t t0 = fm1_ticks(), usb_due = (sub % 5u) == 0u;
    fm1_timer5_ack();
    felucca_dbg.timer_irqs++;
    fm1_input_tick();
    {
        static uint32_t last, acc;
        acc += t0 - last;
        last = t0;
        while (acc >= 1000u * FM1_TICKS_PER_US) {
            acc -= 1000u * FM1_TICKS_PER_US;
            fm1_ms++;
        }
    }
    if (usb_due) owed |= 1u;
    if ((sub % 5u) == 2u) owed |= 2u;
    if (++sub == 10u) sub = 0;

    if (felucca_dbg.in_audio) {
        felucca_dbg.nested++;
        if (owed & 2u) { uart_midi_poll(); owed &= ~2u; }
        t5_nested_ticks += fm1_ticks() - t0;
        return;
    }
    if (owed & 1u) usb_poll();
    if (owed & 2u) uart_midi_poll();
    owed = 0;
}
extern void isr_timer5(void);

static void timer5_start(void)
{
    fm1_an.probe = 1;
    fm1_an.drive = SN_DRIVE;
    fm1_an.con = FM1_ADC_CON_SCAN;
    fm1_timer5_start(isr_timer5, 4);
}

/* --------------------------------------------------- Resource verify --- */
extern const uint8_t _res_start[], _res_end[];
extern const uint8_t _res2_start[], _res2_end[];
static void cr_res_boot(void)
{
    const cr_res_hdr_t *h = (const cr_res_hdr_t *)fm1_xip_ptr(FL_RES_LO);
    uint32_t n = (uint32_t)(_res_end - _res_start);
    cr_res_ok = (uint8_t)((uint32_t)(uintptr_t)_res_start == FM1_XIP(FL_RES_DATA) && n <= FL_RES_HI - FL_RES_DATA &&
                          h->magic == CR_RES_MAGIC && h->format == CR_RES_FORMAT && h->hcrc == st_crc32(h, 60u) &&
                          h->len == n && fm1_xip_rd32(CR_RES_MARK_OFF) == CR_RES_MARK_MAGIC &&
                          h->body_crc == fm1_xip_rd32(CR_RES_MARK_OFF + 12u) && st_crc32(_res_start, n) == h->crc);
}
static void cr_res2_boot(void)
{
    const cr_res_hdr_t *h = (const cr_res_hdr_t *)fm1_xip_ptr(FL_RES2_LO);
    uint32_t n = (uint32_t)(_res2_end - _res2_start);
    cr_res2_ok = (uint8_t)((uint32_t)(uintptr_t)_res2_start == FM1_XIP(FL_RES2_DATA) && n <= FL_RES2_HI - FL_RES2_DATA &&
                           h->magic == CR_RES2_MAGIC && h->format == CR_RES_FORMAT && h->hcrc == st_crc32(h, 60u) &&
                           h->len == n && fm1_xip_rd32(CR_RES_MARK_OFF) == CR_RES_MARK_MAGIC &&
                           h->body_crc == fm1_xip_rd32(CR_RES_MARK_OFF + 12u) && st_crc32(_res2_start, n) == h->crc);
}

/* ----------------------------------------------------- MASTER pot ----- */
static int32_t master_knob = 512 * 16;
static inline uint32_t master_of_pot(uint32_t k10) { return (k10 * k10) >> 8; }
static void tc_master_boot(void)
{
    uint32_t i;
    (void)fm1_adc_read(FM1_ADC_MASTER);
    for (i = 0; i < 3u; i++) {
        int32_t a = fm1_adc_read(FM1_ADC_MASTER);
        if (a >= 0) {
            master_knob = a * 16;
            tc.master_q12 = master_of_pot((uint32_t)a);
            return;
        }
    }
    tc.master_q12 = 2048u;
}
static void tc_master_poll(void)
{
    int32_t a = fm1_an.con ? (fm1_an.mvalid ? (int32_t)fm1_an.master : -1) : fm1_adc_read(FM1_ADC_MASTER);
    if (a >= 0) {
        master_knob += (a * 16 - master_knob) / 8;
        tc.master_q12 = master_of_pot((uint32_t)(master_knob / 16));
    }
}

/* Safe 1 Hz battery poll in main loop (reuses fm1_an.batt from fm1_input_tick, 0 ISR cost!) */
static uint32_t tc_batt_ms;
static void tc_battery_poll(int force)
{
    if (!force && (fm1_ms - tc_batt_ms < 1000u))
        return;
    tc_batt_ms = fm1_ms;
    if (fm1_an.bvalid) {
        int32_t b = (int32_t)fm1_an.batt;
        if (b > 0)
            tc.batt_raw = tc.batt_raw ? (tc.batt_raw + (b - tc.batt_raw) / 8) : b;
    }
}

/* ----------------------------------------------------- Fault screen --- */
static void hexs(char *b, uint32_t v)
{
    uint32_t i;
    for (i = 0; i < 8u; i++) b[i] = "0123456789ABCDEF"[(v >> (28u - 4u * i)) & 15u];
    b[8] = 0;
}
static void fm1_fault(const fm1_crash_t *c)
{
    char b[12];
    uint32_t t0;
    fm1_audio_stop();
    lcd_fill(0, 0, 240, 240, UI_CRASH_BG);
    draw_text_line(0, 8, 240, CR_FONT_M, "TINYOS CRASH", UI_CRASH_INK, UI_CRASH_BG, 1);
    hexs(b, c->vec);  draw_text_line(10, 40, 220, CR_FONT_M, b, UI_CRASH_INK, UI_CRASH_BG, 0);
    hexs(b, c->pc);   draw_text_line(10, 60, 220, CR_FONT_M, b, UI_CRASH_INK, UI_CRASH_BG, 0);
    hexs(b, c->emu);  draw_text_line(10, 84, 220, CR_FONT_M, b, UI_CRASH_INK, UI_CRASH_BG, 0);
    hexs(b, c->dbg);  draw_text_line(10, 102, 220, CR_FONT_M, b, UI_CRASH_INK, UI_CRASH_BG, 0);
    hexs(b, c->rets); draw_text_line(10, 120, 220, CR_FONT_M, b, UI_CRASH_INK, UI_CRASH_BG, 0);
    t0 = fm1_ticks();
    while ((uint32_t)(fm1_ticks() - t0) < 4000u * 1000u * FM1_TICKS_PER_US) ;
    fm1_reboot();
}

/* ------------------------------------------------------ Boot splash --- */
static void tc_splash(void)
{
    const tc_pal_t *pal = tc.theme_dusk ? &TC_PAL_DUSK : &TC_PAL_DAY;
    ux.bg = pal->bg; ux.text = pal->ink; ux.theme = pal->k1; ux.gen++;
    lcd_fill(0, 0, 240, 240, pal->bg);
    /* Calm concentric ceramic sound ring */
    cv_begin(240, 64, pal->bg);
    tc_aura_ring(120, 46, 26, pal->k1, 2);
    tc_aura_ring(120, 46, 18, pal->bdr, 1);
    tc_aura_ring(120, 46, 8, pal->k2, 1);
    cv_blit(0, 32);
    cv_begin(240, 64, pal->bg);
    tc_aura_ring(120, -18, 26, pal->k1, 2);
    tc_aura_ring(120, -18, 18, pal->bdr, 1);
    cv_text_c(120, 24, &AF_L, "TINYOS", pal->ink, pal->bg);
    cv_blit(0, 96);
    cv_begin(240, 40, pal->bg);
    cv_text_c(120, 6, &AF_S, "6.5", pal->stone, pal->bg);
    if (cr_safe) cv_text_c(120, 22, &AF_S, "SAFE MODE", pal->verm, pal->bg);
    cv_blit(0, 160);
    lcd_sync();
}

/* ------------------------------------------------------ Main loop ----- */
static void fm1_main(void)
{
    uint32_t ms;
    static uint32_t uboot_t0;
    static uint8_t uboot_cnt;

#if CR_CPU1
    if (!cr_safe) (void)cr_rails_stock();
#endif
    CR_STAGE(BS_AUDIO);
    tc.save_fade_q15 = 32767;
    tc_audio_init();

    {
        uint32_t f = irq_save();
        CR_STAGE(BS_FLASH);
        flash_ok = FL_JEDEC_OK(FL_FAR(fl_jedec_ram)());
        irq_restore(f);
        if (flash_ok) {
            fl_plain_window_init();
            cr_res_boot();
            cr_res2_boot();
            CR_STAGE(BS_OTA_CLEANUP);
            ota_boot_cleanup();
        }
    }

    CR_STAGE(BS_LCD);
    lcd_init();
    palette_set(UI_MONO_INDEX);
    CR_STAGE(BS_SOUNDS);
    fm6_init();
    tc_dx7_init();
    tc_settings_load();
    tc_song_scan();
    tc_splash();

    CR_STAGE(BS_INPUT);
    fm1_input_init();
    fm1_adc_init();
    panel_init();

    tc_synth_init();
    tc_looper_init();
    tc_arp_init();
    tc_groove_init();
    tc_cloud_init();
    tc_perf_init();
    tc_clock_init();

#if CR_CPU1
    CR_STAGE(BS_CPU1);
    cr_c1_off = 0;
    if (!cr_safe) cr_c1_bar_boot(bootguard.cls);
    cr_c1_power_on(cr_safe, (int)bootguard.counted);
#endif

    tc_master_boot();
    CR_STAGE(BS_USB);
    usb_start();
    CR_STAGE(BS_UART);
    uart_midi_init();
    CR_STAGE(BS_IRQ);
    timer5_start();
    fm1_guard_lock_top();
    fm1_irq_enable_all();

    for (ms = 0; ms < (cr_safe ? 1800u : 600u); ms += 10u) {
        fm1_wdt_feed();
        fm1_delay_ms(10);
        tc_master_poll();
    }
    tc_battery_poll(1);
    lcd_fill(0, 0, 240, 240, (tc.theme_dusk ? &TC_PAL_DUSK : &TC_PAL_DAY)->bg);
    tc_ui.dirty = 1;

    for (;;) {
        uint32_t m = fm1_ms;
        fm1_wdt_feed();
        usb_retry(fm1_ms);
        if (fm1_ms > BG_SETTLE_MS && bootguard.pending)
            bootguard_settled(&bootguard);
        tc_master_poll();
        tc_battery_poll(0);

        {
            uint32_t both = (1u << panel.btn[B_OCTDN]) | (1u << panel.btn[B_OCTUP]);
            if ((fm1_in.buttons & both) != both) {
                uboot_t0 = fm1_ms;
                uboot_cnt = 0;
            } else if (fm1_ms - uboot_t0 > 2000u && fm1_ms - uboot_t0 <= 5000u) {
                uint32_t left = (5000u - (fm1_ms - uboot_t0) + 999u) / 1000u;
                if (left != uboot_cnt) {
                    char ub[20];
                    uboot_cnt = (uint8_t)left;
                    str_cpy(ub, "UBOOT IN ", sizeof ub);
                    { char nb[4]; fmt_int(nb, (int32_t)left); tc_cat_str(ub, sizeof ub, nb); }
                    tc_toast(ub);
                }
            } else if (fm1_ms - uboot_t0 > 5000u) {
                const tc_pal_t *pal = tc.theme_dusk ? &TC_PAL_DUSK : &TC_PAL_DAY;
                fm1_audio_stop();
                lcd_fill(0, 0, 240, 240, pal->bg);
                draw_text_line(0, 110, 240, CR_FONT_M, "UBOOT", pal->k1, pal->bg, 1);
                usb_detach();
                fm1_delay_ms(30);
                bootguard_intentional(&bootguard);
                fm1_enter_uboot();
            }
        }

        tc_studio_sysex_poll();
        ota_service();
        if (usb.ota_req) {
            usb.ota_req = 0;
            tc_ev_push(TC_EV_PANIC, 0, 0);
            if (flash_ok) ota_session();
            lcd_fill(0, 0, 240, 240, (tc.theme_dusk ? &TC_PAL_DUSK : &TC_PAL_DAY)->bg);
            tc_ui.dirty = 1;
        }
        if (usb.uboot_req) {
            const tc_pal_t *pal = tc.theme_dusk ? &TC_PAL_DUSK : &TC_PAL_DAY;
            fm1_audio_stop();
            lcd_fill(0, 0, 240, 240, pal->bg);
            draw_text_line(0, 110, 240, CR_FONT_M, "UBOOT (USB)", pal->k1, pal->bg, 1);
            fm1_delay_ms(20);
            usb_detach();
            fm1_delay_ms(30);
            bootguard_intentional(&bootguard);
            fm1_enter_uboot();
        }

        felucca_dbg.ui_frames++;
        felucca_dbg.stage = BS_LOOP_INPUT;
        tc_ui_input();
        felucca_dbg.stage = BS_LOOP_DRAW;
        tc_ui_leds();
        tc_ui_draw();
        felucca_dbg.stage = BS_LOOP_IDLE;
        while (fm1_ms - m < 16u)
            tc_ui_input();
    }
}

extern uint32_t _data_start[], _data_end[], _data_load[], _bss_start[], _bss_end[];
extern uint32_t _pool_start[], _pool_end[], _rt_start[], _rt_end[], _rt_load[];

void fm1_cstart(void)
{
    uint32_t *s, *d, p3, src, wdt, mode;
#if CR_CPU1 && defined(FM1_HAVE_CPU1)
    fm1_cpu1_halt();
#endif
    fm1_time_init();
    fm1_reset_reason();
    p3 = fm1_boot.p3_rst;
    src = fm1_boot.rst_src;
    wdt = fm1_boot.wdt_con;
    fm1_wdt_arm(0x0D);
    mode = bootguard_step(&bootguard, bootguard_reason(p3, src));
    if (mode == BOOT_UBOOT)
        fm1_enter_uboot();
    fm1_irq_init();
    for (d = _bss_start; d < _bss_end; d++) *d = 0;
    for (d = _pool_start; d < _pool_end; d++) *d = 0;
    for (s = _data_load, d = _data_start; d < _data_end; s++, d++) *d = *s;
    for (s = _rt_load, d = _rt_start; d < _rt_end; s++, d++) *d = *s;
    fm1_mailbox_clear();
    fm1_guard_enable(FM1_GUARD_STACK | FM1_GUARD_WRITE | FM1_GUARD_BUS | FM1_GUARD_PC);
    fm1_boot.p3_rst = (uint8_t)p3;
    fm1_boot.rst_src = src;
    fm1_boot.wdt_con = (uint8_t)wdt;
    cr_safe = (uint8_t)(mode == BOOT_SAFE);
    if (felucca_dbg.magic != DBG_MAGIC) {
        memset(&felucca_dbg, 0, sizeof felucca_dbg);
        felucca_dbg.magic = DBG_MAGIC;
    }
    felucca_dbg.boots++;
    felucca_dbg.max_us = 0;
    felucca_dbg.in_audio = 0;
    felucca_dbg.prev_stage = felucca_dbg.stage;
    felucca_dbg.prev_rst = p3;
    CR_STAGE(BS_GUARD);
    fm1_main();
    for (;;) ;
}
