/* SPDX-License-Identifier: GPL-3.0-only
 * Copyright (C) 2026 ChoralRoot FM-1 contributors (OP-1 Playground Studio DSP v2) */
/* Ultra-lean fixed-point OP-1 Master Tape, Lo-Fi & Punch-In FX stage.
 * Runs in fx.c mix_block() right before out_master() (and its look-ahead safety limiter).
 * Bit-identical dry pass-through when idle (only captures live tape ring & VU peaks at <0.1% CPU).
 *
 * Features (all zero-division inside per-sample loop, ~2.3 KB total .bss):
 *   1. Continuous Stereo Tape Wow & Flutter (64-sample dual-rate LFO micro-delay when DIRT > 20%)
 *   2. Micro-Tape Beat-Repeat STUTTER (1/8, 1/16, 1/32, 1/64) + MPC Sidechain PUMP + 1/16 CHOP
 *   3. Click-Free Dual-Head Tape Pitch/Reverse: HALF (-1 Oct Halftime), REV (Reverse Tape), OCT+ (+1 Oct Shimmer)
 *   4. Authentic Tape-Stop / Vinyl Motor BRAKE with exact inertia to 0%/100% + head darkening
 *   5. SP-1200 / OP-1 Sample-Rate Decimator + Bitcrusher + Warm Analog Tape Saturation + Mid/Side Widener
 *   6. Organic Vinyl Dust & Crackle + Real-Time Stereo VU Peak Telemetry (peak_l / peak_r) */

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

/* Placed in .bss (RAM has spare room) so POOL keeps >8.8 KB headroom (build check requires >= 8192 B). */
static int16_t op_tape_buf[OP_TAPE_N];
static int16_t op_wob_l[OP_WOB_N];
static int16_t op_wob_r[OP_WOB_N];

static struct {
    volatile uint8_t dirt;      /* 0..100: Sculpt DIRT macro (tape flutter + warm sat + lo-fi grit + vinyl dust) */
    volatile uint8_t space;     /* 0..100: Sculpt SPACE macro (dynamic Mid/Side stereo enhancer) */
    volatile uint8_t stutter;   /* OP_ST_* (0..9: Off, 1/8..1/64, PUMP, CHOP, HALF, REV, OCT+) */
    volatile uint8_t brake;     /* 0..100: Punch-In tape motor brake (100 = dead stop) */
    volatile uint8_t crush;     /* 0..100: Punch-In SP-1200/OP-1 bit & sample-rate crusher */
    volatile uint8_t bpm_hi;    /* tempo synced from UI (20..255 BPM) for PUMP/CHOP */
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
    uint32_t stut_base;         /* frozen loop start index */
    uint32_t stut_len;          /* frozen loop length (samples) */
    uint32_t stut_ph;           /* loop phase */
    uint32_t wob_w;             /* 64-sample tape flutter write cursor */
    uint32_t wob_ph1, wob_ph2;  /* dual-rate tape flutter LFO phases (Q16) */
    uint32_t pump_ph;           /* BPM-synced quarter-note phase (Q24) */
    uint32_t sr_acc;            /* sample-rate decimator accumulator */
    int32_t hold_l, hold_r;     /* held samples */
    int32_t lp_l, lp_r;         /* one-pole tape-head darkener */
    int32_t hp_l, hp_r;         /* one-pole TELEPHONE highpass */
    int32_t dust_env;           /* vinyl crackle pulse decay */
    uint32_t rng;               /* xorshift32 for vinyl dust */
    int32_t wet_q12;            /* smooth crossfade into tape buffer (0..4096) */
} op_dsp;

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
static inline int32_t op_tape_sat(int32_t x, uint32_t drv_q8)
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

