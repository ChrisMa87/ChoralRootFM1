/* SPDX-License-Identifier: GPL-3.0-only
 * TinyOS 4.1 — Pocket Groove Companion (4-voice Lo-Fi Drum Engine, 0 B .pool!)
 * 8 curated 16-step grooves locked to tc_clock 96 PPQN with MPC-style swing (50..68%).
 * Smart MPC coexistence: auto-mutes on incoming EXT MIDI clock rising edge. */

#ifndef TC_NGROOVES
#define TC_NGROOVES 9u
#endif

static const char *const TC_GRV_NAMES[TC_NGROOVES] = {
    "LOFI DUST", "UK GARAGE", "HOUSE 4x4", "TINY BRUSH",
    "BREAKBEAT", "AMBIENT PLS", "AFRO SHAKER", "HALF-TIME", "USER"
};

/* Per-pattern 16-step velocity grids (0=rest, 1..127=vel; bit7 on hat = open hat) */
typedef struct {
    uint8_t kick[16];
    uint8_t snare[16];
    uint8_t hat[16];
} tc_grv_pat_t;

/* Editable Pattern #9 (USER): defaults to Berlin Dub, saved in Flash & WebMIDI Studio */
static tc_grv_pat_t tc_user_grv = {
    {118,0,0,0, 114,0,0,0, 118,0,0,46, 114,0,0,0},
    {0,0,0,0, 88,0,0,0, 0,0,0,0, 92,0,34,0},
    {48,0,192,38, 48,0,192,0, 48,0,196,38, 48,0,192,42}
};

static const tc_grv_pat_t TC_GROOVES[8] = {
    /* 01 LOFI DUST — relaxed 88 BPM boom-bap */
    {
        {118,0,0,0, 0,0,0,46, 0,0,104,0, 0,0,0,38},
        {0,0,0,0, 102,0,0,28, 0,0,0,0, 108,0,32,0},
        {62,0,48,0, 68,0,50,0, 64,0,48,0, 70,0,196,0}
    },
    /* 02 UK GARAGE — syncopated 2-step */
    {
        {120,0,0,0, 0,0,0,52, 0,0,98,0, 0,0,0,0},
        {0,0,0,0, 106,0,0,34, 0,0,0,0, 108,0,30,0},
        {58,0,66,34, 0,0,68,38, 60,0,198,32, 0,0,64,42}
    },
    /* 03 HOUSE 4x4 — warm 4-on-the-floor + offbeat hats */
    {
        {122,0,0,0, 114,0,0,0, 120,0,0,0, 116,0,0,0},
        {0,0,0,0, 92,0,0,0, 0,0,0,0, 96,0,0,28},
        {42,0,206,0, 44,0,208,0, 42,0,204,0, 46,0,210,36}
    },
    /* 04 TINY BRUSH — intimate jazz/rim & shaker pulse */
    {
        {86,0,0,0, 0,0,34,0, 0,0,78,0, 0,0,0,0},
        {0,0,0,0, 74,0,0,30, 0,0,0,0, 78,0,0,28},
        {56,36,48,32, 58,34,52,30, 56,34,48,36, 62,38,54,34}
    },
    /* 05 BREAKBEAT — rolling lo-fi break */
    {
        {118,0,54,0, 0,0,0,0, 0,0,108,0, 0,0,0,0},
        {0,0,0,0, 108,0,0,42, 0,38,0,0, 112,0,0,46},
        {64,0,52,32, 68,0,54,36, 62,0,196,34, 66,0,56,38}
    },
    /* 06 AMBIENT PLS — minimal deep pulse + soft shaker */
    {
        {96,0,0,0, 0,0,0,0, 0,0,0,0, 0,0,64,0},
        {0,0,0,0, 0,0,0,0, 62,0,0,0, 0,0,0,0},
        {44,0,0,0, 38,0,0,0, 46,0,0,0, 36,0,170,0}
    },
    /* 07 AFRO SHAKER — organic driving percussion */
    {
        {114,0,0,52, 0,0,98,0, 0,0,104,0, 0,48,0,0},
        {0,0,0,68, 0,0,0,0, 82,0,0,58, 0,0,76,0},
        {72,42,60,44, 74,40,62,48, 70,44,194,42, 76,40,64,46}
    },
    /* 08 HALF-TIME — deep slow downtempo */
    {
        {124,0,0,0, 0,0,0,0, 0,0,62,0, 0,0,44,0},
        {0,0,0,0, 0,0,0,0, 116,0,0,0, 0,0,0,32},
        {54,0,44,0, 56,0,42,0, 58,0,48,0, 54,0,194,0}
    },
};

