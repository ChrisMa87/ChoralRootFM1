/* SPDX-License-Identifier: GPL-3.0-only
 * TinyOS 5.2 — SP-404 Master Punch-In Performance Deck (0 B extra .pool!)
 * 7 Momentary Master-FX Pads on F3..B3 (PERF view) or CC 44 (1..7):
 *   1: 1/8  Beat-Repeat Stutter    5: ISO  DJ HP Isolator (~450 Hz)
 *   2: 1/16 Glitch Roll            6: LOFI 8-bit / 4x-Hold Radio Crush
 *   3: HALF 0.5x Vinyl Downpitch   7: BRK  Master Tape-Brake
 *   4: REV  Master Reverse Swoosh
 * Uses 32,768 B in .bss (22.05 kHz stereo ring). Smooth ~6 ms wet crossfade! */

#define TC_PERF_N    8192u
#define TC_PERF_MASK 8191u

static const char *const TC_PERF_NAMES[7] = {"1/8", "1/16", "HLF", "REV", "ISO", "LFI", "BRK"};

static int16_t tc_perf_buf[2][TC_PERF_N]; /* 32,768 B in .bss, 0 B .pool */

static struct {
    uint32_t wr;
    uint32_t cap_pos;       /* frozen write origin when stuttering/reversing */
    uint32_t rd_q8;         /* Q8 fractional read pointer */
    int32_t  spd_q12;       /* read rate for BRK/HALF/REV */
    int32_t  wet_q15;       /* smooth ~6 ms crossfade 0..32767 */
    uint8_t  prev_pad;
    uint8_t  half_tog;
    /* ISO resonant DJ HPF state (44.1 kHz stereo) */
    int32_t  iso_lp_l, iso_bp_l;
    int32_t  iso_lp_r, iso_bp_r;
    /* LOFI sample-and-hold & radio bandpass */
    int32_t  lofi_hold_l, lofi_hold_r;
    int32_t  lofi_lp_l, lofi_hp_l;
    int32_t  lofi_lp_r, lofi_hp_r;
    uint8_t  lofi_cnt;
    int16_t  prev_l, prev_r;
} tc_pf;

static void tc_perf_init(void)
{
    memset(&tc_pf, 0, sizeof tc_pf);
    memset(tc_perf_buf, 0, sizeof tc_perf_buf);
    tc_pf.spd_q12 = 4096;
}

