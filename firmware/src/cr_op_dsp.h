/* SPDX-License-Identifier: GPL-3.0-only
 * Copyright (C) 2026 ChoralRoot FM-1 contributors (OP-1 Playground Studio DSP v5.0) */
/* Ultra-lean fixed-point OP-1 Master Tape, Lo-Fi & 8-Engine Stereo FX stage.
 * Runs in fx.c mix_block() right before out_master() (and its look-ahead safety limiter).
 * Bit-identical dry pass-through when idle (only captures live tape ring & VU peaks at <0.1% CPU).
 *
 * Features (zero divisions inside any per-sample loop, ~4.2 KB total .bss):
 *   0b. 8 Stereo OP-1 FX Engines: CWO (freq-shifter delay), NITRO (2x oversampled env dual-SVF),
 *       PHONE (handset/glitch), PUNCH (transient/sub/glue), SPRING (22kHz cross-coupled coil tank),
 *       PHASE (4-stage quadrature phaser), FORMNT (A-E-I-O-U talking filter), ENSEMB (3-BBD chorus)
 *   1. Continuous Stereo Tape Wow & Flutter (64-sample dual-rate LFO micro-delay when DIRT > 20%)
 *   2. Micro-Tape Beat-Repeat STUTTER (1/8..1/64) + MPC Sidechain PUMP + 1/16 CHOP
 *   3. Click-Free Dual-Head Tape Pitch/Reverse: HALF (-1 Oct), REV (Reverse), OCT+ (+1 Oct)
 *   4. Authentic Tape-Stop / Vinyl Motor BRAKE with exact inertia to 0%/100% + head darkening
 *   5. SP-1200 / OP-1 Sample-Rate Decimator + Bitcrusher + Analog Tape Saturation + M/S Widener
 *   6. Organic Vinyl Dust & Crackle + Real-Time Stereo VU Peak & FX Modulation Telemetry */

#define OP_TAPE_N 1024u
#define OP_TAPE_MASK (OP_TAPE_N - 1u)
#define OP_TAPE_Q12_MASK ((OP_TAPE_N << 12) - 1u)
#define OP_WOB_N 64u
#define OP_WOB_MASK (OP_WOB_N - 1u)

/* Stutter / Tape-Head Punch-In modes (0..11) */
enum {
    OP_ST_OFF, OP_ST_8, OP_ST_16, OP_ST_32, OP_ST_64,
    OP_ST_PUMP, OP_ST_CHOP, OP_ST_HALF, OP_ST_REV, OP_ST_OCT,
    OP_ST_PHONE, OP_ST_SWIRL, OP_ST_N
};

/* Dedicated OP-1 FX Engines (0..8): CWO, NITRO, PHONE, PUNCH, SPRING, PHASE, FORMNT, ENSEMB */
enum { OP_FX_OFF, OP_FX_CWO, OP_FX_NITRO, OP_FX_PHONE, OP_FX_PUNCH, OP_FX_SPRING, OP_FX_PHASE, OP_FX_FORMNT, OP_FX_ENSEMB, OP_FX_N };
#define OP_FX_NBUF 512u
#define OP_FX_MASK (OP_FX_NBUF - 1u)

/* Placed in .bss (RAM has spare room) so POOL keeps >8.8 KB headroom (build check requires >= 8192 B). */
static int16_t op_tape_buf[OP_TAPE_N];
static int16_t op_wob[2][OP_WOB_N];
static int16_t op_fx_buf[2][OP_FX_NBUF];

static struct {
    volatile uint8_t dirt;      /* 0..100: Sculpt DIRT macro (tape flutter + warm sat + lo-fi grit + vinyl dust) */
    volatile uint8_t space;     /* 0..100: Sculpt SPACE macro (dynamic Mid/Side stereo enhancer) */
    volatile uint8_t stutter;   /* OP_ST_* (0..11) */
    volatile uint8_t brake;     /* 0..100: Punch-In tape motor brake (100 = dead stop) */
    volatile uint8_t crush;     /* 0..100: Punch-In SP-1200/OP-1 bit & sample-rate crusher */
    volatile uint8_t bpm_hi;    /* tempo synced from UI/ISR (20..255 BPM) for PUMP/CHOP */
    volatile int8_t fx_k1_mod;  /* ISR Element LFO offset for FX K1 (DEST == 6) */
    volatile int8_t morph_mod;  /* UI live-mod offset for FX K1 (FM6 smooth MORPH mod) */
    volatile uint16_t beat_smp; /* samples per quarter-note beat from cr_mclk */
    volatile uint16_t phase96;  /* 0..95 beat phase from cr_mclk (96 PPQN) */
    volatile uint8_t fx_eng;    /* OP_FX_* (0..8) */
    volatile uint8_t fx_p[4];   /* 0..100 active FX Engine knobs */
    volatile uint8_t fx_meter;  /* read by UI: 0..255 live FX modulation/activity meter */
    volatile uint8_t tape_spd;  /* read by UI: 0..255 current tape motor speed for animations */
    volatile uint8_t pump_env;  /* read by UI: 0..255 current sidechain pump level for visuals */
    volatile uint8_t peak_l;    /* read by UI: 0..255 live stereo left VU peak */
    volatile uint8_t peak_r;    /* read by UI: 0..255 live stereo right VU peak */
    /* DSP internal state (audio ISR only) */
    uint32_t wpos;              /* micro-tape ring write index */
    uint32_t dec_cnt;           /* 3:1 capture counter */
    uint32_t rpos_q12;          /* fractional read cursor for tape brake (Q12) */
    uint32_t gr_q12;            /* dual-head grain delay phase for HALF/REV/OCT+ (Q12) */
    int32_t rate_q12;           /* current tape speed Q12 (4096 = 1x, 0 = stopped) */
    uint8_t was_stut;           /* previous stutter mode */
    uint8_t was_brk;            /* previous brake active */
    uint32_t stut_len;          /* beat-synced stereo stutter loop length (samples @ 22.05 kHz) */
    uint32_t stut_ph;           /* loop read cursor */
    uint16_t stut_cap, stut_clr;/* capture write cursor; incremental zero-clear countdown */
    uint8_t stut_own, stut_half;/* 1: stutter owns xd_buf; 2:1 half-rate toggle */
    int32_t stut_aa[2], stut_wet;/* capture 1-pole AA LPF; 0..4096 wet crossfade */
    uint32_t wob_w;             /* 64-sample tape flutter write cursor */
    uint32_t wob_ph1, wob_ph2;  /* dual-rate tape flutter LFO phases (Q16) */
    uint32_t sr_acc;            /* sample-rate decimator accumulator */
    int32_t hold_l, hold_r;     /* held samples */
    int32_t lp_l, lp_r;         /* one-pole tape-head darkener */
    int32_t hp_l;               /* one-pole TELEPHONE highpass */
    int32_t dust_env;           /* vinyl crackle pulse decay */
    uint32_t rng;               /* xorshift32 for vinyl dust */
    int32_t wet_q12;            /* smooth crossfade into tape buffer (0..4096) */
    /* OP-1 FX Engine internal state */
    uint32_t fx_w, fx_ph1;
    uint8_t fx_dec;             /* 2:1 clock divider for 22.05 kHz SPRING tank */
    uint8_t fx_cur;             /* currently active FX engine (click-free crossfade) */
    int32_t fx_xfade;           /* 0..4096 click-free FX switch/bypass crossfade */
    int32_t st_xfade;           /* 0..4096 click-free PUMP/CHOP/PHONE/SWIRL crossfade */
    int32_t sm_p[4];            /* Q8 smoothed fx_p[0..3] */
    int32_t sm_dirt;            /* Q8 smoothed dirt */
    int32_t aa_tape;            /* 1-pole anti-aliasing LPF for 3:1 tape capture */
    int32_t warm_lp[2];         /* gentle analog warmth tilt LPF for DIRT */
    int32_t sv_lp[2], sv_bp[2];
    int32_t env_fast, env_slow, sub_lp;
    int32_t ap[2][4];
} op_dsp;