static __attribute__((noinline)) void op_dsp_block(int32_t *ml, int32_t *mr, uint32_t n)
{
    uint32_t dirt = op_dsp.dirt, space = op_dsp.space, stut = op_dsp.stutter, brk = op_dsp.brake, crsh = op_dsp.crush;
    uint32_t bpm = op_dsp.bpm_hi ? op_dsp.bpm_hi : 120u;
    uint32_t i;
    int32_t pkl = 0, pkr = 0;

    if (!op_dsp.rng)
        op_dsp.rng = 0x13579BDFu;
    if (op_dsp.rate_q12 <= 0 && !brk)
        op_dsp.rate_q12 = 4096;

    /* Fast dry pass-through when idle: audio is 100% untouched (bit-identical ChoralRoot),
     * while keeping micro-tape ring warm at FS/3 and measuring live stereo VU peaks! */
    if (dirt <= 10u && space <= 30u && !stut && !brk && !crsh && op_dsp.wet_q12 <= 0 && op_dsp.rate_q12 >= 4092) {
        for (i = 0; i < n; i++) {
            if (++op_dsp.dec_cnt >= 3u) {
                int32_t al = ml[i] < 0 ? -ml[i] : ml[i];
                int32_t ar = mr[i] < 0 ? -mr[i] : mr[i];
                op_dsp.dec_cnt = 0;
                op_tape_buf[op_dsp.wpos & OP_TAPE_MASK] = op_dsp_sat16((ml[i] + mr[i]) >> 3);
                op_dsp.wpos = (op_dsp.wpos + 1u) & OP_TAPE_MASK;
                if (al > pkl) pkl = al;
                if (ar > pkr) pkr = ar;
            }
        }
        op_dsp.tape_spd = 255u;
        op_dsp.pump_env = 255u;
        op_dsp.was_stut = 0;
        op_dsp.was_brk = 0;
        pkl >>= 10; pkr >>= 10;
        op_dsp.peak_l = (uint8_t)(pkl > 255 ? 255 : pkl);
        op_dsp.peak_r = (uint8_t)(pkr > 255 ? 255 : pkr);
        return;
    }

    {
        int32_t is_repeat = (stut >= OP_ST_8 && stut <= OP_ST_64);
        int32_t is_grain = (stut >= OP_ST_HALF && stut <= OP_ST_OCT);
        int32_t brk_active = (brk != 0u) || (op_dsp.rate_q12 < 4060);
        int32_t tgt_rate = brk ? (brk >= 95u ? 0 : (int32_t)(100u - brk) * 41) : 4096;
        int32_t want_tape = (is_repeat || is_grain || brk_active) ? 4096 : 0;
        uint32_t eff_crush = crsh;
        uint32_t sr_div, qshift, dust_prob, wob_depth;
        /* Quarter-note phase step per sample in Q24: (bpm / 60) / 44100 * 2^24 ~= bpm * 6341 */
        uint32_t pump_inc = bpm * 6341u;

        if (dirt > 55u) {
            uint32_t d_cr = ((dirt - 55u) * 48u) / 45u;
            if (d_cr > eff_crush)
                eff_crush = d_cr;
        }
        sr_div = 1u + (eff_crush * 11u) / 100u;
        qshift = eff_crush > 18u ? (eff_crush * 6u) / 100u : 0u;
        dust_prob = (dirt > 35u ? (dirt - 35u) : 0u) + (crsh >> 1);
        wob_depth = dirt > 20u ? ((dirt - 20u) * 26u) / 80u : 0u; /* 0..26 samples of stereo flutter */

        /* Latch stutter micro-loop on transition */
        if (is_repeat && op_dsp.was_stut != (uint8_t)stut) {
            static const uint16_t SLEN[5] = {512, 1024, 640, 384, 224};
            uint32_t nl = SLEN[stut];
            if (!(op_dsp.was_stut >= OP_ST_8 && op_dsp.was_stut <= OP_ST_64)) {
                op_dsp.stut_base = (op_dsp.wpos - nl) & OP_TAPE_MASK;
                op_dsp.stut_ph = 0;
            }
            op_dsp.stut_len = nl;
            if (op_dsp.stut_ph >= nl)
                op_dsp.stut_ph = 0;
        }
        op_dsp.was_stut = (uint8_t)stut;

        /* Latch tape-brake cursor on start */
        if (brk && !op_dsp.was_brk)
            op_dsp.rpos_q12 = ((op_dsp.wpos - 4u) & OP_TAPE_MASK) << 12;
        op_dsp.was_brk = (uint8_t)(brk != 0u);

        for (i = 0; i < n; i++) {
            int32_t l = ml[i], r = mr[i];

            /* 0. Continuous Boards-of-Canada / OP-1 Stereo Tape Flutter (when DIRT > 20%) */
            if (wob_depth > 0u) {
                uint32_t ww = op_dsp.wob_w & OP_WOB_MASK;
                op_wob_l[ww] = op_dsp_sat16(l >> 2);
                op_wob_r[ww] = op_dsp_sat16(r >> 2);
                op_dsp.wob_ph1 = (op_dsp.wob_ph1 + 3u) & 65535u;  /* ~2.0 Hz warm wow */
                op_dsp.wob_ph2 = (op_dsp.wob_ph2 + 13u) & 65535u; /* ~8.7 Hz tape flutter */
                {
                    int32_t mod = (op_tri(op_dsp.wob_ph1) * 3 + op_tri(op_dsp.wob_ph2)) >> 2;
                    int32_t dl_q8 = (30 << 8) + ((mod * (int32_t)wob_depth) >> 4);
                    int32_t dr_q8 = (30 << 8) + (((mod * 7) * (int32_t)wob_depth) >> 7);
                    uint32_t dli = (uint32_t)(dl_q8 >> 8), dlf = (uint32_t)(dl_q8 & 255);
                    uint32_t dri = (uint32_t)(dr_q8 >> 8), drf = (uint32_t)(dr_q8 & 255);
                    uint32_t il0 = (ww - dli) & OP_WOB_MASK, il1 = (il0 - 1u) & OP_WOB_MASK;
                    uint32_t ir0 = (ww - dri) & OP_WOB_MASK, ir1 = (ir0 - 1u) & OP_WOB_MASK;
                    l = ((int32_t)op_wob_l[il0] * (256 - (int32_t)dlf) + (int32_t)op_wob_l[il1] * (int32_t)dlf) >> 6;
                    r = ((int32_t)op_wob_r[ir0] * (256 - (int32_t)drf) + (int32_t)op_wob_r[ir1] * (int32_t)drf) >> 6;
                }
                op_dsp.wob_w = (ww + 1u) & OP_WOB_MASK;
            }

            /* 1. Feed micro-tape ring at FS/3 while not frozen in stutter/brake */
            if (++op_dsp.dec_cnt >= 3u) {
                op_dsp.dec_cnt = 0;
                if (!is_repeat && !brk_active) {
                    op_tape_buf[op_dsp.wpos & OP_TAPE_MASK] = op_dsp_sat16((l + r) >> 3);
                    op_dsp.wpos = (op_dsp.wpos + 1u) & OP_TAPE_MASK;
                }
            }

            /* 2. Exact-settling tape motor inertia + dry/wet crossfade (zero rounding stall!) */
            {
                int32_t dr = tgt_rate - op_dsp.rate_q12;
                if (dr > 0) op_dsp.rate_q12 += (dr + 1023) >> 10;
                else if (dr < 0) op_dsp.rate_q12 += (dr - 1023) >> 10;
                if (brk >= 95u && op_dsp.rate_q12 < 12)
                    op_dsp.rate_q12 = 0;
            }
            {
                int32_t dw = want_tape - op_dsp.wet_q12;
                if (dw > 0) op_dsp.wet_q12 += (dw + 63) >> 6;
                else if (dw < 0) op_dsp.wet_q12 += (dw - 63) >> 6;
            }

            /* 3. Tape-Head FX: Micro-Stutter, Dual-Head HALF / REV / OCT+, or Vinyl Motor Brake (incl. spin-up!) */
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
                } else if (is_repeat) {
                    if (op_dsp.dec_cnt == 0u) {
                        op_dsp.stut_ph++;
                        if (op_dsp.stut_ph >= op_dsp.stut_len)
                            op_dsp.stut_ph = 0;
                    }
                    {
                        uint32_t p2 = op_dsp.stut_ph + 12u;
                        uint32_t idx = (op_dsp.stut_base + op_dsp.stut_ph) & OP_TAPE_MASK;
                        uint32_t idx2;
                        int32_t s0, s1, env = 16;
                        if (p2 >= op_dsp.stut_len) p2 -= op_dsp.stut_len;
                        idx2 = (op_dsp.stut_base + p2) & OP_TAPE_MASK;
                        s0 = (int32_t)op_tape_buf[idx] << 2;
                        s1 = (int32_t)op_tape_buf[idx2] << 2;
                        if (op_dsp.stut_ph < 16u)
                            env = (int32_t)op_dsp.stut_ph;
                        else if (op_dsp.stut_ph + 16u > op_dsp.stut_len)
                            env = (int32_t)(op_dsp.stut_len - op_dsp.stut_ph);
                        tl = (s0 * env) >> 4;
                        tr = (s1 * env) >> 4;
                    }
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
                    diff = (sa - sb) >> 2; /* organic stereo spread between the two tape heads */
                    tl = mid + diff;
                    tr = mid - diff;
                    if (stut == OP_ST_HALF) {
                        /* Warm syrupy 6-ips tape head roll-off */
                        op_dsp.lp_l += (tl - op_dsp.lp_l) >> 1;
                        op_dsp.lp_r += (tr - op_dsp.lp_r) >> 1;
                        tl = op_dsp.lp_l;
                        tr = op_dsp.lp_r;
                    } else if (stut == OP_ST_OCT) {
                        /* Blend +1 Octave shimmer (68%) with warm dry fundamental (32%) */
                        tl = (tl * 174 + l * 82) >> 8;
                        tr = (tr * 174 + r * 82) >> 8;
                    }
                } else {
                    /* Click-free release crossfade directly into dry signal */
                    tl = l;
                    tr = r;
                }
                {
                    int32_t w = op_dsp.wet_q12, dw = 4096 - w;
                    l = (l * dw + tl * w) >> 12;
                    r = (r * dw + tr * w) >> 12;
                }
            }

            /* 3b. BPM-synced MPC Sidechain PUMP, CHOP, PHONE Bandpass, or Stereo SWIRL */
            op_dsp.pump_ph = (op_dsp.pump_ph + pump_inc) & 0xFFFFFFu;
            if (stut == OP_ST_PUMP) {
                uint32_t q = op_dsp.pump_ph >> 16;
                int32_t g = q < 32u ? (int32_t)(255u - q * 6u) : (int32_t)(48u + (((q - 32u) * 238u) >> 8));
                if (g < 40) g = 40;
                if (g > 255) g = 255;
                l = (l * g) >> 8;
                r = (r * g) >> 8;
                op_dsp.pump_env = (uint8_t)g;
            } else if (stut == OP_ST_CHOP) {
                uint32_t sub = (op_dsp.pump_ph >> 14) & 255u;
                int32_t g = sub < 120u ? 255 : (sub < 140u ? (int32_t)(255 - (sub - 120u) * 12u) : 16);
                l = (l * g) >> 8;
                r = (r * g) >> 8;
                op_dsp.pump_env = (uint8_t)g;
            } else if (stut == OP_ST_PHONE) {
                int32_t m = (l + r) >> 1;
                op_dsp.hp_l += (m - op_dsp.hp_l) >> 4;
                m -= op_dsp.hp_l;
                op_dsp.lp_l += (m - op_dsp.lp_l) >> 2;
                m = op_tape_sat(op_dsp.lp_l, 110u);
                l = r = m;
                op_dsp.pump_env = 255u;
            } else if (stut == OP_ST_SWIRL) {
                int32_t pan = op_tri((op_dsp.pump_ph >> 9) & 65535u);
                int32_t p3 = (pan * 3) >> 2;
                l = (l * (4096 - p3)) >> 12;
                r = (r * (4096 + p3)) >> 12;
                op_dsp.pump_env = (uint8_t)(128 + (pan >> 5));
            } else {
                op_dsp.pump_env = 255u;
            }

            /* 4. Sample-rate decimator & bitcrusher */
            if (sr_div > 1u || qshift > 0u) {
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

            /* 5. Warm Analog Tape Saturation (DIRT > 10%) + Mid/Side Stereo Widener (SPACE > 30%) */
            if (dirt > 10u) {
                uint32_t drv = ((dirt - 10u) * 180u) >> 7;
                l = op_tape_sat(l, drv);
                r = op_tape_sat(r, drv);
            }
            if (space > 30u) {
                int32_t mid = (l + r) >> 1, side = (l - r) >> 1;
                int32_t boost = 256 + (int32_t)(((space - 30u) * 140u) >> 7);
                side = (side * boost) >> 8;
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
