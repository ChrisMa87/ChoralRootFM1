/* SPDX-License-Identifier: GPL-3.0-only
 * TinyOS 3.0 — Core 1 Dedicated Stereo Granular Cloud & Micro-Looper
 * 3-second stereo ring buffer @ 22.05 kHz (262,144 B in .pool) + 8 Hann grains
 * + 4-line allpass/FDN stereo diffusor (8,192 B in .pool) + MPC Beat-Pump. */

/* Exact 256-entry Q15 Hann window stored in .res (512 B) */
static const uint16_t TC_HANN[256] AF_RES = {
    0, 5, 20, 45, 80, 124, 179, 243, 317, 401, 495, 598, 711, 833, 965, 1106,
    1257, 1416, 1585, 1763, 1949, 2145, 2349, 2561, 2782, 3011, 3249, 3494, 3747, 4008, 4276, 4552,
    4834, 5124, 5421, 5724, 6034, 6350, 6672, 7000, 7334, 7673, 8018, 8367, 8722, 9081, 9444, 9812,
    10184, 10559, 10938, 11321, 11706, 12094, 12485, 12879, 13274, 13671, 14070, 14470, 14872, 15274, 15677, 16081,
    16484, 16888, 17291, 17694, 18096, 18497, 18897, 19295, 19691, 20085, 20477, 20867, 21254, 21638, 22019, 22396,
    22770, 23139, 23505, 23866, 24223, 24575, 24922, 25264, 25601, 25932, 26257, 26576, 26889, 27195, 27495, 27789,
    28075, 28354, 28626, 28891, 29148, 29397, 29638, 29871, 30096, 30313, 30521, 30721, 30912, 31094, 31267, 31432,
    31587, 31732, 31869, 31996, 32114, 32222, 32320, 32409, 32488, 32557, 32617, 32666, 32706, 32736, 32756, 32766,
    32766, 32756, 32736, 32706, 32666, 32617, 32557, 32488, 32409, 32320, 32222, 32114, 31996, 31869, 31732, 31587,
    31432, 31267, 31094, 30912, 30721, 30521, 30313, 30096, 29871, 29638, 29397, 29148, 28891, 28626, 28354, 28075,
    27789, 27495, 27195, 26889, 26576, 26257, 25932, 25601, 25264, 24922, 24575, 24223, 23866, 23505, 23139, 22770,
    22396, 22019, 21638, 21254, 20867, 20477, 20085, 19691, 19295, 18897, 18497, 18096, 17694, 17291, 16888, 16484,
    16081, 15677, 15274, 14872, 14470, 14070, 13671, 13274, 12879, 12485, 12094, 11706, 11321, 10938, 10559, 10184,
    9812, 9444, 9081, 8722, 8367, 8018, 7673, 7334, 7000, 6672, 6350, 6034, 5724, 5421, 5124, 4834,
    4552, 4276, 4008, 3747, 3494, 3249, 3011, 2782, 2561, 2349, 2145, 1949, 1763, 1585, 1416, 1257,
    1106, 965, 833, 711, 598, 495, 401, 317, 243, 179, 124, 80, 45, 20, 5, 0,
};

/* Non-empty .res2 marker so tools/build.py always packs a valid res2.bin */
static const uint32_t TC_RES2_TAG[4] __attribute__((section(".res2.tc"), used)) = {
    0x54433330u, 3u, 0u, 1u
};

/* 3.0 s stereo granular buffer @ 22.05 kHz (262,144 B) + 4 allpass lines (8,192 B) */
static int16_t tc_cloud_buf[2][TC_CLOUD_N] __attribute__((section(".pool")));
static int16_t tc_diff_buf[4][TC_DIFF_N] __attribute__((section(".pool")));

static const uint16_t TC_AP_LEN[4] = {179u, 311u, 211u, 353u};

typedef struct {
    uint8_t  active;
    uint8_t  tag;        /* 0=norm, 1=rev, 2=shm, 3=frz */
    uint8_t  pan_l;      /* 0..255 */
    uint8_t  pan_r;
    uint32_t pos_q8;     /* read position in cloud_buf (Q8 samples, wrapped modulo 65536*256) */
    int32_t  inc_q8;     /* playback rate (+256=1x, -256=rev, +512=oct, +384=fifth) */
    uint32_t env_ph16;   /* 0..65535 grain window phase */
    uint32_t env_inc16;  /* phase increment per 22.05 kHz sample */
    uint8_t  vis_x;
    uint8_t  vis_y;
} tc_grain_t;