static void op_dsp_fx_clear(void)
{
    uint32_t c, k;
    for (c = 0; c < 2u; c++) {
        for (k = 0; k < OP_FX_NBUF; k++)
            op_fx_buf[c][k] = 0;
        for (k = 0; k < 4u; k++)
            op_dsp.ap[c][k] = 0;
        op_dsp.sv_lp[c] = op_dsp.sv_bp[c] = 0;
    }
    op_dsp.fx_dec = 0;
    op_dsp.env_fast = op_dsp.env_slow = op_dsp.sub_lp = 0;
    op_dsp.fx_meter = 0;
}

static inline int16_t op_dsp_sat16(int32_t x)
{
    return x < -32767 ? -32767 : x > 32767 ? 32767 : (int16_t)x;
}

/* Linear-interpolated read from micro-tape ring (zero divisions) */
static inline int32_t op_tape_rd(uint32_t pos_q12)
{
    uint32_t i0 = (pos_q12 >> 12) & OP_TAPE_MASK;
    uint32_t i1 = (i0 + 1u) & OP_TAPE_MASK;
    int32_t fr = (int32_t)(pos_q12 & 4095u);
    int32_t y0 = op_tape_buf[i0], y1 = op_tape_buf[i1];
    return (y0 + (((y1 - y0) * fr) >> 12)) << 2;
}

/* Fast triangle LFO (-4096..+4096) from 16-bit phase (zero tables, zero divisions) */
static inline int32_t op_tri(uint32_t ph16)
{
    int32_t p = (int32_t)(ph16 & 65535u);
    int32_t t = p < 32768 ? p : 65535 - p;
    return (t >> 2) - 4096;
}

/* Warm analog tape soft-clipper (cubic knee, integer only, zero divisions) */
static CR_HOT_NOTE __attribute__((noinline)) int32_t op_tape_sat(int32_t x, uint32_t drv_q8)
{
    int32_t s = (x * (256 + (int32_t)drv_q8)) >> 8;
    int32_t n = s >> 3;
    if (n > 28000) n = 28000;
    if (n < -28000) n = -28000;
    {
        int32_t n2 = (n * n) >> 15;
        int32_t n3 = (n * n2) >> 15;
        return (n - ((n3 * 85) >> 8)) << 3;
    }
}

static inline int32_t op_clip24(int32_t x)
{
    return x < -180000 ? -180000 : x > 180000 ? 180000 : x;
}

static inline int32_t op_xf_step(int32_t cur, int32_t tgt, int32_t st)
{
    if (cur < tgt) { cur += st; if (cur > tgt) cur = tgt; }
    else if (cur > tgt) { cur -= st; if (cur < tgt) cur = tgt; }
    return cur;
}

/* 2x Oversampled Chamberlin SVF for smooth, rock-solid analog resonance (NITRO, PHONE, FORMNT) */
static CR_HOT_NOTE __attribute__((noinline)) int32_t op_svf_step(int32_t in, int32_t cut, int32_t q,
                                                                 int32_t *lp_p, int32_t *bp_p, uint32_t mode)
{
    int32_t c2 = cut >> 1, lp = *lp_p, bp = *bp_p, hp = 0;
    uint32_t st;
    for (st = 0; st < 2u; st++) {
        lp += (c2 * bp) >> 12;
        hp = in - lp - ((q * bp) >> 12);
        bp += (c2 * hp) >> 12;
        if (lp < -180000) lp = -180000; else if (lp > 180000) lp = 180000;
        if (bp < -180000) bp = -180000; else if (bp > 180000) bp = 180000;
    }
    *lp_p = lp;
    *bp_p = bp;
    return mode == 0u ? lp : mode == 1u ? bp : mode == 2u ? hp : (lp + hp);
}

static __attribute__((noinline)) uint32_t op_pct(uint32_t v, uint32_t scale)
{
    return (v * scale * 2621u + 131072u) >> 18;
}

