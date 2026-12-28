/* SPDX-License-Identifier: GPL-3.0-only
 * TinyOS 3.1 — Core 1 Dedicated Stereo Granular Cloud + 22.05 kHz FDN Studio Hall
 * .pool usage: 262,144 B (3s Cloud) + 2,048 B (Pre-AP) + 24,576 B (4-Line FDN) = 288,768 B
 *              + 30,720 B (gfx canvas) = 319,488 / 344,064 B (24,576 B free!).
 * Hot DSP inner loop lives in .rhot.tc (RAMTEXT, zero XIP calls, zero divides). */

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
    0x54433331u, 3u, 1u, 0u
};

static int16_t tc_cloud_buf[2][TC_CLOUD_N] __attribute__((section(".pool"))); /* 262,144 B */
static int16_t tc_preap_buf[2][TC_PREAP_N] __attribute__((section(".pool"))); /*   2,048 B */
static int16_t tc_fdn_buf[4][TC_FDN_N]     __attribute__((section(".pool"))); /*  24,576 B */

static const uint16_t TC_PREAP_LEN[2] = {149u, 211u};
static const uint16_t TC_FDN_LEN[4]   = {1697u, 2027u, 2389u, 2803u};

typedef struct {
    uint8_t  active;
    uint8_t  tag;        /* 0=norm, 1=rev, 2=shm, 3=frz */
    uint8_t  pan_l;
    uint8_t  pan_r;
    uint32_t pos_q8;
    int32_t  inc_q8;
    uint32_t env_ph16;
    uint32_t env_inc16;
    uint8_t  vis_x;
    uint8_t  vis_y;
} tc_grain_t;

static struct {
    uint32_t wr;
    uint32_t pre_w[2];
    uint32_t fdn_w[4];
    int32_t  fdn_lp[4];
    uint32_t mod_ph;
    uint32_t ch_ph;
    int32_t  fb_l, fb_r;
    int32_t  dly_lp_l, dly_lp_r;
    uint32_t dly_cur_l_q8, dly_cur_r_q8;
    int16_t  prev_up_l, prev_up_r;
    int32_t  frz_gain_q15;
    int32_t  spd_q12;
    uint32_t spawn_cnt;
    uint32_t rng;
    uint32_t dust_rng;
    int32_t  dust_env;
    int32_t  dust_lp;
    int32_t  dust_hp;
    int32_t  dust_prev;
    int32_t  dust_pop;
    /* Blooper Stereo Tape Looper state (reuses tc_cloud_buf, 0 B extra .pool!) */
    uint8_t  mode_cur;        /* 0=CLOUD, 1=TAPE */
    uint8_t  tp_state;        /* 0=EMPTY, 1=ARM_REC, 2=REC, 3=PLAY, 4=DUB */
    uint8_t  tp_target_mode;  /* pending mode switch during fade */
    uint8_t  tp_switching;    /* 1 while 16 ms fade-out/in runs */
    uint32_t tp_len;          /* recorded frames @ 22.05 kHz (<= 65500) */
    uint32_t tp_rec_pos;      /* write cursor during REC */
    uint32_t tp_quant_len;    /* 0=free, else bar-quantized target frames */
    uint32_t tp_pos_q8;       /* Q8 playhead inside [0, tp_len << 8) */
    uint32_t tp_wob_ph;       /* wow/flutter triangle LFO phase */
    int32_t  tp_spd_q12;      /* smoothed signed read speed (4096 = 1.0x) */
    int32_t  tp_xfade_q15;    /* 0..32767 click-free mode crossfade */
    int32_t  tp_lp_l;         /* warm tape LPF state */
    int32_t  tp_lp_r;
    tc_grain_t g[TC_NGRAINS];
} tc_cl;

static inline uint32_t tc_cl_rng(void)
{
    tc_cl.rng ^= tc_cl.rng << 13;
    tc_cl.rng ^= tc_cl.rng >> 17;
    tc_cl.rng ^= tc_cl.rng << 5;
    return tc_cl.rng;
}

static void tc_cloud_init(void)
{
    memset(&tc_cl, 0, sizeof tc_cl);
    tc_cl.frz_gain_q15 = 32767;
    tc_cl.spd_q12 = 4096;
    tc_cl.rng = 0xC10D3100u;
    tc_cl.dust_rng = 0xD0573401u;
    tc_cl.dly_cur_l_q8 = 4096u << 8;
    tc_cl.dly_cur_r_q8 = 4096u << 8;
    tc_cl.tp_xfade_q15 = 32767;
    tc_cl.tp_spd_q12 = 4096;
    tc_tape_vis.state = 0;
    tc_tape_vis.mode = 0;
    tc_tape_vis.head_q12 = 0;
}

/* Click-free 128-frame (~6 ms) seam crossfade at loop boundaries (safe for FWD/REV/0.5x/2x!) */
static void tc_tape_apply_seam(uint32_t len)
{
    uint32_t i, fade = (len > 512u) ? 128u : (len >> 2);
    if (fade < 8u) return;
    for (i = 0; i < fade; i++) {
        int32_t g_in  = (int32_t)((i * 32767u) / fade);
        int32_t g_out = 32767 - g_in;
        uint32_t tail = len - fade + i;
        tc_cloud_buf[0][i] = (int16_t)((tc_cloud_buf[0][i] * g_in) >> 15);
        tc_cloud_buf[1][i] = (int16_t)((tc_cloud_buf[1][i] * g_in) >> 15);
        tc_cloud_buf[0][tail] = (int16_t)((tc_cloud_buf[0][tail] * g_out) >> 15);
        tc_cloud_buf[1][tail] = (int16_t)((tc_cloud_buf[1][tail] * g_out) >> 15);
    }
}