static struct {
    uint32_t wr;
    uint32_t diff_w[4];
    int32_t  lp_l, lp_r;
    int32_t  fb_l, fb_r;
    int16_t  prev_up_l, prev_up_r;
    int32_t  frz_gain_q15;
    int32_t  spd_q12;
    uint32_t spawn_cnt;
    uint32_t rng;
    tc_grain_t g[TC_NGRAINS];
} tc_cl;

static inline uint32_t tc_cl_rng(void)
{
    tc_cl.rng ^= tc_cl.rng << 13;
    tc_cl.rng ^= tc_cl.rng >> 17;
    tc_cl.rng ^= tc_cl.rng << 5;
    return tc_cl.rng;
}

static inline int32_t tc_hann_at(uint32_t ph16)
{
    if (!cr_res_ok) {
        /* Triangle fallback if .res region unavailable */
        uint32_t t = ph16 & 65535u;
        return (int32_t)(t < 32768u ? t : 65535u - t);
    }
    uint32_t idx = (ph16 >> 8) & 255u;
    return (int32_t)TC_HANN[idx];
}

static inline int32_t tc_cloud_read_lin(uint32_t ch, uint32_t pos_q8)
{
    uint32_t i0 = (pos_q8 >> 8) & TC_CLOUD_MASK;
    uint32_t i1 = (i0 + 1u) & TC_CLOUD_MASK;
    uint32_t f  = pos_q8 & 255u;
    int32_t a = tc_cloud_buf[ch][i0];
    int32_t b = tc_cloud_buf[ch][i1];
    return a + (((b - a) * (int32_t)f) >> 8);
}

static inline int32_t tc_ap_step(uint32_t line, int32_t x, int32_t coef_q15)
{
    uint32_t len = TC_AP_LEN[line];
    uint32_t rd = (tc_cl.diff_w[line] + TC_DIFF_N - len) & TC_DIFF_MASK;
    int32_t d = tc_diff_buf[line][rd];
    int32_t v = x + ((d * coef_q15) >> 15);
    v = tc_clamp16(v);
    tc_diff_buf[line][tc_cl.diff_w[line]] = (int16_t)v;
    tc_cl.diff_w[line] = (tc_cl.diff_w[line] + 1u) & TC_DIFF_MASK;
    return d - ((v * coef_q15) >> 15);
}

static void tc_cloud_init(void)
{
    memset(&tc_cl, 0, sizeof tc_cl);
    tc_cl.frz_gain_q15 = 32767;
    tc_cl.spd_q12 = 4096;
    tc_cl.rng = 0xC10D3001u;
}

static void tc_cloud_spawn_grain(const tc_c1_job_t *j, const tc_world_t *w, int32_t beat_lock)
{
    uint32_t k, pick = 0xFFu;
    for (k = 0; k < TC_NGRAINS; k++) {
        if (!tc_cl.g[k].active) {
            pick = k;
            break;
        }
    }
    if (pick == 0xFFu)
        pick = tc_cl_rng() % TC_NGRAINS;

    tc_grain_t *g = &tc_cl.g[pick];
    uint32_t r = tc_cl_rng();
    uint32_t alive = j->alive;
    uint32_t cloud = j->cloud;

    /* Grain duration in 22.05 kHz samples */
    uint32_t dur;
    if (beat_lock && j->beat_samples >= 8000u) {
        /* 1/8 or 1/16 note locked to MPC clock at half-rate (22.05 kHz) */
        dur = (r & 1u) ? (j->beat_samples >> 2) : (j->beat_samples >> 3);
        if (dur < 1200u) dur = 1200u;
        if (dur > 18000u) dur = 18000u;
    } else {
        dur = ((uint32_t)w->grain_ms * 88u) + ((cloud * 56u)) + (r & 1023u);
        if (dur < 1400u) dur = 1400u;
        if (dur > 24000u) dur = 24000u;
    }

    /* Read offset behind write head (scattered by ALIVE & CLOUD) */
    uint32_t back = beat_lock
        ? ((j->beat_samples >> 2) * (1u + (r & 3u)))
        : (1000u + (cloud * 180u) + ((r >> 4) % (8000u + alive * 220u)));
    if (back > 58000u) back = 58000u;
    uint32_t start = (tc_cl.wr + TC_CLOUD_N - back) & TC_CLOUD_MASK;

    int32_t inc = 256; /* 1.0x */
    uint8_t tag = 0;

    /* Shimmer: octave (+2.0x) and fifth (+1.5x) grains, boosted by aftertouch */
    uint32_t shm_chance = j->shimmer ? 55u : (uint32_t)(j->at_q15 >> 10);
    if ((r & 127u) < shm_chance) {
        inc = ((r >> 8) & 1u) ? 512 : 384; /* +12 or +7 semitones */
        tag = 2;
    }

    /* Micro-pitch organic drift from ALIVE */
    int32_t jit = (((int32_t)((r >> 12) & 255u) - 128) * (int32_t)alive) >> 10;
    inc += jit;

    /* Reverse mode (or partial reverse in MICRO MOSAIC) */
    if (j->reverse || (w->mosaic && ((r >> 20) & 3u) == 0u)) {
        inc = -inc;
        if (tag == 0u) tag = 1;
    }
    if (j->freeze)
        tag = 3;

    g->active = 1;
    g->tag = tag;
    g->pos_q8 = start << 8;
    g->inc_q8 = inc;
    g->env_ph16 = 0;
    g->env_inc16 = 65536u / dur;
    if (g->env_inc16 == 0u) g->env_inc16 = 1u;
    uint32_t pan = 48u + ((r >> 16) % 160u);
    g->pan_l = (uint8_t)pan;
    g->pan_r = (uint8_t)(255u - pan);
    g->vis_x = (uint8_t)(8u + (pan * 204u) / 255u);
    g->vis_y = (uint8_t)(6u + ((start * 46u) >> 16));
}