/* Dedicated 8-Engine Stereo OP-1 FX Processor (pre-tape; zero divisions inside per-sample loop) */
static __attribute__((noinline)) void op_dsp_fx_run(int32_t *ml, int32_t *mr, uint32_t n)
{
    static const uint16_t F1[5] = {426, 309, 158, 333, 175};
    static const uint16_t F2[5] = {636, 1074, 1336, 490, 508};
    int32_t fp0_m = (op_dsp.sm_p[0] >> 8) + (int32_t)op_dsp.fx_k1_mod + (int32_t)op_dsp.morph_mod;
    uint32_t fxe = op_dsp.fx_cur, fp0 = (uint32_t)(fp0_m < 0 ? 0 : fp0_m > 100 ? 100 : fp0_m);
    uint32_t fp1 = (uint32_t)(op_dsp.sm_p[1] >> 8), fp2 = (uint32_t)(op_dsp.sm_p[2] >> 8), fp3 = (uint32_t)(op_dsp.sm_p[3] >> 8);
    uint32_t fx_mix = op_pct(fp3, 256u);
    int32_t fx_m = 0, xf_tgt = (op_dsp.fx_eng == fxe && fxe != 0u) ? 4096 : 0;
    uint32_t i, ch;

    /* Per-engine setup (only active engine computed — saves Core-0 cycles & XIP) */
    uint32_t fx_dly = 0, fx_fb = 0, fx_step = 0, cwo_amt = 0, svf_mode = 0, ph_sh = 0;
    uint32_t spr_t[4] = {0, 0, 0, 0};
    int32_t svf_cut = 0, svf_q = 0, env_amt = 0, fq = 0, vbase = 0, shft = 256, ens_dep = 0, ens_wide = 0;

    switch (fxe) {
    case OP_FX_CWO:
        fx_dly = 16u + op_pct(fp1, 460u);
        fx_fb = op_pct(fp2, 232u);
        fx_step = fp0 * 14u;
        cwo_amt = op_pct(fp0, 256u);
        break;
    case OP_FX_NITRO:
        svf_cut = (int32_t)(180u + fp0 * 23u);
        svf_q = (int32_t)(3800 - (int32_t)fp1 * 34);
        if (svf_q < 380) svf_q = 380;
        svf_mode = fp3 < 34u ? 0u : fp3 < 67u ? 1u : fp3 < 86u ? 2u : 3u;
        env_amt = (int32_t)fp2 - 50;
        break;
    case OP_FX_PHONE:
        svf_cut = (int32_t)(260u + fp0 * 14u);
        svf_q = 1100;
        ph_sh = fp2 > 40u ? (8u + ((fp2 - 40u) >> 4)) : 0u;
        break;
    case OP_FX_SPRING:
        fx_fb = op_pct(fp1, 228u);   /* K2 DCAY -> decay feedback */
        fx_step = 10u + fp2 * 2u;    /* K3 SHKE -> coil shake LFO */
        spr_t[0] = 47u + fp0;
        spr_t[1] = 127u + fp0;
        spr_t[2] = 241u + ((fp0 * 3u) >> 1);
        spr_t[3] = 367u + fp0;
        break;
    case OP_FX_PHASE:
        fx_fb = op_pct(fp2, 210u);
        fx_step = 1u + ((fp0 * fp0 * 410u) >> 16);
        break;
    case OP_FX_FORMNT:
        vbase = (int32_t)op_pct(fp0, 1020u); /* K1 VOWL */
        shft = 170 + (int32_t)fp1 * 2;       /* K2 SHFT (~0.66x..1.45x formant shift) */
        fq = 1600 - (int32_t)fp2 * 12;       /* K3 RESO */
        if (fq < 360) fq = 360;
        break;
    case OP_FX_ENSEMB:
        fx_step = 2u + ((fp0 * fp0 * 596u) >> 16);
        ens_dep = 12 + (int32_t)op_pct(fp1, 64u);
        ens_wide = 256 + (int32_t)op_pct(fp2, 160u);
        break;
    default:
        break;
    }

    for (i = 0; i < n; i++) {
        int32_t in_s[2] = {ml[i], mr[i]};
        int32_t wet_s[2] = {ml[i], mr[i]};

        if (fxe == OP_FX_CWO) {
            uint32_t w = op_dsp.fx_w & OP_FX_MASK;
            if (fp0 > 0u)
                op_dsp.fx_ph1 = (op_dsp.fx_ph1 + fx_step) & 65535u;
            for (ch = 0; ch < 2u; ch++) {
                int32_t d = (int32_t)op_fx_buf[ch][(w - fx_dly - (ch ? 13u : 0u)) & OP_FX_MASK] << 2;
                if (fp0 > 0u) {
                    int32_t m = (d * op_tri(op_dsp.fx_ph1 + (ch ? 16384u : 0u))) >> 12;
                    d += ((m - d) * (int32_t)cwo_amt) >> 8;
                }
                op_dsp.sv_lp[ch] += (d - op_dsp.sv_lp[ch]) >> 1;
                op_fx_buf[ch][w] = op_dsp_sat16(op_tape_sat(in_s[ch] + ((op_dsp.sv_lp[ch] * (int32_t)fx_fb) >> 8), 48u) >> 2);
                wet_s[ch] = d;
            }
            op_dsp.fx_w = (w + 1u) & OP_FX_MASK;
            fx_m = (wet_s[0] < 0 ? -wet_s[0] : wet_s[0]) >> 10;
        } else if (fxe == OP_FX_NITRO) {
            int32_t al = ((in_s[0] < 0 ? -in_s[0] : in_s[0]) + (in_s[1] < 0 ? -in_s[1] : in_s[1])) >> 1;
            int32_t cut;
            op_dsp.env_fast += (al - op_dsp.env_fast) >> (al > op_dsp.env_fast ? 4 : 9);
            cut = svf_cut + ((op_dsp.env_fast * env_amt) >> 10);
            if (cut < 120) cut = 120;
            if (cut > 2650) cut = 2650;
            for (ch = 0; ch < 2u; ch++) {
                int32_t s = in_s[ch];
                if (fp1 > 55u) s = op_tape_sat(s, (fp1 - 55u) * 3u);
                wet_s[ch] = op_svf_step(s, cut, svf_q, &op_dsp.sv_lp[ch], &op_dsp.sv_bp[ch], svf_mode);
            }
            fx_m = (cut * 255) >> 12;
        } else if (fxe == OP_FX_PHONE) {
            int32_t m = (in_s[0] + in_s[1]) >> 1, side = (in_s[0] - in_s[1]) >> 3;
            int32_t bp = op_svf_step(m, svf_cut, svf_q, &op_dsp.sv_lp[0], &op_dsp.sv_bp[0], 1u);
            m = op_tape_sat(bp, 60u + fp2 * 2u);
            if (ph_sh) m = (m >> ph_sh) << ph_sh;
            if (fp1 > 0u) {
                uint32_t rx = op_dsp.rng ^ (op_dsp.rng << 13);
                rx ^= rx >> 17; rx ^= rx << 5; op_dsp.rng = rx;
                op_dsp.fx_ph1 = (op_dsp.fx_ph1 + 1480u + fp0 * 8u) & 65535u;
                m += ((op_tri(op_dsp.fx_ph1) >> 2) * (int32_t)fp1) >> 5;
                if ((rx & 2047u) < fp1 * 4u)
                    op_dsp.env_slow = (int32_t)(16u + (rx & 31u));
                if (op_dsp.env_slow > 0) {
                    m >>= 2;
                    op_dsp.env_slow--;
                }
            }
            wet_s[0] = m + side;
            wet_s[1] = m - side;
            fx_m = ((m < 0 ? -m : m) >> 10) + (op_dsp.env_slow ? 64 : 0);
        } else if (fxe == OP_FX_PUNCH) {
            int32_t al = ((in_s[0] < 0 ? -in_s[0] : in_s[0]) + (in_s[1] < 0 ? -in_s[1] : in_s[1])) >> 1;
            int32_t tr, gain = 256, sub;
            op_dsp.env_fast += (al - op_dsp.env_fast) >> (al > op_dsp.env_fast ? 3 : 8);
            op_dsp.env_slow += (al - op_dsp.env_slow) >> 10;
            tr = op_dsp.env_fast - op_dsp.env_slow;
            if (tr > 0) gain += (tr * (int32_t)fp0) >> 11;
            if (gain > 640) gain = 640;
            if (fp2 > 0u && op_dsp.env_slow > 6000) {
                int32_t red = ((op_dsp.env_slow - 6000) * (int32_t)fp2) >> 15;
                if (red > 140) red = 140;
                gain -= red;
            }
            if (fp1 > 0u) {
                op_dsp.sub_lp += (((in_s[0] + in_s[1]) >> 1) - op_dsp.sub_lp) >> 5;
                sub = (op_tape_sat(op_dsp.sub_lp, 140u) * (int32_t)fp1) >> 7;
            } else {
                sub = 0;
            }
            for (ch = 0; ch < 2u; ch++) {
                int32_t s = ((in_s[ch] * gain) >> 8) + sub;
                if (fp2 > 10u || gain > 320)
                    s = op_tape_sat(s, fp2 > 10u ? fp2 * 2u : 48u);
                wet_s[ch] = s;
            }
            fx_m = (tr >> 9) + (int32_t)(fp2 >> 1);
        } else if (fxe == OP_FX_SPRING) {
            if ((op_dsp.fx_dec ^= 1u) != 0u) {
                uint32_t w = op_dsp.fx_w & OP_FX_MASK;
                int32_t shk = 0;
                if (fp2 > 0u) {
                    op_dsp.fx_ph1 = (op_dsp.fx_ph1 + fx_step) & 65535u;
                    shk = (op_tri(op_dsp.fx_ph1) * (int32_t)fp2) >> 14;
                }
                for (ch = 0; ch < 2u; ch++) {
                    int32_t cs = ch ? shk : -shk;
                    int32_t t = (int32_t)op_fx_buf[ch][(w - spr_t[0] - (ch ? 7u : 0u)) & OP_FX_MASK] -
                                (int32_t)op_fx_buf[ch][(w - spr_t[1] + cs) & OP_FX_MASK] +
                                (int32_t)op_fx_buf[ch][(w - spr_t[2] - cs) & OP_FX_MASK] -
                                (int32_t)op_fx_buf[ch][(w - spr_t[3] - (ch ? 11u : 0u)) & OP_FX_MASK];
                    op_dsp.sv_lp[ch] += (t - op_dsp.sv_lp[ch]) >> 1;
                    wet_s[ch] = (t * 3) >> 1;
                }
                for (ch = 0; ch < 2u; ch++)
                    op_fx_buf[ch][w] = op_dsp_sat16(op_tape_sat(in_s[ch] + ((op_dsp.sv_lp[ch ^ 1u] * (int32_t)fx_fb) >> 9), 56u) >> 2);
                op_dsp.fx_w = (w + 1u) & OP_FX_MASK;
            } else {
                wet_s[0] = (op_dsp.sv_lp[0] * 3) >> 1;
                wet_s[1] = (op_dsp.sv_lp[1] * 3) >> 1;
            }
            fx_m = (wet_s[0] < 0 ? -wet_s[0] : wet_s[0]) >> 9;
        } else if (fxe == OP_FX_PHASE) {
            op_dsp.fx_ph1 = (op_dsp.fx_ph1 + fx_step) & 65535u;
            for (ch = 0; ch < 2u; ch++) {
                int32_t ac = 1800 + ((op_tri(op_dsp.fx_ph1 + (ch ? 16384u : 0u)) * (int32_t)fp1) >> 8);
                int32_t x = in_s[ch] + ((op_dsp.sv_lp[ch] * (int32_t)fx_fb) >> 8);
                uint32_t k;
                if (ac < 200) ac = 200;
                if (ac > 3750) ac = 3750;
                for (k = 0; k < 4u; k++) {
                    int32_t v = x - ((ac * op_dsp.ap[ch][k]) >> 12);
                    x = op_dsp.ap[ch][k] + ((ac * v) >> 12);
                    op_dsp.ap[ch][k] = op_clip24(v);
                }
                op_dsp.sv_lp[ch] = op_clip24(x);
                wet_s[ch] = (in_s[ch] + x) >> 1;
            }
            fx_m = 128 + (op_tri(op_dsp.fx_ph1) >> 5);
        } else if (fxe == OP_FX_FORMNT) {
            /* 7: OP-1 Talking Vowel Formant Filter (A -> E -> I -> O -> U) */
            int32_t al = ((in_s[0] < 0 ? -in_s[0] : in_s[0]) + (in_s[1] < 0 ? -in_s[1] : in_s[1])) >> 1;
            int32_t m = (in_s[0] + in_s[1]) >> 1, side = (in_s[0] - in_s[1]) >> 2;
            int32_t vp, fr, c1, c2, b1, b2, v;
            uint32_t seg;
            op_dsp.env_fast += (al - op_dsp.env_fast) >> (al > op_dsp.env_fast ? 4 : 8);
            vp = vbase + (op_dsp.env_fast >> 7);
            if (vp < 0) vp = 0;
            if (vp > 1020) vp = 1020;
            seg = (uint32_t)vp >> 8;
            if (seg > 3u) seg = 3u;
            fr = vp & 255;
            c1 = ((int32_t)F1[seg] + (((int32_t)F1[seg + 1u] - (int32_t)F1[seg]) * fr >> 8));
            c2 = ((int32_t)F2[seg] + (((int32_t)F2[seg + 1u] - (int32_t)F2[seg]) * fr >> 8));
            c1 = (c1 * shft) >> 8;
            c2 = (c2 * shft) >> 8;
            if (c1 < 100) c1 = 100; else if (c1 > 2600) c1 = 2600;
            if (c2 < 100) c2 = 100; else if (c2 > 2600) c2 = 2600;
            b1 = op_svf_step(m, c1, fq, &op_dsp.sv_lp[0], &op_dsp.sv_bp[0], 1u);
            b2 = op_svf_step(m, c2, fq, &op_dsp.sv_lp[1], &op_dsp.sv_bp[1], 1u);
            v = op_tape_sat((b1 * 3 + b2 * 2) >> 1, 48u);
            wet_s[0] = v + side;
            wet_s[1] = v - side;
            fx_m = vp >> 2;
        } else {
            /* 8: OP_FX_ENSEMB — Triple-BBD Juno Stereo Chorus + M/S Spatial Ensemble */
            uint32_t w = op_dsp.fx_w & OP_FX_MASK;
            int32_t mid, side;
            op_dsp.fx_ph1 = (op_dsp.fx_ph1 + fx_step) & 65535u;
            for (ch = 0; ch < 2u; ch++) {
                int32_t acc = 0;
                uint32_t k;
                op_fx_buf[ch][w] = op_dsp_sat16(in_s[ch] >> 2);
                for (k = 0; k < 3u; k++) {
                    uint32_t ph = (op_dsp.fx_ph1 + k * 21845u + (ch ? 10922u : 0u)) & 65535u;
                    int32_t d_q8 = ((110 + (int32_t)k * 70) << 8) + ((op_tri(ph) * ens_dep) >> 4);
                    uint32_t di = (uint32_t)(d_q8 >> 8), df = (uint32_t)(d_q8 & 255);
                    uint32_t i0 = (w - di) & OP_FX_MASK, i1 = (i0 - 1u) & OP_FX_MASK;
                    acc += ((int32_t)op_fx_buf[ch][i0] * (256 - (int32_t)df) + (int32_t)op_fx_buf[ch][i1] * (int32_t)df) >> 6;
                }
                wet_s[ch] = (acc * 5) >> 4;
            }
            op_dsp.fx_w = (w + 1u) & OP_FX_MASK;
            mid = (wet_s[0] + wet_s[1]) >> 1;
            side = (((wet_s[0] - wet_s[1]) >> 1) * ens_wide) >> 8;
            wet_s[0] = mid + side;
            wet_s[1] = mid - side;
            fx_m = 128 + (op_tri(op_dsp.fx_ph1) >> 5);
        }

        if (fxe != OP_FX_NITRO) {
            int32_t dry = 256 - (int32_t)fx_mix, wet = (int32_t)fx_mix;
            wet_s[0] = (in_s[0] * dry + wet_s[0] * wet) >> 8;
            wet_s[1] = (in_s[1] * dry + wet_s[1] * wet) >> 8;
        }
        /* Click-free FX engine switch/bypass crossfade (64/sample ~= 1.5 ms) */
        if (op_dsp.fx_xfade == 4096 && xf_tgt == 4096) {
            ml[i] = wet_s[0];
            mr[i] = wet_s[1];
        } else {
            op_dsp.fx_xfade = op_xf_step(op_dsp.fx_xfade, xf_tgt, 64);
            {
                int32_t w = op_dsp.fx_xfade, dw = 4096 - w;
                ml[i] = (in_s[0] * dw + wet_s[0] * w) >> 12;
                mr[i] = (in_s[1] * dw + wet_s[1] * w) >> 12;
            }
        }
    }
    op_dsp.fx_meter = (uint8_t)(fx_m < 0 ? 0 : fx_m > 255 ? 255 : fx_m);
}