/* HOT RAMTEXT SP-404 MASTER FX PROCESSOR: ZERO divides, ZERO XIP calls! */
static TC_HOT_TC void tc_perf_process_hot(int32_t *ml_io, int32_t *mr_io, uint32_t n,
                                          uint8_t pad, uint32_t loop_len)
{
    uint32_t i;
    int32_t wet_tgt = pad ? 32767 : 0;
    int32_t is_cap = (pad == 1u || pad == 2u || pad == 3u || pad == 4u || pad == 7u);

    for (i = 0; i < n; i++) {
        int32_t dry_l = ml_io[i];
        int32_t dry_r = mr_io[i];
        int32_t fx_l = dry_l, fx_r = dry_r;

        /* Smooth ~6 ms crossfade */
        if (tc_pf.wet_q15 < wet_tgt) {
            tc_pf.wet_q15 += 128;
            if (tc_pf.wet_q15 > 32767) tc_pf.wet_q15 = 32767;
        } else if (tc_pf.wet_q15 > wet_tgt) {
            tc_pf.wet_q15 -= 128;
            if (tc_pf.wet_q15 < 0) tc_pf.wet_q15 = 0;
        }

        /* Continuously capture 22.05 kHz master stereo while not holding a capture FX */
        tc_pf.half_tog ^= 1u;
        if (!tc_pf.half_tog && !is_cap) {
            tc_perf_buf[0][tc_pf.wr] = (int16_t)tc_clamp16(dry_l);
            tc_perf_buf[1][tc_pf.wr] = (int16_t)tc_clamp16(dry_r);
            tc_pf.wr = (tc_pf.wr + 1u) & TC_PERF_MASK;
        }

        if (tc_pf.wet_q15 > 0) {
            if (pad == 1u || pad == 2u) {
                /* 1/8 or 1/16 beat-synced stutter repeat */
                if (!tc_pf.half_tog) {
                    uint32_t idx = (tc_pf.cap_pos + (tc_pf.rd_q8 >> 8)) & TC_PERF_MASK;
                    int32_t s_l = tc_perf_buf[0][idx];
                    int32_t s_r = tc_perf_buf[1][idx];
                    tc_pf.rd_q8 += 256u;
                    uint32_t end_q8 = loop_len << 8;
                    if (tc_pf.rd_q8 >= end_q8) tc_pf.rd_q8 -= end_q8;
                    tc_pf.prev_l = (int16_t)s_l;
                    tc_pf.prev_r = (int16_t)s_r;
                }
                fx_l = tc_pf.prev_l;
                fx_r = tc_pf.prev_r;
            } else if (pad == 3u || pad == 4u || pad == 7u) {
                /* HALF (0.5x), REV (-1.0x), or BRK (decelerating tape brake) */
                if (pad == 7u) {
                    if (tc_pf.spd_q12 > 0) tc_pf.spd_q12 -= 3;
                    if (tc_pf.spd_q12 < 0) tc_pf.spd_q12 = 0;
                } else if (pad == 3u) {
                    tc_pf.spd_q12 = 2048;
                } else {
                    tc_pf.spd_q12 = -4096;
                }
                if (!tc_pf.half_tog) {
                    uint32_t i0 = (tc_pf.rd_q8 >> 8) & TC_PERF_MASK;
                    uint32_t i1 = (i0 + 1u) & TC_PERF_MASK;
                    int32_t fr = (int32_t)(tc_pf.rd_q8 & 255u);
                    int32_t a0 = tc_perf_buf[0][i0];
                    int32_t a1 = tc_perf_buf[1][i0];
                    tc_pf.prev_l = (int16_t)(a0 + (((tc_perf_buf[0][i1] - a0) * fr) >> 8));
                    tc_pf.prev_r = (int16_t)(a1 + (((tc_perf_buf[1][i1] - a1) * fr) >> 8));
                    int32_t step = tc_pf.spd_q12 >> 4; /* Q12 -> Q8 */
                    tc_pf.rd_q8 = (uint32_t)((int32_t)tc_pf.rd_q8 + step) & ((TC_PERF_N << 8) - 1u);
                }
                fx_l = tc_pf.prev_l;
                fx_r = tc_pf.prev_r;
            } else if (pad == 5u) {
                /* DJ High-Pass Isolator (~450 Hz resonant cut) */
                int32_t hpl = dry_l - tc_pf.iso_lp_l - ((tc_pf.iso_bp_l * 19000) >> 15);
                tc_pf.iso_bp_l = tc_clamp16(tc_pf.iso_bp_l + ((2100 * hpl) >> 15));
                tc_pf.iso_lp_l = tc_clamp16(tc_pf.iso_lp_l + ((2100 * tc_pf.iso_bp_l) >> 15));
                int32_t hpr = dry_r - tc_pf.iso_lp_r - ((tc_pf.iso_bp_r * 19000) >> 15);
                tc_pf.iso_bp_r = tc_clamp16(tc_pf.iso_bp_r + ((2100 * hpr) >> 15));
                tc_pf.iso_lp_r = tc_clamp16(tc_pf.iso_lp_r + ((2100 * tc_pf.iso_bp_r) >> 15));
                fx_l = hpl;
                fx_r = hpr;
            } else if (pad == 6u) {
                /* Warm 8-bit decimation + 4x S&H + radio bandpass */
                if ((tc_pf.lofi_cnt++ & 3u) == 0u) {
                    tc_pf.lofi_hold_l = dry_l & ~255;
                    tc_pf.lofi_hold_r = dry_r & ~255;
                }
                tc_pf.lofi_lp_l += ((tc_pf.lofi_hold_l - tc_pf.lofi_lp_l) * 11500) >> 15;
                tc_pf.lofi_hp_l += ((tc_pf.lofi_lp_l - tc_pf.lofi_hp_l) * 1400) >> 15;
                tc_pf.lofi_lp_r += ((tc_pf.lofi_hold_r - tc_pf.lofi_lp_r) * 11500) >> 15;
                tc_pf.lofi_hp_r += ((tc_pf.lofi_lp_r - tc_pf.lofi_hp_r) * 1400) >> 15;
                fx_l = tc_softclip(((tc_pf.lofi_lp_l - tc_pf.lofi_hp_l) * 3) >> 1);
                fx_r = tc_softclip(((tc_pf.lofi_lp_r - tc_pf.lofi_hp_r) * 3) >> 1);
            } else if (tc_pf.prev_pad != 0u) {
                fx_l = tc_pf.prev_l;
                fx_r = tc_pf.prev_r;
            }

            int32_t w = tc_pf.wet_q15;
            int32_t dw = 32767 - w;
            ml_io[i] = (dry_l * dw + fx_l * w) >> 15;
            mr_io[i] = (dry_r * dw + fx_r * w) >> 15;
        }
    }
}

static void tc_perf_process(int32_t *ml, int32_t *mr, uint32_t n)
{
    uint8_t pad = tc.perf_pad;
    if (pad != tc_pf.prev_pad) {
        if (pad == 1u || pad == 2u) {
            uint32_t div = (pad == 1u) ? 4u : 8u;
            uint32_t len = tc_clk.beat_samples / div;
            if (len < 256u) len = 256u;
            if (len > 7800u) len = 7800u;
            tc_pf.cap_pos = (tc_pf.wr + TC_PERF_N - len) & TC_PERF_MASK;
            tc_pf.rd_q8 = 0;
        } else if (pad == 3u || pad == 4u || pad == 7u) {
            tc_pf.rd_q8 = ((tc_pf.wr + TC_PERF_N - 64u) & TC_PERF_MASK) << 8;
            tc_pf.spd_q12 = (pad == 3u) ? 2048 : ((pad == 4u) ? -4096 : 4096);
        }
        if (pad != 0u) tc_pf.prev_pad = pad;
    }

    if (pad == 0u && tc_pf.wet_q15 == 0) {
        tc_pf.prev_pad = 0;
        tc_pf.spd_q12 = 4096;
        /* Keep capture buffer warm for instant zero-glitch punch-in */
        uint32_t i;
        for (i = 0; i < n; i++) {
            tc_pf.half_tog ^= 1u;
            if (!tc_pf.half_tog) {
                tc_perf_buf[0][tc_pf.wr] = (int16_t)tc_clamp16(ml[i]);
                tc_perf_buf[1][tc_pf.wr] = (int16_t)tc_clamp16(mr[i]);
                tc_pf.wr = (tc_pf.wr + 1u) & TC_PERF_MASK;
            }
        }
        return;
    }

    uint32_t loop_len = tc_clk.beat_samples / ((pad == 2u) ? 8u : 4u);
    if (loop_len < 256u) loop_len = 256u;
    if (loop_len > 7800u) loop_len = 7800u;
    uint8_t eff_pad = pad ? pad : tc_pf.prev_pad;
    FM1_FAR(tc_perf_process_hot)(ml, mr, n, eff_pad, loop_len);
    if (pad == 0u && tc_pf.wet_q15 == 0) tc_pf.prev_pad = 0;
}