static struct {
    uint8_t  step;
    uint8_t  bar_cnt;
    uint8_t  tick_acc;
    uint8_t  prev_ext_lock;
    uint8_t  pulse_cnt;
    uint32_t rng;
    /* Kick voice */
    uint32_t k_ph;
    uint32_t k_inc;
    int32_t  k_env;
    int32_t  k_penv;
    /* Snare/Rim voice */
    uint32_t s_ph;
    int32_t  s_env;
    int32_t  s_bp_lp, s_bp_hp;
    int32_t  s_vel;
    /* Hat/Shaker voice */
    int32_t  h_env;
    int32_t  h_rel;
    int32_t  h_lp, h_hp;
    int32_t  h_vel;
    /* Warm tape LPF on drum bus */
    int32_t  bus_lp_l, bus_lp_r;
} tc_grv;

static int16_t tc_grv_buf[2][TC_CTL];

static void tc_groove_init(void)
{
    memset(&tc_grv, 0, sizeof tc_grv);
    tc_grv.rng = 0x6A09E667u;
    tc_grv.h_rel = 31000;
}

static void tc_groove_reset_bar(void)
{
    tc_grv.step = 0;
    tc_grv.bar_cnt = 0;
    tc_grv.tick_acc = 0;
}

static void tc_groove_trigger_step(uint8_t pat_idx, uint8_t s16)
{
    const tc_grv_pat_t *p = (pat_idx >= 8u) ? &tc_user_grv : &TC_GROOVES[pat_idx];
    uint8_t kv = p->kick[s16];
    uint8_t sv = p->snare[s16];
    uint8_t hv = p->hat[s16];
    /* Musical Bar-4 / Bar-8 Auto-Drum-Fill on final 2 beats (steps 8..15) */
    int is_fill = ((tc.groove_fill == 1u && (tc_grv.bar_cnt & 3u) == 3u) ||
                   (tc.groove_fill == 2u && (tc_grv.bar_cnt & 7u) == 7u));
    if (is_fill && s16 >= 8u) {
        if (s16 == 14u || s16 == 15u) kv = 0; /* breath before Bar 1 kick */
        if (s16 == 10u) sv = sv > 72u ? sv : 72u;
        if (s16 == 11u) sv = sv > 58u ? sv : 58u;
        if (s16 == 13u) sv = sv > 84u ? sv : 84u;
        if (s16 == 14u) { sv = sv > 98u ? sv : 98u; hv = 204u; /* open hat pickup */ }
        if (s16 == 15u) sv = sv > 112u ? sv : 112u;
    }
    if (kv) {
        tc_grv.k_ph = 0;
        tc_grv.k_env = (int32_t)kv * 256;
        tc_grv.k_penv = 32767;
        tc_grv.k_inc = 4700000u; /* ~48 Hz fundamental */
        tc_grv.pulse_cnt = 12;
    }
    if (sv) {
        tc_grv.s_ph = 0;
        tc_grv.s_env = (int32_t)sv * 256;
        tc_grv.s_vel = sv;
    }
    if (hv) {
        int is_open = (hv & 0x80u) != 0u;
        uint8_t vel = hv & 0x7Fu;
        tc_grv.rng ^= tc_grv.rng << 13; tc_grv.rng ^= tc_grv.rng >> 17; tc_grv.rng ^= tc_grv.rng << 5;
        int32_t hum = (int32_t)(tc_grv.rng & 15u) - 8;
        int32_t vv = (int32_t)vel + hum;
        if (vv < 12) vv = 12;
        tc_grv.h_env = vv * 256;
        tc_grv.h_vel = vv;
        tc_grv.h_rel = is_open ? 32460 : 30700;
    }
}

static void tc_groove_tick(void)
{
    /* Smart MPC coexistence: auto-mute internal drums on EXT clock rising edge */
    if (tc_clk.ext_locked && !tc_grv.prev_ext_lock) {
        tc.groove_playing = 0;
        tc.ui_dirty_cc = 1;
    }
    tc_grv.prev_ext_lock = tc_clk.ext_locked;

    if (tc_grv.pulse_cnt) tc_grv.pulse_cnt--;
    if (!tc.groove_playing || tc.groove_pat == 0u) return;

    uint8_t steps = tc_clk.tick96_step;
    if (!steps) return;

    uint32_t sw = tc.swing < 50u ? 50u : (tc.swing > 68u ? 68u : tc.swing);
    uint8_t sw_a = (uint8_t)((48u * sw) / 100u);
    uint8_t sw_b = (uint8_t)(48u - sw_a);

    if (tc_clk.bar_start) {
        tc_grv.bar_cnt = (uint8_t)((tc_grv.bar_cnt + 1u) & 7u);
        tc_grv.step = 0;
        uint8_t pat = (uint8_t)(tc.groove_pat - 1u);
        tc_groove_trigger_step(pat, 0u);
        tc_grv.tick_acc = 0;
        tc_grv.step = 1u;
        return;
    }

    while (steps--) {
        uint8_t div = (tc_grv.step & 1u) ? sw_a : sw_b;
        tc_grv.tick_acc++;
        if (tc_grv.tick_acc >= div) {
            tc_grv.tick_acc = 0;
            tc_groove_trigger_step((uint8_t)(tc.groove_pat - 1u), tc_grv.step & 15u);
            tc_grv.step = (uint8_t)((tc_grv.step + 1u) & 15u);
        }
    }
}