/* RAMTEXT hot fast-path for steady-state playing (no tape brake/grain, stutter, punch-in gate, or crush).
 * cfg: [0]=wob_depth, [1]=sat_drv, [2]=warm_wt, [3]=wide_boost, [4]=dust_prob, [5]=feed_wob */
static CR_HOT_NOTE __attribute__((noinline)) void op_dsp_warm_block(int32_t *ml, int32_t *mr, uint32_t n,
                                                                     const uint32_t *cfg)
{
    uint32_t wob_depth = cfg[0], sat_drv = cfg[1], dust_prob = cfg[4], i;
    int32_t warm_wt = (int32_t)cfg[2], wide_boost = (int32_t)cfg[3], feed_wob = (int32_t)cfg[5];
    int32_t pkl = 0, pkr = 0;

    for (i = 0; i < n; i++) {
        int32_t l = ml[i], r = mr[i];

        if (feed_wob) {
            uint32_t ww = op_dsp.wob_w & OP_WOB_MASK;
            op_wob[0][ww] = op_dsp_sat16(l >> 2);
            op_wob[1][ww] = op_dsp_sat16(r >> 2);
            if (wob_depth > 0u) {
                int32_t mod, s[2] = {l, r};
                uint32_t ch;
                op_dsp.wob_ph1 = (op_dsp.wob_ph1 + 2u) & 65535u;
                op_dsp.wob_ph2 = (op_dsp.wob_ph2 + 11u) & 65535u;
                mod = (op_tri(op_dsp.wob_ph1) * 3 + op_tri(op_dsp.wob_ph2)) >> 2;
                for (ch = 0; ch < 2u; ch++) {
                    int32_t d_q8 = (30 << 8) + (ch ? (((mod * 7) * (int32_t)wob_depth) >> 7)
                                                   : ((mod * (int32_t)wob_depth) >> 4));
                    uint32_t di = (uint32_t)(d_q8 >> 8), df = (uint32_t)(d_q8 & 255);
                    uint32_t i0 = (ww - di) & OP_WOB_MASK, i1 = (i0 - 1u) & OP_WOB_MASK;
                    s[ch] = ((int32_t)op_wob[ch][i0] * (256 - (int32_t)df) + (int32_t)op_wob[ch][i1] * (int32_t)df) >> 6;
                }
                l = s[0];
                r = s[1];
            }
            op_dsp.wob_w = (ww + 1u) & OP_WOB_MASK;
        }

        op_dsp.aa_tape += (((l + r) >> 3) - op_dsp.aa_tape) >> 1;
        if (++op_dsp.dec_cnt >= 3u) {
            op_dsp.dec_cnt = 0;
            op_tape_buf[op_dsp.wpos & OP_TAPE_MASK] = op_dsp_sat16(op_dsp.aa_tape);
            op_dsp.wpos = (op_dsp.wpos + 1u) & OP_TAPE_MASK;
        }

        if (sat_drv > 0u) {
            l = op_tape_sat(l, sat_drv);
            r = op_tape_sat(r, sat_drv);
            if (warm_wt > 0) {
                op_dsp.warm_lp[0] += (l - op_dsp.warm_lp[0]) >> 1;
                op_dsp.warm_lp[1] += (r - op_dsp.warm_lp[1]) >> 1;
                l = (l * (256 - warm_wt) + op_dsp.warm_lp[0] * warm_wt) >> 8;
                r = (r * (256 - warm_wt) + op_dsp.warm_lp[1] * warm_wt) >> 8;
            }
        }
        if (wide_boost > 0) {
            int32_t mid = (l + r) >> 1, side = (((l - r) >> 1) * wide_boost) >> 8;
            l = mid + side;
            r = mid - side;
        }
        if (dust_prob > 0u) {
            uint32_t x = op_dsp.rng;
            x ^= x << 13; x ^= x >> 17; x ^= x << 5;
            op_dsp.rng = x;
            if ((x & 0xFFFFu) < (dust_prob >> 1)) {
                int32_t pop = (int32_t)((x >> 16) & 4095u) - 2048;
                op_dsp.dust_env = (pop * (int32_t)dust_prob) >> 5;
            }
            if (op_dsp.dust_env) {
                l += op_dsp.dust_env;
                r += (op_dsp.dust_env * 3) >> 2;
                op_dsp.dust_env = (op_dsp.dust_env * 13) >> 4;
            }
        }

        ml[i] = l;
        mr[i] = r;
        {
            int32_t al = l < 0 ? -l : l, ar = r < 0 ? -r : r;
            if (al > pkl) pkl = al;
            if (ar > pkr) pkr = ar;
        }
    }
    op_dsp.tape_spd = 255u;
    op_dsp.pump_env = 255u;
    pkl >>= 10; pkr >>= 10;
    op_dsp.peak_l = (uint8_t)(pkl > 255 ? 255 : pkl);
    op_dsp.peak_r = (uint8_t)(pkr > 255 ? 255 : pkr);
}