/* Dedicated Core 1 DSP job (16 stereo samples @ 22.05 kHz -> 32 @ 44.1 kHz) */
static void tc_cloud_job(uint32_t unused)
{
    (void)unused;
    const tc_c1_job_t *j = &tc_c1_job;
    const tc_world_t *w = &TC_WORLDS[j->world % TC_NWORLDS];
    uint32_t i, k;

    /* Smooth Tape Stop motor inertia */
    int32_t spd_tgt = j->tape_stop ? 0 : 4096;
    if (tc_cl.spd_q12 > spd_tgt) {
        tc_cl.spd_q12 -= 10; /* ~380 ms spin-down */
        if (tc_cl.spd_q12 < 0) tc_cl.spd_q12 = 0;
    } else if (tc_cl.spd_q12 < spd_tgt) {
        tc_cl.spd_q12 += 16; /* ~220 ms spin-up */
        if (tc_cl.spd_q12 > 4096) tc_cl.spd_q12 = 4096;
    }
    tc_tape_speed_q12 = (int16_t)tc_cl.spd_q12;

    /* Smooth Freeze write-gate */
    int32_t frz_tgt = j->freeze ? 0 : 32767;
    tc_cl.frz_gain_q15 += (frz_tgt - tc_cl.frz_gain_q15) >> 4;

    /* Feedback gain (safe soft-limited ceiling against runaway) */
    int32_t fb_g = ((int32_t)w->fb_base * 160) + ((int32_t)j->cloud * 64);
    if (j->freeze) fb_g = 28000;
    if (fb_g > 28600) fb_g = 28600;

    /* Spawn interval */
    uint32_t spawn_int = 1100u + (127u - j->cloud) * 14u;
    if (w->mosaic && (j->subdiv_trig & 6u)) {
        tc_cloud_spawn_grain(j, w, 1);
    }

    int32_t lp_coef = 3000 + ((int32_t)j->color * 190);
    if (lp_coef > 27000) lp_coef = 27000;

    for (i = 0; i < (TC_CTL / 2u); i++) {
        /* 2x downsample dry_prev -> 22.05 kHz */
        int32_t dl = ((int32_t)tc_dry_prev[0][i * 2u] + (int32_t)tc_dry_prev[0][i * 2u + 1u]) >> 1;
        int32_t dr = ((int32_t)tc_dry_prev[1][i * 2u] + (int32_t)tc_dry_prev[1][i * 2u + 1u]) >> 1;

        /* Write to ring buffer (frozen smoothly when Freeze is on) */
        if (tc_cl.spd_q12 > 64) {
            int32_t wl = ((dl + ((tc_cl.fb_l * fb_g) >> 15)) * tc_cl.frz_gain_q15) >> 15;
            int32_t wr = ((dr + ((tc_cl.fb_r * fb_g) >> 15)) * tc_cl.frz_gain_q15) >> 15;
            tc_cloud_buf[0][tc_cl.wr] = (int16_t)tc_clamp16(wl);
            tc_cloud_buf[1][tc_cl.wr] = (int16_t)tc_clamp16(wr);
            tc_cl.wr = (tc_cl.wr + 1u) & TC_CLOUD_MASK;
        }

        /* Organic grain spawn timer */
        if (!w->mosaic && ++tc_cl.spawn_cnt >= spawn_int) {
            tc_cl.spawn_cnt = 0;
            tc_cloud_spawn_grain(j, w, 0);
        }

        /* Sum all active Hann-windowed stereo grains */
        int32_t gl = 0, gr = 0;
        for (k = 0; k < TC_NGRAINS; k++) {
            tc_grain_t *g = &tc_cl.g[k];
            if (!g->active) {
                tc_grain_vis[k].amp = 0;
                continue;
            }
            int32_t env = tc_hann_at(g->env_ph16);
            int32_t sl = tc_cloud_read_lin(0, g->pos_q8);
            int32_t sr = tc_cloud_read_lin(1, g->pos_q8);
            sl = (sl * env) >> 15;
            sr = (sr * env) >> 15;
            gl += (sl * (int32_t)g->pan_l) >> 9;
            gr += (sr * (int32_t)g->pan_r) >> 9;

            /* Advance grain read head scaled by tape stop inertia */
            int32_t step = (g->inc_q8 * tc_cl.spd_q12) >> 12;
            g->pos_q8 = (uint32_t)((int32_t)g->pos_q8 + step) & ((TC_CLOUD_N << 8) - 1u);
            g->env_ph16 += g->env_inc16;
            if (g->env_ph16 >= 65536u) {
                g->active = 0;
                tc_grain_vis[k].amp = 0;
            } else {
                tc_grain_vis[k].x = g->vis_x;
                tc_grain_vis[k].y = g->vis_y;
                tc_grain_vis[k].amp = (uint8_t)(env >> 8);
                tc_grain_vis[k].tag = g->tag;
            }
        }

        /* Soft-limit grain sum before diffusion */
        gl = tc_clamp16(gl);
        gr = tc_clamp16(gr);

        /* 4-line stereo allpass diffusor (silky Clouds/Microcosm wash) */
        int32_t dcoef = 18000 + ((int32_t)j->cloud * 50);
        if (dcoef > 23500) dcoef = 23500;
        int32_t wl = tc_ap_step(0, gl + ((tc_cl.fb_r * 3500) >> 15), dcoef);
        wl = tc_ap_step(1, wl, dcoef - 1200);
        int32_t wr = tc_ap_step(2, gr + ((tc_cl.fb_l * 3500) >> 15), dcoef);
        wr = tc_ap_step(3, wr, dcoef - 1200);

        /* Warm 1-pole LP damping */
        tc_cl.lp_l += ((wl - tc_cl.lp_l) * lp_coef) >> 15;
        tc_cl.lp_r += ((wr - tc_cl.lp_r) * lp_coef) >> 15;
        tc_cl.fb_l = tc_softclip(tc_cl.lp_l >> 1);
        tc_cl.fb_r = tc_softclip(tc_cl.lp_r >> 1);

        /* Linear 2x upsample back to 44.1 kHz */
        int32_t ol = tc_clamp16(tc_cl.lp_l);
        int32_t or_ = tc_clamp16(tc_cl.lp_r);
        tc_wet_out[0][i * 2u]      = (int16_t)((tc_cl.prev_up_l + ol) >> 1);
        tc_wet_out[1][i * 2u]      = (int16_t)((tc_cl.prev_up_r + or_) >> 1);
        tc_wet_out[0][i * 2u + 1u] = (int16_t)ol;
        tc_wet_out[1][i * 2u + 1u] = (int16_t)or_;
        tc_cl.prev_up_l = (int16_t)ol;
        tc_cl.prev_up_r = (int16_t)or_;
    }

    /* MPC Quarter-Note Sidechain Pump (K4 = PUMP) locked to tc_clock.phase_q16 */
    if (j->pump == 0u) {
        tc_pump_gain_q15 = 32767;
    } else {
        /* Fast 6% dip at beat start, smooth linear/quadratic recovery to 1.0 */
        uint32_t ph = j->phase_q16 & 65535u;
        uint32_t env;
        if (ph < 3072u) {
            env = 65535u - ((ph * 65535u) / 3072u); /* rapid duck down */
        } else {
            uint32_t u = (ph - 3072u) >> 8; /* 0..244 */
            if (u > 255u) u = 255u;
            uint32_t r = 255u - u;
            env = (r * r); /* smooth convex recovery 0..65025 */
        }
        int32_t depth = ((int32_t)j->pump * 240); /* up to ~93% duck */
        int32_t duck = ((int32_t)(env >> 1) * depth) >> 15;
        int32_t g = 32767 - duck;
        if (g < 1800) g = 1800;
        tc_pump_gain_q15 = (int16_t)g;
    }
}