static void tc_tape_clear_state(void)
{
    tc_cl.tp_state = 0;
    tc_cl.tp_len = 0;
    tc_cl.tp_rec_pos = 0;
    tc_cl.tp_quant_len = 0;
    tc_cl.tp_pos_q8 = 0;
    tc_cl.tp_lp_l = 0;
    tc_cl.tp_lp_r = 0;
}

static void tc_cloud_spawn_grain(const tc_c1_job_t *j, const tc_world_t *w, int32_t beat_lock)
{
    uint32_t k, pick = 0xFFu;
    for (k = 0; k < TC_NGRAINS; k++) {
        if (!tc_cl.g[k].active) { pick = k; break; }
    }
    if (pick == 0xFFu)
        pick = tc_cl_rng() & (TC_NGRAINS - 1u);

    tc_grain_t *g = &tc_cl.g[pick];
    uint32_t r = tc_cl_rng();
    uint32_t alive = j->alive;
    uint32_t cloud = j->cloud;

    uint32_t dur;
    if (beat_lock && j->beat_samples >= 8000u) {
        dur = (r & 1u) ? (j->beat_samples >> 2) : (j->beat_samples >> 3);
        if (dur < 1200u) dur = 1200u;
        if (dur > 18000u) dur = 18000u;
    } else {
        dur = ((uint32_t)w->grain_ms * 88u) + (cloud * 56u) + (r & 1023u);
        if (dur < 1400u) dur = 1400u;
        if (dur > 24000u) dur = 24000u;
    }

    uint32_t back;
    if (j->freeze) {
        /* Strictly sample the loudest ~0.8 s window right behind frozen wr */
        back = 800u + (r % 18000u);
    } else {
        back = beat_lock
            ? ((j->beat_samples >> 2) * (1u + (r & 3u)))
            : (1000u + (cloud * 180u) + ((r >> 4) % (8000u + alive * 220u)));
        if (back > 58000u) back = 58000u;
    }
    uint32_t start = (tc_cl.wr + TC_CLOUD_N - back) & TC_CLOUD_MASK;

    int32_t inc = 256;
    uint8_t tag = 0;

    /* Shimmer: octave (+2.0x) and fifth (+1.5x), boosted by aftertouch & build */
    uint32_t shm_chance = (uint32_t)(j->shimmer ? 54 : 0) + (uint32_t)(j->at_q15 >> 10) + (uint32_t)(j->build_q15 >> 10);
    if ((r & 127u) < shm_chance) {
        inc = ((r >> 8) & 1u) ? 512 : 384;
        tag = 2;
    }

    int32_t jit = (((int32_t)((r >> 12) & 255u) - 128) * (int32_t)alive) >> 10;
    inc += jit;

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
    uint32_t pan = 40u + ((r >> 16) % 176u);
    g->pan_l = (uint8_t)pan;
    g->pan_r = (uint8_t)(255u - pan);
    g->vis_x = (uint8_t)(12u + ((pan * 196u) >> 8));
    g->vis_y = (uint8_t)(8u + ((start * 80u) >> 16));
}

typedef struct {
    int32_t fb_cloud;
    int32_t cloud_mix;
    int32_t fb_fdn;
    int32_t hall_mix;
    int32_t lp_coef;
    int32_t dust_gain;
    int32_t chorus_mix;
    uint32_t dly_tap_l;
    uint32_t dly_tap_r;
    int32_t dly_mix;
    int32_t dly_fb;
    uint8_t dly_ping;
    uint8_t tape_mode;      /* 0=CLOUD, 1=TAPE */
    uint8_t tape_dub_keep;  /* Frippertronics feedback 0..127 */
    uint8_t tape_wob;       /* K2 ALIVE wow/flutter 0..127 */
    int32_t tape_spd_tgt;   /* signed Q12 target speed */
    uint8_t bar_start;
    const uint16_t *hann;   /* NULL if !cr_res_ok */
    const uint16_t *pre_len;
    const uint16_t *fdn_len;
} tc_cl_blk_t;

TC_AI int32_t tc_fdn_wrap_rd(uint32_t wr, uint32_t len, uint32_t max_len)
{
    int32_t rd = (int32_t)wr - (int32_t)len;
    if (rd < 0) rd += (int32_t)max_len;
    if (rd >= (int32_t)max_len) rd -= (int32_t)max_len;
    return rd;
}