typedef struct {
    int32_t lvl_q15;
    int32_t spd_q12;
    uint32_t rng;
    const int16_t *sin_tbl;
} tc_grv_blk_t;

/* HOT RAMTEXT DRUM ENGINE: ZERO divides, ZERO XIP calls! */
static TC_HOT_TC void tc_groove_render_hot(int16_t out_l[TC_CTL], int16_t out_r[TC_CTL], tc_grv_blk_t *b)
{
    int32_t s;
    for (s = 0; s < (int32_t)TC_CTL; s++) {
        int32_t dl = 0, dr = 0;
        int32_t ns = tc_rng_step(&b->rng);

        /* Warm pitch-drop Kick */
        if (tc_grv.k_env > 12) {
            tc_grv.k_penv = (tc_grv.k_penv * 31900) >> 15;
            uint32_t ki = tc_grv.k_inc + (uint32_t)(tc_grv.k_penv * 320);
            tc_grv.k_ph += (uint32_t)(((uint64_t)ki * (uint32_t)b->spd_q12) >> 12);
            int32_t ks = (tc_sin_q15(tc_grv.k_ph, b->sin_tbl) * tc_grv.k_env) >> 15;
            ks = tc_softclip((ks * 20000) >> 15);
            dl += ks; dr += ks;
            tc_grv.k_env = (tc_grv.k_env * 32540) >> 15;
        } else {
            tc_grv.k_env = 0;
        }

        /* Soft wood Rim / brush Snare */
        if (tc_grv.s_env > 12) {
            tc_grv.s_ph += 20400000u; /* ~210 Hz rim body */
            int32_t body = tc_sin_q15(tc_grv.s_ph, b->sin_tbl) >> 2;
            tc_grv.s_bp_lp += ((ns - tc_grv.s_bp_lp) * 9500) >> 15;
            tc_grv.s_bp_hp += ((tc_grv.s_bp_lp - tc_grv.s_bp_hp) * 2400) >> 15;
            int32_t sn = (((tc_grv.s_bp_lp - tc_grv.s_bp_hp) + body) * tc_grv.s_env) >> 16;
            dl += sn;
            dr += (sn * 29000) >> 15;
            tc_grv.s_env = (tc_grv.s_env * 32120) >> 15;
        } else {
            tc_grv.s_env = 0;
        }

        /* Crisp/soft Shaker & Hat */
        if (tc_grv.h_env > 12) {
            tc_grv.h_lp += ((ns - tc_grv.h_lp) * 18500) >> 15;
            tc_grv.h_hp += ((tc_grv.h_lp - tc_grv.h_hp) * 8500) >> 15;
            int32_t ht = ((tc_grv.h_lp - tc_grv.h_hp) * tc_grv.h_env) >> 16;
            dl += (ht * 22000) >> 15;
            dr += (ht * 30000) >> 15;
            tc_grv.h_env = (tc_grv.h_env * tc_grv.h_rel) >> 15;
        } else {
            tc_grv.h_env = 0;
        }

        /* Warm Tape LPF (~4.8 kHz) so drums sit warmly under Felt Piano & Cloud */
        tc_grv.bus_lp_l += ((dl - tc_grv.bus_lp_l) * 17500) >> 15;
        tc_grv.bus_lp_r += ((dr - tc_grv.bus_lp_r) * 17500) >> 15;
        out_l[s] = (int16_t)tc_clamp16((tc_grv.bus_lp_l * b->lvl_q15) >> 15);
        out_r[s] = (int16_t)tc_clamp16((tc_grv.bus_lp_r * b->lvl_q15) >> 15);
    }
}

static void tc_groove_render(int16_t out_l[TC_CTL], int16_t out_r[TC_CTL])
{
    if ((tc.groove_lvl == 0u && tc_stem_g[2] == 0) ||
        (tc_grv.k_env == 0 && tc_grv.s_env == 0 && tc_grv.h_env == 0 &&
         tc_grv.bus_lp_l == 0 && tc_grv.bus_lp_r == 0)) {
        memset(out_l, 0, TC_CTL * sizeof(int16_t));
        memset(out_r, 0, TC_CTL * sizeof(int16_t));
        return;
    }
    tc_grv_blk_t blk;
    blk.lvl_q15 = ((int32_t)tc.groove_lvl * 135);
    if (blk.lvl_q15 > 17500) blk.lvl_q15 = 17500;
    blk.lvl_q15 = (blk.lvl_q15 * (int32_t)tc_stem_g[2]) >> 15;
    blk.spd_q12 = tc_tape_speed_q12;
    blk.rng = tc_grv.rng;
    blk.sin_tbl = TC_SIN;
    FM1_FAR(tc_groove_render_hot)(out_l, out_r, &blk);
    tc_grv.rng = blk.rng;
}