static __attribute__((noinline)) void op_dsp_block(int32_t *ml, int32_t *mr, uint32_t n)
{
    uint32_t dirt = op_dsp.dirt, space = op_dsp.space, stut = op_dsp.stutter, brk = op_dsp.brake, crsh = op_dsp.crush;
    uint32_t fxe = op_dsp.fx_eng, bpm = op_dsp.bpm_hi ? op_dsp.bpm_hi : 120u, i, k;
    int32_t pkl = 0, pkr = 0;

    if (!op_dsp.rng)
        op_dsp.rng = 0x13579BDFu;
    if (op_dsp.rate_q12 <= 0 && !brk)
        op_dsp.rate_q12 = 4096;

    /* Per-block Q8 parameter smoothing (zero zipper noise on CC / encoder sweeps) */
    {
        int32_t td = (int32_t)dirt << 8, dd = td - op_dsp.sm_dirt;
        op_dsp.sm_dirt += (dd > -4 && dd < 4) ? dd : (dd >> 2);
        for (k = 0; k < 4u; k++) {
            int32_t tp = (int32_t)op_dsp.fx_p[k] << 8, dp = tp - op_dsp.sm_p[k];
            op_dsp.sm_p[k] += (dp > -4 && dp < 4) ? dp : (dp >> 2);
        }
    }
    dirt = (uint32_t)(op_dsp.sm_dirt >> 8);

    /* Incremental zero-spike release clear of shared xd_buf (512 stereo samples/block ~= 23 ms) */
    if (op_dsp.stut_clr > 0u) {
        uint32_t end = op_dsp.stut_clr, beg = end > 512u ? end - 512u : 0u;
        for (k = beg; k < end; k++)
            xd_buf[0][k] = xd_buf[1][k] = 0;
        op_dsp.stut_clr = (uint16_t)beg;
        op_stut_busy = (uint8_t)(op_dsp.stut_own || beg != 0u);
    }

    /* Fast dry pass-through when idle: audio is 100% untouched (bit-identical ChoralRoot),
     * while keeping AA-filtered micro-tape ring warm at FS/3 and measuring live stereo VU peaks! */
    if (dirt <= 10u && op_dsp.dirt <= 10u && space <= 30u && !stut && !brk && !crsh &&
        !fxe && !op_dsp.fx_cur && op_dsp.fx_xfade <= 0 && op_dsp.st_xfade <= 0 &&
        !op_dsp.stut_own && !op_dsp.stut_clr && op_dsp.stut_wet <= 0 &&
        op_dsp.wet_q12 <= 0 && op_dsp.rate_q12 >= 4092) {
        for (i = 0; i < n; i++) {
            op_dsp.aa_tape += (((ml[i] + mr[i]) >> 3) - op_dsp.aa_tape) >> 1;
            if (++op_dsp.dec_cnt >= 3u) {
                int32_t al = ml[i] < 0 ? -ml[i] : ml[i];
                int32_t ar = mr[i] < 0 ? -mr[i] : mr[i];
                op_dsp.dec_cnt = 0;
                op_tape_buf[op_dsp.wpos & OP_TAPE_MASK] = op_dsp_sat16(op_dsp.aa_tape);
                op_dsp.wpos = (op_dsp.wpos + 1u) & OP_TAPE_MASK;
                if (al > pkl) pkl = al;
                if (ar > pkr) pkr = ar;
            }
        }
        op_dsp.tape_spd = 255u;
        op_dsp.pump_env = 255u;
        op_dsp.fx_meter = 0u;
        op_dsp.was_stut = 0;
        op_dsp.was_brk = 0;
        pkl >>= 10; pkr >>= 10;
        op_dsp.peak_l = (uint8_t)(pkl > 255 ? 255 : pkl);
        op_dsp.peak_r = (uint8_t)(pkr > 255 ? 255 : pkr);
        return;
    }

    /* Click-free FX engine switch/bypass: fade out old engine, clear at 0, fade in new */
    if (op_dsp.fx_cur != (uint8_t)fxe && op_dsp.fx_xfade <= 0) {
        op_dsp_fx_clear();
        op_dsp.fx_cur = (uint8_t)fxe;
        for (k = 0; k < 4u; k++)
            op_dsp.sm_p[k] = (int32_t)op_dsp.fx_p[k] << 8;
    }
    if (op_dsp.fx_cur)
        op_dsp_fx_run(ml, mr, n);
    else
        op_dsp.fx_meter = 0u;

    {
        int32_t is_repeat = (stut >= OP_ST_8 && stut <= OP_ST_64);
        int32_t is_grain = (stut >= OP_ST_HALF && stut <= OP_ST_OCT);
        int32_t brk_active = (brk != 0u) || (op_dsp.rate_q12 < 4060);
        int32_t tgt_rate = brk ? (brk >= 95u ? 0 : (int32_t)(100u - brk) * 41) : 4096;
        int32_t want_tape = (is_grain || brk_active) ? 4096 : 0;
        uint32_t eff_crush = crsh;
        uint32_t sr_div, qshift, dust_prob, wob_depth, sat_drv;
        int32_t warm_wt, wide_boost, feed_wob, st_on, do_st, do_tape, do_crsh;
        (void)bpm;

        if (dirt > 55u) {
            uint32_t d_cr = ((dirt - 55u) * 48u) / 45u;
            if (d_cr > eff_crush)
                eff_crush = d_cr;
        }
        sr_div = 1u + (eff_crush * 11u) / 100u;
        qshift = eff_crush > 18u ? (eff_crush * 6u) / 100u : 0u;
        dust_prob = (dirt > 35u ? (dirt - 35u) : 0u) + (crsh >> 1);
        wob_depth = dirt > 20u ? ((dirt - 20u) * 26u) / 80u : 0u; /* 0..26 samples of stereo flutter */
        sat_drv = dirt > 10u ? (((dirt - 10u) * 180u) >> 7) : 0u;
        warm_wt = dirt > 15u ? ((int32_t)(dirt - 15u) > 90 ? 90 : (int32_t)(dirt - 15u)) : 0;
        wide_boost = space > 30u ? (256 + (int32_t)(((space - 30u) * 140u) >> 7)) : 0;
        feed_wob = (dirt > 18u || op_dsp.dirt > 18u);
        st_on = (stut == OP_ST_PUMP || stut == OP_ST_CHOP || stut == OP_ST_PHONE || stut == OP_ST_SWIRL);
        do_st = st_on || (op_dsp.st_xfade > 0);
        do_tape = want_tape || (op_dsp.wet_q12 > 0) || (tgt_rate != op_dsp.rate_q12);
        do_crsh = (sr_div > 1u || qshift > 0u);

        /* Zero-RAM beat-synced Stereo Capture-on-Press stutter via shared xd_buf[2][XD_N] @ 22.05 kHz */
        if (is_repeat) {
            uint32_t bsm = op_dsp.beat_smp ? op_dsp.beat_smp : 22050u;
            uint32_t nl = bsm >> (stut + 1u);
            if (nl < 256u) nl = 256u;
            if (nl > XD_N - 64u) nl = XD_N - 64u;
            if (!op_dsp.stut_own) {
                op_dsp.stut_own = 1u;
                op_dsp.stut_clr = 0u;
                op_stut_busy = 1u;
                op_dsp.stut_cap = 0u;
                op_dsp.stut_len = nl;
                op_dsp.stut_ph = 0u;
                op_dsp.stut_half = 0u;
                op_dsp.stut_wet = 0;
                op_dsp.stut_aa[0] = op_dsp.stut_aa[1] = 0;
            } else if (op_dsp.was_stut != (uint8_t)stut) {
                op_dsp.stut_len = nl;
                if (op_dsp.stut_ph >= nl) op_dsp.stut_ph = 0u;
            }
        }
        op_dsp.was_stut = (uint8_t)stut;

        /* Latch tape-brake cursor on start */
        if (brk && !op_dsp.was_brk)
            op_dsp.rpos_q12 = ((op_dsp.wpos - 4u) & OP_TAPE_MASK) << 12;
        op_dsp.was_brk = (uint8_t)(brk != 0u);

        /* Fast RAMTEXT path for steady-state playing (all 20 presets outside Punch-In/Crush) */
        if (!do_tape && !op_dsp.stut_own && !do_st && !do_crsh) {
            uint32_t cfg[6] = {wob_depth, sat_drv, (uint32_t)warm_wt, (uint32_t)wide_boost, dust_prob, (uint32_t)feed_wob};
            op_dsp_warm_block(ml, mr, n, cfg);
            return;
        }

        if (!do_st)
            op_dsp.pump_env = 255u;

        for (i = 0; i < n; i++) {
            int32_t l = ml[i], r = mr[i];

            /* 0. Continuous organic stereo tape wow/flutter (buffer fed across 20->21% threshold -> zero click!) */
            if (feed_wob) {
                uint32_t ww = op_dsp.wob_w & OP_WOB_MASK, ch;
                int32_t s[2] = {l, r}, mod;
                op_wob[0][ww] = op_dsp_sat16(s[0] >> 2);
                op_wob[1][ww] = op_dsp_sat16(s[1] >> 2);
                if (wob_depth > 0u) {
                    op_dsp.wob_ph1 = (op_dsp.wob_ph1 + 2u) & 65535u;  /* ~1.3 Hz organic wow */
                    op_dsp.wob_ph2 = (op_dsp.wob_ph2 + 11u) & 65535u; /* ~7.4 Hz prime-ratio flutter */
                    mod = (op_tri(op_dsp.wob_ph1) * 3 + op_tri(op_dsp.wob_ph2)) >> 2;
                    for (ch = 0; ch < 2u; ch++) {
                        int32_t d_q8 = (30 << 8) + (ch ? (((mod * 7) * (int32_t)wob_depth) >> 7)
                                                       : ((mod * (int32_t)wob_depth) >> 4));
                        uint32_t di = (uint32_t)(d_q8 >> 8), df = (uint32_t)(d_q8 & 255);
                        uint32_t i0 = (ww - di) & OP_WOB_MASK, i1 = (i0 - 1u) & OP_WOB_MASK;
                        s[ch] = ((int32_t)op_wob[ch][i0] * (256 - (int32_t)df) + (int32_t)op_wob[ch][i1] * (int32_t)df) >> 6;
                    }
                    l = s[0];
                    r = s[1];
                }
                op_dsp.wob_w = (ww + 1u) & OP_WOB_MASK;
            }

            /* 1. Feed AA-filtered micro-tape ring at FS/3 while not frozen in stutter/brake */
            op_dsp.aa_tape += (((l + r) >> 3) - op_dsp.aa_tape) >> 1;
            if (++op_dsp.dec_cnt >= 3u) {
                op_dsp.dec_cnt = 0;
                if (!is_repeat && !brk_active) {
                    op_tape_buf[op_dsp.wpos & OP_TAPE_MASK] = op_dsp_sat16(op_dsp.aa_tape);
                    op_dsp.wpos = (op_dsp.wpos + 1u) & OP_TAPE_MASK;
                }
            }

            /* 2. Exact-settling tape motor inertia + dry/wet crossfade (skipped when settled) */
            if (do_tape) {
                int32_t dr = tgt_rate - op_dsp.rate_q12;
                int32_t dw = want_tape - op_dsp.wet_q12;
                if (dr > 0) op_dsp.rate_q12 += (dr + 1023) >> 10;
                else if (dr < 0) op_dsp.rate_q12 += (dr - 1023) >> 10;
                if (brk >= 95u && op_dsp.rate_q12 < 12)
                    op_dsp.rate_q12 = 0;
                if (dw > 0) op_dsp.wet_q12 += (dw + 63) >> 6;
                else if (dw < 0) op_dsp.wet_q12 += (dw - 63) >> 6;
            }

            /* 3. Tape-Head FX: Dual-Head HALF / REV / OCT+, or Vinyl Motor Brake (incl. spin-up!) */
            if (op_dsp.wet_q12 > 8) {
                int32_t tl = l, tr = r;
                if (brk_active) {
                    uint32_t step = (uint32_t)((op_dsp.rate_q12 * 1365) >> 12);
                    int32_t s = op_tape_rd(op_dsp.rpos_q12);
                    if (op_dsp.rate_q12 < 512)
                        s = (s * op_dsp.rate_q12) >> 9;
                    op_dsp.lp_l += (s - op_dsp.lp_l) >> (op_dsp.rate_q12 < 1600 ? 2 : 1);
                    tl = tr = op_dsp.lp_l;
                    op_dsp.rpos_q12 = (op_dsp.rpos_q12 + step) & OP_TAPE_Q12_MASK;
                } else if (is_grain) {
                    /* Click-Free Dual-Head Triangle-Windowed Tape Pitch/Reverse (HALF -1 Oct, REV, OCT+ +1 Oct) */
                    uint32_t w_q12 = ((op_dsp.wpos << 12) + op_dsp.dec_cnt * 1365u) & OP_TAPE_Q12_MASK;
                    uint32_t dA, pA, pB;
                    int32_t wA, wB, sa, sb, mid, diff;
                    if (stut == OP_ST_HALF)
                        op_dsp.gr_q12 = (op_dsp.gr_q12 + 683u) & OP_TAPE_Q12_MASK;   /* +0.5x (-1 Oct) */
                    else if (stut == OP_ST_REV)
                        op_dsp.gr_q12 = (op_dsp.gr_q12 + 2731u) & OP_TAPE_Q12_MASK;  /* -1.0x (Reverse) */
                    else
                        op_dsp.gr_q12 = (op_dsp.gr_q12 - 1365u) & OP_TAPE_Q12_MASK;  /* +2.0x (+1 Oct) */
                    dA = (op_dsp.gr_q12 >> 12) & OP_TAPE_MASK;
                    pA = (w_q12 - op_dsp.gr_q12 - 4096u) & OP_TAPE_Q12_MASK;
                    pB = (pA + (512u << 12)) & OP_TAPE_Q12_MASK;
                    wA = dA < 512u ? (int32_t)dA : (int32_t)(1023u - dA);
                    wB = 511 - wA;
                    sa = (op_tape_rd(pA) * wA) >> 9;
                    sb = (op_tape_rd(pB) * wB) >> 9;
                    mid = sa + sb;
                    diff = (sa - sb) >> 2;
                    tl = mid + diff;
                    tr = mid - diff;
                    if (stut == OP_ST_HALF) {
                        op_dsp.lp_l += (tl - op_dsp.lp_l) >> 1;
                        op_dsp.lp_r += (tr - op_dsp.lp_r) >> 1;
                        tl = op_dsp.lp_l;
                        tr = op_dsp.lp_r;
                    } else if (stut == OP_ST_OCT) {
                        tl = (tl * 174 + l * 82) >> 8;
                        tr = (tr * 174 + r * 82) >> 8;
                    }
                } else {
                    tl = l;
                    tr = r;
                }
                {
                    int32_t w = op_dsp.wet_q12, dw = 4096 - w;
                    l = (l * dw + tl * w) >> 12;
                    r = (r * dw + tr * w) >> 12;
                }
            }

            /* 3a. Zero-RAM Stereo Capture-on-Press Stutter (xd_buf[2][XD_N] @ 22.05 kHz, 32-smp seam xfade) */
            if (op_dsp.stut_own) {
                if (is_repeat && op_dsp.stut_cap < op_dsp.stut_len) {
                    op_dsp.stut_aa[0] += (l - op_dsp.stut_aa[0]) >> 1;
                    op_dsp.stut_aa[1] += (r - op_dsp.stut_aa[1]) >> 1;
                    if ((op_dsp.stut_half ^= 1u) != 0u) {
                        xd_buf[0][op_dsp.stut_cap] = op_dsp_sat16(op_dsp.stut_aa[0] >> 2);
                        xd_buf[1][op_dsp.stut_cap] = op_dsp_sat16(op_dsp.stut_aa[1] >> 2);
                        op_dsp.stut_cap++;
                    }
                } else {
                    uint32_t p0 = op_dsp.stut_ph, slen = op_dsp.stut_len ? op_dsp.stut_len : 256u;
                    uint32_t p1 = (p0 + 1u < slen) ? p0 + 1u : 0u;
                    int32_t sl = (int32_t)xd_buf[0][p0] << 2, sr = (int32_t)xd_buf[1][p0] << 2;
                    op_dsp.stut_wet = op_xf_step(op_dsp.stut_wet, is_repeat ? 4096 : 0, 64);
                    if ((op_dsp.stut_half ^= 1u) != 0u) {
                        sl = (sl + ((int32_t)xd_buf[0][p1] << 2)) >> 1;
                        sr = (sr + ((int32_t)xd_buf[1][p1] << 2)) >> 1;
                    } else if (++op_dsp.stut_ph >= slen) {
                        op_dsp.stut_ph = 0u;
                    }
                    if (p0 < 32u && slen > 64u) {
                        uint32_t pt = slen - 32u + p0, wf = p0, wt = 32u - p0;
                        sl = (sl * (int32_t)wf + ((int32_t)xd_buf[0][pt] << 2) * (int32_t)wt) >> 5;
                        sr = (sr * (int32_t)wf + ((int32_t)xd_buf[1][pt] << 2) * (int32_t)wt) >> 5;
                    }
                    if (op_dsp.stut_wet > 0) {
                        int32_t sw = op_dsp.stut_wet, sdw = 4096 - sw;
                        l = (l * sdw + sl * sw) >> 12;
                        r = (r * sdw + sr * sw) >> 12;
                    }
                    if (!is_repeat && op_dsp.stut_wet <= 0) {
                        op_dsp.stut_own = 0u;
                        op_dsp.stut_clr = (uint16_t)XD_N;
                        op_stut_busy = 1u;
                    }
                }
            }

            /* 3b. Click-free MPC-clock-locked PUMP, CHOP, PHONE Bandpass, or Stereo SWIRL */
            if (do_st) {
                uint32_t q96 = ((uint32_t)op_dsp.phase96 * 2731u) >> 10;
                op_dsp.st_xfade = op_xf_step(op_dsp.st_xfade, st_on ? 4096 : 0, 64);
                if (st_on && op_dsp.st_xfade > 0) {
                    int32_t pl = l, pr = r;
                    if (stut == OP_ST_PUMP) {
                        int32_t g = q96 < 32u ? (int32_t)(255u - q96 * 6u) : (int32_t)(48u + (((q96 - 32u) * 238u) >> 8));
                        if (g < 40) g = 40;
                        if (g > 255) g = 255;
                        pl = (l * g) >> 8;
                        pr = (r * g) >> 8;
                        op_dsp.pump_env = (uint8_t)g;
                    } else if (stut == OP_ST_CHOP) {
                        uint32_t sub = (q96 << 2) & 255u;
                        int32_t g = sub < 120u ? 255 : (sub < 140u ? (int32_t)(255 - (sub - 120u) * 12u) : 16);
                        pl = (l * g) >> 8;
                        pr = (r * g) >> 8;
                        op_dsp.pump_env = (uint8_t)g;
                    } else if (stut == OP_ST_PHONE) {
                        int32_t m = (l + r) >> 1;
                        op_dsp.hp_l += (m - op_dsp.hp_l) >> 4;
                        m -= op_dsp.hp_l;
                        op_dsp.lp_l += (m - op_dsp.lp_l) >> 2;
                        m = op_tape_sat(op_dsp.lp_l, 110u);
                        pl = pr = m;
                        op_dsp.pump_env = 255u;
                    } else {
                        int32_t pan = op_tri(((uint32_t)op_dsp.phase96 * 683u) & 65535u);
                        int32_t p3 = (pan * 3) >> 2;
                        pl = (l * (4096 - p3)) >> 12;
                        pr = (r * (4096 + p3)) >> 12;
                        op_dsp.pump_env = (uint8_t)(128 + (pan >> 5));
                    }
                    {
                        int32_t sw = op_dsp.st_xfade, sdw = 4096 - sw;
                        l = (l * sdw + pl * sw) >> 12;
                        r = (r * sdw + pr * sw) >> 12;
                    }
                } else {
                    op_dsp.pump_env = 255u;
                }
            }

            /* 4. Sample-rate decimator & bitcrusher */
            if (do_crsh) {
                if (++op_dsp.sr_acc >= sr_div) {
                    op_dsp.sr_acc = 0;
                    if (qshift) {
                        uint32_t sh = qshift + 7u;
                        op_dsp.hold_l = (l >> sh) << sh;
                        op_dsp.hold_r = (r >> sh) << sh;
                    } else {
                        op_dsp.hold_l = l;
                        op_dsp.hold_r = r;
                    }
                }
                l = op_dsp.hold_l;
                r = op_dsp.hold_r;
            }

            /* 5. Warm Analog Tape Saturation + Gentle Tilt (DIRT > 10%) + Mid/Side Stereo Widener (SPACE > 30%) */
            if (sat_drv > 0u) {
                l = op_tape_sat(l, sat_drv);
                r = op_tape_sat(r, sat_drv);
                if (warm_wt > 0) {
                    op_dsp.warm_lp[0] += (l - op_dsp.warm_lp[0]) >> 1;
                    op_dsp.warm_lp[1] += (r - op_dsp.warm_lp[1]) >> 1;
                    l = (l * (256 - warm_wt) + op_dsp.warm_lp[0] * warm_wt) >> 8;
                    r = (r * (256 - warm_wt) + op_dsp.warm_lp[1] * warm_wt) >> 8;
                }
            }
            if (wide_boost > 0) {
                int32_t mid = (l + r) >> 1, side = (((l - r) >> 1) * wide_boost) >> 8;
                l = mid + side;
                r = mid - side;
            }

            /* 6. Organic vinyl dust crackle */
            if (dust_prob > 0u) {
                uint32_t x = op_dsp.rng;
                x ^= x << 13; x ^= x >> 17; x ^= x << 5;
                op_dsp.rng = x;
                if ((x & 0xFFFFu) < (dust_prob >> 1)) {
                    int32_t pop = (int32_t)((x >> 16) & 4095u) - 2048;
                    op_dsp.dust_env = (pop * (int32_t)dust_prob) >> 5;
                }
                if (op_dsp.dust_env) {
                    l += op_dsp.dust_env;
                    r += (op_dsp.dust_env * 3) >> 2;
                    op_dsp.dust_env = (op_dsp.dust_env * 13) >> 4;
                }
            }

            ml[i] = l;
            mr[i] = r;
            {
                int32_t al = l < 0 ? -l : l, ar = r < 0 ? -r : r;
                if (al > pkl) pkl = al;
                if (ar > pkr) pkr = ar;
            }
        }
        op_dsp.tape_spd = (uint8_t)(op_dsp.rate_q12 <= 0 ? 0 : op_dsp.rate_q12 >= 4096 ? 255 : (op_dsp.rate_q12 * 255) >> 12);
        pkl >>= 10; pkr >>= 10;
        op_dsp.peak_l = (uint8_t)(pkl > 255 ? 255 : pkl);
        op_dsp.peak_r = (uint8_t)(pkr > 255 ? 255 : pkr);
    }
}