/* HOT RAMTEXT CLOUD + 4-LINE HADAMARD FDN STUDIO HALL: ZERO XIP calls, ZERO divides! */
static TC_HOT_TC void tc_cloud_dsp_hot(const tc_cl_blk_t *p)
{
    uint32_t i, k;
    int32_t fb_c = p->fb_cloud;
    int32_t c_mix = p->cloud_mix;
    int32_t fb_h = p->fb_fdn;
    int32_t h_mix = p->hall_mix;
    int32_t lp_k = p->lp_coef;

    for (i = 0; i < (TC_CTL / 2u); i++) {
        int32_t dl = ((int32_t)tc_dry_prev[0][i * 2u] + (int32_t)tc_dry_prev[0][i * 2u + 1u]) >> 1;
        int32_t dr = ((int32_t)tc_dry_prev[1][i * 2u] + (int32_t)tc_dry_prev[1][i * 2u + 1u]) >> 1;

        /* Analog linear-interpolated stereo delay taps on tc_cloud_buf (0 B extra .pool!) */
        int32_t dly_in_l = 0, dly_in_r = 0;
        if (!p->tape_mode && p->dly_mix > 0) {
            uint32_t tl_q8 = p->dly_tap_l << 8;
            uint32_t tr_q8 = p->dly_tap_r << 8;
            int32_t dl_s = ((int32_t)tl_q8 - (int32_t)tc_cl.dly_cur_l_q8) >> 5;
            int32_t dr_s = ((int32_t)tr_q8 - (int32_t)tc_cl.dly_cur_r_q8) >> 5;
            tc_cl.dly_cur_l_q8 = (uint32_t)((int32_t)tc_cl.dly_cur_l_q8 + dl_s);
            tc_cl.dly_cur_r_q8 = (uint32_t)((int32_t)tc_cl.dly_cur_r_q8 + dr_s);

            uint32_t l_pos = (tc_cl.wr << 8) + (TC_CLOUD_N << 8) - tc_cl.dly_cur_l_q8;
            uint32_t r_pos = (tc_cl.wr << 8) + (TC_CLOUD_N << 8) - tc_cl.dly_cur_r_q8;
            uint32_t li0 = (l_pos >> 8) & TC_CLOUD_MASK;
            uint32_t li1 = (li0 + 1u) & TC_CLOUD_MASK;
            int32_t  lf  = (int32_t)(l_pos & 255u);
            int32_t  la0 = tc_cloud_buf[0][li0];
            int32_t  dt_l = la0 + (((tc_cloud_buf[0][li1] - la0) * lf) >> 8);

            uint32_t ri0 = (r_pos >> 8) & TC_CLOUD_MASK;
            uint32_t ri1 = (ri0 + 1u) & TC_CLOUD_MASK;
            int32_t  rf  = (int32_t)(r_pos & 255u);
            const int16_t *rbuf = p->dly_ping ? tc_cloud_buf[0] : tc_cloud_buf[1];
            int32_t  ra0 = rbuf[ri0];
            int32_t  dt_r = ra0 + (((rbuf[ri1] - ra0) * rf) >> 8);

            tc_cl.dly_lp_l += ((dt_l - tc_cl.dly_lp_l) * 11000) >> 15;
            tc_cl.dly_lp_r += ((dt_r - tc_cl.dly_lp_r) * 11000) >> 15;
            dly_in_l = tc_cl.dly_lp_l;
            dly_in_r = tc_cl.dly_lp_r;
        }

        int32_t gl = 0, gr = 0;
        if (p->tape_mode) {
            /* Dual-Mode Space Engine: Blooper Stereo Tape Looper (0 B extra .pool, ZERO divides!) */
            if (tc_cl.tp_state == 1u && p->bar_start) {
                tc_cl.tp_state = 2u;
                tc_cl.tp_rec_pos = 0;
            }
            if (tc_cl.tp_state == 2u) {
                /* REC: capture dry input directly into tc_cloud_buf @ 22.05 kHz */
                if (tc_cl.tp_rec_pos < 65500u) {
                    tc_cloud_buf[0][tc_cl.tp_rec_pos] = (int16_t)tc_clamp16(dl);
                    tc_cloud_buf[1][tc_cl.tp_rec_pos] = (int16_t)tc_clamp16(dr);
                    tc_cl.tp_rec_pos++;
                }
                if ((tc_cl.tp_quant_len > 0u && tc_cl.tp_rec_pos >= tc_cl.tp_quant_len) ||
                    tc_cl.tp_rec_pos >= 65500u) {
                    tc_cl.tp_len = tc_cl.tp_rec_pos;
                    tc_cl.tp_pos_q8 = 0;
                    tc_cl.tp_state = 3u;
                }
            } else if ((tc_cl.tp_state == 3u || tc_cl.tp_state == 4u) && tc_cl.tp_len >= 128u) {
                /* PLAY / DUB: smooth signed speed glide + K2 wow/flutter + Tape Brake */
                int32_t tgt = (p->tape_spd_tgt * tc_cl.spd_q12) >> 12;
                int32_t diff = tgt - tc_cl.tp_spd_q12;
                tc_cl.tp_spd_q12 += (diff >> 5);
                if (diff > -32 && diff < 32) tc_cl.tp_spd_q12 = tgt;

                tc_cl.tp_wob_ph += 11000u + ((uint32_t)p->tape_wob << 7);
                uint32_t wt = (tc_cl.tp_wob_ph >> 16) & 255u;
                int32_t wtri = (int32_t)(wt < 128u ? wt : 255u - wt) - 64;
                int32_t wob_mod = (wtri * (int32_t)p->tape_wob) >> 10; /* gentle +/-0.6% */
                int32_t step_q8 = (tc_cl.tp_spd_q12 >> 4) + ((tc_cl.tp_spd_q12 * wob_mod) >> 16);

                uint32_t i0 = tc_cl.tp_pos_q8 >> 8;
                if (i0 >= tc_cl.tp_len) i0 = 0;
                uint32_t i1 = i0 + 1u;
                if (i1 >= tc_cl.tp_len) i1 = 0;
                int32_t fr = (int32_t)(tc_cl.tp_pos_q8 & 255u);
                int32_t a0 = tc_cloud_buf[0][i0];
                int32_t a1 = tc_cloud_buf[1][i0];
                int32_t sl = a0 + (((tc_cloud_buf[0][i1] - a0) * fr) >> 8);
                int32_t sr = a1 + (((tc_cloud_buf[1][i1] - a1) * fr) >> 8);

                /* Warm tape saturation scaled gently by K2 ALIVE */
                if (p->tape_wob > 8u) {
                    int32_t drg = 16384 + ((int32_t)p->tape_wob * 56);
                    sl = tc_softclip((sl * drg) >> 15);
                    sr = tc_softclip((sr * drg) >> 15);
                }

                /* Frippertronics overdub decay (K3 CLOUD sets how long old layers last) */
                if (tc_cl.tp_state == 4u) {
                    int32_t keep = 18000 + ((int32_t)p->tape_dub_keep * 105);
                    if (keep > 31500) keep = 31500;
                    int32_t nl = ((a0 * keep) >> 15) + dl;
                    int32_t nr = ((a1 * keep) >> 15) + dr;
                    tc_cl.tp_lp_l += ((nl - tc_cl.tp_lp_l) * 18000) >> 15;
                    tc_cl.tp_lp_r += ((nr - tc_cl.tp_lp_r) * 18000) >> 15;
                    tc_cloud_buf[0][i0] = (int16_t)tc_softclip(tc_cl.tp_lp_l);
                    tc_cloud_buf[1][i0] = (int16_t)tc_softclip(tc_cl.tp_lp_r);
                }

                gl = (sl * c_mix) >> 15;
                gr = (sr * c_mix) >> 15;

                int32_t len_q8 = (int32_t)(tc_cl.tp_len << 8);
                int32_t np = (int32_t)tc_cl.tp_pos_q8 + step_q8;
                if (np >= len_q8) np -= len_q8;
                if (np >= len_q8) np = 0;
                if (np < 0) np += len_q8;
                if (np < 0) np = len_q8 - 1;
                tc_cl.tp_pos_q8 = (uint32_t)np;
            }
        } else {
            /* Stop advancing & overwriting ring buffer once FREEZE write-gate settles! */
            if (tc_cl.spd_q12 > 64 && tc_cl.frz_gain_q15 > 64) {
                int32_t dfb_l = tc_softclip(p->dly_ping ? ((dly_in_r * p->dly_fb) >> 15) : ((dly_in_l * p->dly_fb) >> 15));
                int32_t dfb_r = tc_softclip(p->dly_ping ? ((dly_in_l * p->dly_fb) >> 15) : ((dly_in_r * p->dly_fb) >> 15));
                int32_t wl = ((dl + ((tc_cl.fb_l * fb_c) >> 15) + dfb_l) * tc_cl.frz_gain_q15) >> 15;
                int32_t wr = ((dr + ((tc_cl.fb_r * fb_c) >> 15) + dfb_r) * tc_cl.frz_gain_q15) >> 15;
                tc_cloud_buf[0][tc_cl.wr] = (int16_t)tc_clamp16(wl);
                tc_cloud_buf[1][tc_cl.wr] = (int16_t)tc_clamp16(wr);
                tc_cl.wr = (tc_cl.wr + 1u) & TC_CLOUD_MASK;
            }

            /* Sum 8 Hann-windowed stereo grains */
            for (k = 0; k < TC_NGRAINS; k++) {
                tc_grain_t *g = &tc_cl.g[k];
                if (!g->active) {
                    tc_grain_vis[k].amp = 0;
                    continue;
                }
                int32_t env;
                if (p->hann) {
                    env = (int32_t)p->hann[(g->env_ph16 >> 8) & 255u];
                } else {
                    uint32_t t = g->env_ph16 & 65535u;
                    env = (int32_t)(t < 32768u ? t : 65535u - t);
                }
                uint32_t i0 = (g->pos_q8 >> 8) & TC_CLOUD_MASK;
                uint32_t i1 = (i0 + 1u) & TC_CLOUD_MASK;
                int32_t f = (int32_t)(g->pos_q8 & 255u);
                int32_t a0 = tc_cloud_buf[0][i0];
                int32_t a1 = tc_cloud_buf[1][i0];
                int32_t sl = a0 + (((tc_cloud_buf[0][i1] - a0) * f) >> 8);
                int32_t sr = a1 + (((tc_cloud_buf[1][i1] - a1) * f) >> 8);
                sl = (sl * env) >> 15;
                sr = (sr * env) >> 15;
                gl += (sl * (int32_t)g->pan_l) >> 9;
                gr += (sr * (int32_t)g->pan_r) >> 9;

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

            /* Gate/scale granular cloud strictly by cloud_mix (CLOUD=0% -> pure 0!) */
            if (c_mix == 0) {
                gl = 0;
                gr = 0;
            } else {
                gl = (gl * c_mix) >> 15;
                gr = (gr * c_mix) >> 15;
                if (tc_cl.frz_gain_q15 <= 64) {
                    /* Gentle RMS stabilizer so frozen clouds float steadily around -26..-20 dB */
                    gl = tc_softclip((gl * 3) >> 1);
                    gr = tc_softclip((gr * 3) >> 1);
                }
            }
        }

        /* 2 input pre-diffuser allpasses (silky onset into FDN Hall) */
        int32_t il = tc_clamp16(gl + (dl >> 1));
        int32_t ir = tc_clamp16(gr + (dr >> 1));
        {
            uint32_t r0 = (tc_cl.pre_w[0] + TC_PREAP_N - p->pre_len[0]) & TC_PREAP_MASK;
            int32_t d0 = tc_preap_buf[0][r0];
            int32_t v0 = tc_clamp16(il + ((d0 * 18000) >> 15));
            tc_preap_buf[0][tc_cl.pre_w[0]] = (int16_t)v0;
            tc_cl.pre_w[0] = (tc_cl.pre_w[0] + 1u) & TC_PREAP_MASK;
            il = d0 - ((v0 * 18000) >> 15);

            uint32_t r1 = (tc_cl.pre_w[1] + TC_PREAP_N - p->pre_len[1]) & TC_PREAP_MASK;
            int32_t d1 = tc_preap_buf[1][r1];
            int32_t v1 = tc_clamp16(ir + ((d1 * 18000) >> 15));
            tc_preap_buf[1][tc_cl.pre_w[1]] = (int16_t)v1;
            tc_cl.pre_w[1] = (tc_cl.pre_w[1] + 1u) & TC_PREAP_MASK;
            ir = d1 - ((v1 * 18000) >> 15);
        }

        /* Gentle triangle LFO modulation on FDN lines 2 & 3 (+/-4 samples) */
        tc_cl.mod_ph += 19000u;
        uint32_t tri = (tc_cl.mod_ph >> 20) & 15u;
        int32_t mod_d = (int32_t)(tri < 8u ? tri : 15u - tri) - 4;

        /* 4-Line Stereo Hadamard FDN Studio Hall @ 22.05 kHz */
        int32_t fd[4];
        fd[0] = tc_fdn_buf[0][tc_fdn_wrap_rd(tc_cl.fdn_w[0], p->fdn_len[0], TC_FDN_N)];
        fd[1] = tc_fdn_buf[1][tc_fdn_wrap_rd(tc_cl.fdn_w[1], p->fdn_len[1], TC_FDN_N)];
        fd[2] = tc_fdn_buf[2][tc_fdn_wrap_rd(tc_cl.fdn_w[2], (uint32_t)((int32_t)p->fdn_len[2] + mod_d), TC_FDN_N)];
        fd[3] = tc_fdn_buf[3][tc_fdn_wrap_rd(tc_cl.fdn_w[3], (uint32_t)((int32_t)p->fdn_len[3] - mod_d), TC_FDN_N)];

        /* 4x4 Hadamard orthogonal mixing (norm = /2) */
        int32_t a = fd[0] + fd[1];
        int32_t b = fd[0] - fd[1];
        int32_t c = fd[2] + fd[3];
        int32_t d = fd[2] - fd[3];
        int32_t m0 = (a + c) >> 1;
        int32_t m1 = (b + d) >> 1;
        int32_t m2 = (a - c) >> 1;
        int32_t m3 = (b - d) >> 1;

        /* Damping + safe feedback write */
        int32_t in_q = (il >> 1);
        int32_t in_r = (ir >> 1);
        int32_t raw[4];
        raw[0] = in_q + ((m0 * fb_h) >> 15);
        raw[1] = in_r + ((m1 * fb_h) >> 15);
        raw[2] = in_q + ((m2 * fb_h) >> 15);
        raw[3] = in_r + ((m3 * fb_h) >> 15);
        for (k = 0; k < 4u; k++) {
            tc_cl.fdn_lp[k] += ((raw[k] - tc_cl.fdn_lp[k]) * lp_k) >> 15;
            tc_fdn_buf[k][tc_cl.fdn_w[k]] = (int16_t)tc_clamp16(tc_cl.fdn_lp[k]);
            uint32_t nw = tc_cl.fdn_w[k] + 1u;
            tc_cl.fdn_w[k] = nw >= TC_FDN_N ? 0u : nw;
        }

        int32_t hl = (fd[0] + fd[2]) >> 1;
        int32_t hr = (fd[1] + fd[3]) >> 1;
        int32_t ol = tc_clamp16(gl + ((hl * h_mix) >> 15) + ((dly_in_l * p->dly_mix) >> 15));
        int32_t or_ = tc_clamp16(gr + ((hr * h_mix) >> 15) + ((dly_in_r * p->dly_mix) >> 15));

        /* Subtle stereo ensemble / chorus taps reusing existing Cloud ring (0 B extra .pool!) */
        tc_cl.ch_ph += 13500u;
        if (!p->tape_mode && p->chorus_mix > 0 && tc_cl.frz_gain_q15 > 4096) {
            uint32_t t0 = (tc_cl.ch_ph >> 20) & 255u;
            int32_t lfo_l = (int32_t)(t0 < 128u ? t0 : 255u - t0) - 64;
            uint32_t t1 = ((tc_cl.ch_ph >> 20) + 128u) & 255u;
            int32_t lfo_r = (int32_t)(t1 < 128u ? t1 : 255u - t1) - 64;
            uint32_t dl_tap = (uint32_t)(325 + lfo_l);
            uint32_t dr_tap = (uint32_t)(410 + lfo_r);
            int32_t cl_s = tc_cloud_buf[0][(tc_cl.wr + TC_CLOUD_N - dl_tap) & TC_CLOUD_MASK];
            int32_t cr_s = tc_cloud_buf[1][(tc_cl.wr + TC_CLOUD_N - dr_tap) & TC_CLOUD_MASK];
            int32_t cm = (p->chorus_mix * tc_cl.frz_gain_q15) >> 15;
            ol  = tc_clamp16(ol  + ((cl_s * cm) >> 15));
            or_ = tc_clamp16(or_ + ((cr_s * cm) >> 15));
        }

        /* Procedural breathing DUST (follows audio envelope; exact 0 in silence!) */
        {
            int32_t al = dl < 0 ? -dl : dl;
            int32_t ar = dr < 0 ? -dr : dr;
            int32_t bl = ol < 0 ? -ol : ol;
            int32_t br = or_ < 0 ? -or_ : or_;
            int32_t mag = al > ar ? al : ar;
            if (bl > mag) mag = bl;
            if (br > mag) mag = br;
            if (mag > tc_cl.dust_env) {
                tc_cl.dust_env += (mag - tc_cl.dust_env) >> 6;
            } else if (tc_cl.dust_env > 0) {
                int32_t dec = (tc_cl.dust_env >> 10) + 1;
                tc_cl.dust_env = tc_cl.dust_env > dec ? tc_cl.dust_env - dec : 0;
            }
            if (p->dust_gain > 0 && tc_cl.dust_env > 96) {
                int32_t dg = (tc_cl.dust_env - 96) << 3;
                if (dg > 32767) dg = 32767;
                uint32_t r = tc_cl.dust_rng;
                r ^= r << 13; r ^= r >> 17; r ^= r << 5;
                tc_cl.dust_rng = r;
                int32_t n = (int32_t)(r & 65535u) - 32768;
                tc_cl.dust_lp += ((n - tc_cl.dust_lp) * 14000) >> 15;
                tc_cl.dust_hp += ((tc_cl.dust_lp - tc_cl.dust_hp) * 2200) >> 15;
                int32_t air = tc_cl.dust_lp - tc_cl.dust_hp;
                if ((r & 0x3FFFu) == 0u)
                    tc_cl.dust_pop = ((r & 0x4000u) ? 1 : -1) * (1400 + (int32_t)((r >> 16) & 1023u));
                int32_t pop = tc_cl.dust_pop;
                tc_cl.dust_pop >>= 1;
                int32_t sc = (p->dust_gain * dg) >> 15;
                ol = tc_clamp16(ol + (((air + pop) * sc) >> 15));
                or_ = tc_clamp16(or_ + (((tc_cl.dust_prev - (air >> 2) - (pop >> 1)) * sc) >> 15));
                tc_cl.dust_prev = air;
            } else {
                tc_cl.dust_pop >>= 1;
            }
        }

        /* Apply 16 ms click-free crossfade during CLOUD <-> TAPE mode transitions */
        if (tc_cl.tp_xfade_q15 < 32767) {
            ol  = (ol * tc_cl.tp_xfade_q15) >> 15;
            or_ = (or_ * tc_cl.tp_xfade_q15) >> 15;
        }

        tc_cl.fb_l = p->tape_mode ? 0 : tc_softclip(ol >> 1);
        tc_cl.fb_r = p->tape_mode ? 0 : tc_softclip(or_ >> 1);

        /* Linear 2x upsample back to 44.1 kHz */
        tc_wet_out[0][i * 2u]      = (int16_t)((tc_cl.prev_up_l + ol) >> 1);
        tc_wet_out[1][i * 2u]      = (int16_t)((tc_cl.prev_up_r + or_) >> 1);
        tc_wet_out[0][i * 2u + 1u] = (int16_t)ol;
        tc_wet_out[1][i * 2u + 1u] = (int16_t)or_;
        tc_cl.prev_up_l = (int16_t)ol;
        tc_cl.prev_up_r = (int16_t)or_;
    }
}

/* Dedicated Core 1 DSP job */
static void tc_cloud_job(uint32_t unused)
{
    (void)unused;
#ifndef TC_HOST_AUDIT
    uint32_t _c1_t0 = fm1_ticks();
#endif
    const tc_c1_job_t *j = &tc_c1_job;
    const tc_world_t *w = &TC_WORLDS[j->world % TC_NWORLDS];

    /* Click-free 16 ms fade crossfade for CLOUD <-> TAPE mode switching */
    if (j->space_mode != tc_cl.mode_cur && !tc_cl.tp_switching) {
        tc_cl.tp_switching = 1;
        tc_cl.tp_target_mode = j->space_mode & 1u;
    }
    if (tc_cl.tp_switching) {
        if (tc_cl.tp_xfade_q15 > 1400) {
            tc_cl.tp_xfade_q15 -= 1400;
        } else {
            tc_cl.tp_xfade_q15 = 0;
            tc_cl.mode_cur = tc_cl.tp_target_mode;
            tc_cl.tp_switching = 0;
            tc_tape_clear_state();
            tc_cl.fb_l = tc_cl.fb_r = 0;
            tc_cl.dly_lp_l = tc_cl.dly_lp_r = 0;
            uint32_t gk;
            for (gk = 0; gk < TC_NGRAINS; gk++) tc_cl.g[gk].active = 0;
            memset(tc_cloud_buf, 0, sizeof(tc_cloud_buf[0][0]) * 256u);
        }
    } else if (tc_cl.tp_xfade_q15 < 32767) {
        tc_cl.tp_xfade_q15 += 1400;
        if (tc_cl.tp_xfade_q15 > 32767) tc_cl.tp_xfade_q15 = 32767;
    }

    /* Handle one-shot Tape commands (REC/PLAY/DUB/CLEAR) */
    uint8_t prev_tp_st = tc_cl.tp_state;
    if (j->tape_cmd == 2u) {
        tc_tape_clear_state();
    } else if (j->tape_cmd == 1u && tc_cl.mode_cur == 1u) {
        if (tc_cl.tp_state == 0u) {
            if (j->ext_playing || j->groove_playing) {
                uint32_t bar22 = j->beat_samples * 2u; /* 4 beats @ 44.1 kHz -> 22.05 kHz */
                if (bar22 > 65500u) bar22 >>= 1;       /* half-bar clamp at slow tempos */
                if (bar22 < 5512u)  bar22 = 22050u;
                tc_cl.tp_quant_len = bar22;
                tc_cl.tp_state = 1u; /* ARM_REC: starts on bar_start */
            } else {
                tc_cl.tp_quant_len = 0;
                tc_cl.tp_rec_pos = 0;
                tc_cl.tp_state = 2u; /* immediate free-running REC */
            }
        } else if (tc_cl.tp_state == 1u) {
            tc_cl.tp_state = 0u;
        } else if (tc_cl.tp_state == 2u) {
            if (tc_cl.tp_rec_pos >= 5512u) {
                tc_cl.tp_len = tc_cl.tp_rec_pos;
                tc_cl.tp_pos_q8 = 0;
                tc_cl.tp_state = 3u;
            }
        } else if (tc_cl.tp_state == 3u) {
            tc_cl.tp_state = 4u; /* PLAY -> DUB */
        } else {
            tc_cl.tp_state = 3u; /* DUB -> PLAY */
        }
    }

    /* Tape Stop motor inertia */
    int32_t spd_tgt = j->tape_stop ? 0 : 4096;
    if (tc_cl.spd_q12 > spd_tgt) {
        tc_cl.spd_q12 -= 10;
        if (tc_cl.spd_q12 < 0) tc_cl.spd_q12 = 0;
    } else if (tc_cl.spd_q12 < spd_tgt) {
        tc_cl.spd_q12 += 16;
        if (tc_cl.spd_q12 > 4096) tc_cl.spd_q12 = 4096;
    }
    tc_tape_speed_q12 = (int16_t)tc_cl.spd_q12;

    /* Smooth Freeze write-gate */
    int32_t frz_tgt = (tc_cl.mode_cur == 0u && j->freeze) ? 0 : 32767;
    tc_cl.frz_gain_q15 += (frz_tgt - tc_cl.frz_gain_q15) >> 4;

    /* Spawn organic or beat-synced grains only in CLOUD mode */
    if (tc_cl.mode_cur == 0u) {
        uint32_t spawn_int = j->freeze ? 680u : (1050u + (127u - j->cloud) * 14u);
        if (!j->freeze && w->mosaic && (j->subdiv_trig & 6u)) {
            tc_cloud_spawn_grain(j, w, 1);
        } else if (j->freeze || !w->mosaic) {
            tc_cl.spawn_cnt += (TC_CTL / 2u);
            if (tc_cl.spawn_cnt >= spawn_int) {
                tc_cl.spawn_cnt = 0;
                tc_cloud_spawn_grain(j, w, 0);
            }
        }
    }

    tc_cl_blk_t p;
    p.tape_mode = tc_cl.mode_cur;
    p.tape_dub_keep = j->cloud;
    p.tape_wob = j->alive;
    p.bar_start = j->bar_start;
    {
        int32_t ts = (j->tape_speed == 1u) ? 2048 : ((j->tape_speed == 2u) ? 8192 : 4096);
        if (j->tape_rev) ts = -ts;
        p.tape_spd_tgt = ts;
    }

    p.fb_cloud = ((int32_t)w->fb_base * 155) + ((int32_t)j->cloud * 60);
    if (j->freeze || tc_cl.mode_cur == 1u) p.fb_cloud = 0;
    if (p.fb_cloud > 28200) p.fb_cloud = 28200;

    if (tc_cl.mode_cur == 1u) {
        p.cloud_mix = (int32_t)j->cloud * 235;
        if (p.cloud_mix > 29000) p.cloud_mix = 29000;
    } else if (j->cloud == 0u && j->build_q15 < 256) {
        p.cloud_mix = 0;
    } else {
        p.cloud_mix = ((int32_t)j->cloud * 175) + (j->build_q15 >> 2);
        if (j->freeze && p.cloud_mix < 26000) p.cloud_mix = 26000;
        if (p.cloud_mix > 26000) p.cloud_mix = 26000;
    }

    /* Tempo-synced stereo delay taps (0 B extra .pool, disabled in TAPE mode to avoid overlap) */
    if (tc_cl.mode_cur == 1u || j->delay_mode == TC_DLY_OFF) {
        p.dly_tap_l = 1024u;
        p.dly_tap_r = 1024u;
        p.dly_mix = 0;
        p.dly_fb = 0;
        p.dly_ping = 0;
    } else {
        uint32_t b22 = j->beat_samples >> 1;
        if (b22 < 4000u) b22 = 4000u;
        if (b22 > 44000u) b22 = 44000u;
        if (j->delay_mode == TC_DLY_DOT8) {
            p.dly_tap_l = (b22 * 3u) >> 2;
            p.dly_tap_r = b22 >> 1;
            p.dly_ping = 0;
        } else if (j->delay_mode == TC_DLY_QTR) {
            p.dly_tap_l = b22;
            p.dly_tap_r = b22 + 220u;
            p.dly_ping = 0;
        } else {
            p.dly_tap_l = (b22 * 3u) >> 2;
            p.dly_tap_r = b22;
            p.dly_ping = 1;
        }
        if (p.dly_tap_l < 512u) p.dly_tap_l = 512u;
        if (p.dly_tap_l > 60000u) p.dly_tap_l = 60000u;
        if (p.dly_tap_r < 512u) p.dly_tap_r = 512u;
        if (p.dly_tap_r > 60000u) p.dly_tap_r = 60000u;
        p.dly_mix = 14000 + ((int32_t)j->alive * 32);
        if (p.dly_mix > 18000) p.dly_mix = 18000;
        p.dly_fb = j->freeze ? 0 : (14000 + ((int32_t)j->color * 24));
        if (p.dly_fb > 17500) p.dly_fb = 17500;
    }

    /* FDN feedback safely capped <= 28400 (plus subtle Build lift) */
    p.fb_fdn = 15500 + ((int32_t)j->hall * 96) + (j->build_q15 >> 4);
    if (j->freeze) p.fb_fdn += 2200;
    if (p.fb_fdn > 28400) p.fb_fdn = 28400;

    if (j->hall == 0u && j->build_q15 < 256) {
        p.hall_mix = 0;
    } else {
        p.hall_mix = ((int32_t)j->hall * 140) + (j->build_q15 >> 3);
        if (j->freeze && p.hall_mix < (j->hall > 40u ? 18500 : 12000))
            p.hall_mix = (j->hall > 40u ? 18500 : 12000);
        if (p.hall_mix > 22000) p.hall_mix = 22000;
    }

    p.lp_coef = 3200 + ((int32_t)j->color * 185);
    if (p.lp_coef > 27000) p.lp_coef = 27000;
    if (j->dust == 0u || (j->cloud == 0u && j->hall == 0u && j->build_q15 < 256)) {
        p.dust_gain = 0;
    } else {
        int32_t dgn = ((int32_t)j->dust * 18) + ((int32_t)j->alive * 3);
        p.dust_gain = dgn > 2600 ? 2600 : dgn;
    }
    if (j->chorus == 0u || (j->cloud == 0u && j->hall == 0u && j->build_q15 < 256)) {
        p.chorus_mix = 0;
    } else {
        int32_t cm = ((int32_t)j->chorus * 110) + ((int32_t)j->alive * 24);
        p.chorus_mix = cm > 15000 ? 15000 : cm;
    }
    p.hann = cr_res_ok ? TC_HANN : 0;
    p.pre_len = TC_PREAP_LEN;
    p.fdn_len = TC_FDN_LEN;

    FM1_FAR(tc_cloud_dsp_hot)(&p);

    /* Apply 8 ms seam crossfade immediately after REC -> PLAY finishes */
    if (prev_tp_st == 2u && tc_cl.tp_state == 3u && tc_cl.tp_len >= 128u)
        tc_tape_apply_seam(tc_cl.tp_len);

    tc_tape_vis.mode = tc_cl.mode_cur;
    tc_tape_vis.state = tc_cl.tp_state;
    tc_tape_vis.speed = j->tape_speed;
    tc_tape_vis.rev = j->tape_rev;
    if (tc_cl.tp_len >= 128u && tc_cl.tp_state >= 3u)
        tc_tape_vis.head_q12 = (uint16_t)(((tc_cl.tp_pos_q8 >> 8) * 4096u) / tc_cl.tp_len);
    else
        tc_tape_vis.head_q12 = 0;

    /* MPC Quarter-Note Sidechain Pump (K4 = PUMP) */
    if (j->pump == 0u) {
        tc_pump_gain_q15 = 32767;
    } else {
        uint32_t ph = j->phase_q16 & 65535u;
        uint32_t env;
        if (ph < 3072u) {
            env = 65535u - ((ph * 65535u) / 3072u);
        } else {
            uint32_t u = (ph - 3072u) >> 8;
            if (u > 255u) u = 255u;
            uint32_t r = 255u - u;
            env = r * r;
        }
        int32_t depth = (int32_t)j->pump * 240;
        int32_t duck = ((int32_t)(env >> 1) * depth) >> 15;
        int32_t g = 32767 - duck;
        if (g < 1800) g = 1800;
        tc_pump_gain_q15 = (int16_t)g;
    }
#ifndef TC_HOST_AUDIT
    tc_c1_last_us = (uint32_t)((fm1_ticks() - _c1_t0) / FM1_TICKS_PER_US);
#endif
}
