/* SPDX-License-Identifier: GPL-3.0-only
 * TinyOS 4.0 — Core 0 Multi-Timbral 5-Topology Fixed-Point Synth (8 voices)
 * Each voice snapshots its own instrument & timbre at note_on:
 *   - Preset switches let held tails decay naturally with ZERO clicks.
 *   - Multi-Timbral Looper (LOOP TIMBRE: MULTI) plays recorded notes in their original instrument!
 * Hot 32-sample inner loop lives in .rhot.tc (RAMTEXT, ZERO XIP calls, ZERO divides). */

#define TC_HOT_TC __attribute__((section(".rhot.tc"), noinline))
#define TC_AI     static inline __attribute__((always_inline))

static const int16_t TC_SIN[256] = {
    0, 804, 1608, 2410, 3212, 4011, 4808, 5602, 6393, 7179, 7962, 8739, 9512, 10278, 11039, 11793,
    12539, 13279, 14010, 14732, 15446, 16151, 16846, 17530, 18204, 18868, 19519, 20159, 20787, 21403, 22005, 22594,
    23170, 23731, 24279, 24811, 25329, 25832, 26319, 26790, 27245, 27683, 28105, 28510, 28898, 29268, 29621, 29956,
    30273, 30571, 30852, 31113, 31356, 31580, 31785, 31971, 32137, 32285, 32412, 32521, 32609, 32678, 32728, 32757,
    32767, 32757, 32728, 32678, 32609, 32521, 32412, 32285, 32137, 31971, 31785, 31580, 31356, 31113, 30852, 30571,
    30273, 29956, 29621, 29268, 28898, 28510, 28105, 27683, 27245, 26790, 26319, 25832, 25329, 24811, 24279, 23731,
    23170, 22594, 22005, 21403, 20787, 20159, 19519, 18868, 18204, 17530, 16846, 16151, 15446, 14732, 14010, 13279,
    12539, 11793, 11039, 10278, 9512, 8739, 7962, 7179, 6393, 5602, 4808, 4011, 3212, 2410, 1608, 804,
    0, -804, -1608, -2410, -3212, -4011, -4808, -5602, -6393, -7179, -7962, -8739, -9512, -10278, -11039, -11793,
    -12539, -13279, -14010, -14732, -15446, -16151, -16846, -17530, -18204, -18868, -19519, -20159, -20787, -21403, -22005, -22594,
    -23170, -23731, -24279, -24811, -25329, -25832, -26319, -26790, -27245, -27683, -28105, -28510, -28898, -29268, -29621, -29956,
    -30273, -30571, -30852, -31113, -31356, -31580, -31785, -31971, -32137, -32285, -32412, -32521, -32609, -32678, -32728, -32757,
    -32767, -32757, -32728, -32678, -32609, -32521, -32412, -32285, -32137, -31971, -31785, -31580, -31356, -31113, -30852, -30571,
    -30273, -29956, -29621, -29268, -28898, -28510, -28105, -27683, -27245, -26790, -26319, -25832, -25329, -24811, -24279, -23731,
    -23170, -22594, -22005, -21403, -20787, -20159, -19519, -18868, -18204, -17530, -16846, -16151, -15446, -14732, -14010, -13279,
    -12539, -11793, -11039, -10278, -9512, -8739, -7962, -7179, -6393, -5602, -4808, -4011, -3212, -2410, -1608, -804,
};

static const uint32_t TC_NOTE_INC[128] = {
    795935u, 843264u, 893407u, 946532u, 1002816u, 1062446u, 1125622u, 1192555u,
    1263468u, 1338598u, 1418195u, 1502526u, 1591870u, 1686528u, 1786814u, 1893064u,
    2005631u, 2124892u, 2251245u, 2385111u, 2526937u, 2677196u, 2836391u, 3005051u,
    3183741u, 3373056u, 3573628u, 3786127u, 4011262u, 4249784u, 4502490u, 4770221u,
    5053874u, 5354393u, 5672781u, 6010102u, 6367482u, 6746112u, 7147257u, 7572255u,
    8022524u, 8499568u, 9004979u, 9540443u, 10107747u, 10708785u, 11345563u, 12020205u,
    12734963u, 13492224u, 14294513u, 15144509u, 16045049u, 16999137u, 18009958u, 19080886u,
    20215494u, 21417570u, 22691125u, 24040410u, 25469927u, 26984448u, 28589026u, 30289018u,
    32090097u, 33998274u, 36019916u, 38161772u, 40430989u, 42835140u, 45382251u, 48080820u,
    50939854u, 53968895u, 57178053u, 60578037u, 64180194u, 67996547u, 72039832u, 76323544u,
    80861978u, 85670281u, 90764501u, 96161639u, 101879708u, 107937790u, 114356105u, 121156073u,
    128360388u, 135993094u, 144079664u, 152647087u, 161723955u, 171340562u, 181529002u, 192323278u,
    203759415u, 215875581u, 228712211u, 242312147u, 256720777u, 271986188u, 288159329u, 305294174u,
    323447910u, 342681124u, 363058004u, 384646556u, 407518831u, 431751162u, 457424422u, 484624293u,
    513441553u, 543972377u, 576318657u, 610588348u, 646895821u, 685362248u, 726116008u, 769293113u,
    815037662u, 863502323u, 914848843u, 969248586u, 1026883106u, 1087944753u, 1152637315u, 1221176696u,
};

static const int16_t TC_MODAL_F[128] = {
    38, 40, 43, 45, 48, 51, 54, 57, 61, 64, 68, 72, 76, 81, 86, 91,
    96, 102, 108, 114, 121, 128, 136, 144, 153, 162, 171, 181, 192, 204, 216, 229,
    242, 257, 272, 288, 305, 323, 343, 363, 385, 407, 432, 457, 485, 513, 544, 576,
    610, 647, 685, 726, 769, 815, 863, 915, 969, 1027, 1088, 1152, 1221, 1293, 1370, 1452,
    1538, 1630, 1726, 1829, 1938, 2053, 2175, 2304, 2441, 2586, 2740, 2903, 3075, 3258, 3452, 3657,
    3874, 4104, 4348, 4606, 4879, 5169, 5475, 5800, 6144, 6508, 6894, 7302, 7734, 8192, 8676, 9189,
    9731, 10305, 10913, 11555, 12234, 12952, 13711, 14514, 15361, 16256, 17200, 18196, 19247, 20354, 21521, 22748,
    24038, 25394, 26000, 26000, 26000, 26000, 26000, 26000, 26000, 26000, 26000, 26000, 26000, 26000, 26000, 26000,
};

TC_AI int32_t tc_sin_q15(uint32_t ph32, const int16_t *tbl)
{
    uint32_t i = ph32 >> 24;
    uint32_t f = (ph32 >> 16) & 255u;
    int32_t a = tbl[i];
    int32_t b = tbl[(i + 1u) & 255u];
    return a + (((b - a) * (int32_t)f) >> 8);
}

TC_AI int32_t tc_softclip(int32_t x)
{
    if (x > 32767) return 32767;
    if (x < -32767) return -32767;
    int32_t t = (x * x) >> 15;
    int32_t x3 = (x * t) >> 15;
    int32_t y = x - ((x3 * 10923) >> 15);
    return (y * 3) >> 1;
}

TC_AI int32_t tc_clamp16(int32_t x)
{
    if (x > 32767) return 32767;
    if (x < -32768) return -32768;
    return x;
}

TC_AI int32_t tc_rng_step(uint32_t *st)
{
    uint32_t r = *st;
    r ^= r << 13;
    r ^= r >> 17;
    r ^= r << 5;
    *st = r;
    return (int32_t)(r & 65535u) - 32768;
}

TC_AI int32_t tc_blep_saw(uint32_t ph, uint32_t dt20, uint32_t inv)
{
    int32_t saw = (int32_t)(ph >> 16) - 32768;
    uint32_t ph20 = ph >> 12;
    if (ph20 < dt20) {
        int32_t t = (int32_t)((ph20 * inv) >> 12);
        int32_t d = 4096 - (t > 4096 ? 4096 : t);
        saw += (d * d) >> 9;
    } else if (ph20 > (1048576u - dt20)) {
        int32_t t = (int32_t)(((1048576u - ph20) * inv) >> 12);
        int32_t d = 4096 - (t > 4096 ? 4096 : t);
        saw -= (d * d) >> 9;
    }
    return saw;
}

/* Voice structure with full per-voice instrument & timbre snapshot (8 voices) */
typedef struct {
    uint8_t  active;
    uint8_t  gate;
    uint8_t  note;
    uint8_t  owner_key;    /* 0..26 panel key, or 0xFF for MIDI/loop/arp */
    uint8_t  src;          /* TC_SRC_LIVE / LOOP / ARP / MIDI */
    uint8_t  take_id;      /* loop take id (1=base, 2+=overdub) for smooth stem fades */
    uint8_t  vel;          /* 1..127 */
    uint8_t  stage;        /* 0=off, 1=attack, 2=sustain/decay, 3=release */
    uint8_t  v_idx;        /* 0..7 index into tc_ks_buf */
    /* Per-voice instrument snapshot for click-free switching & multi-timbral looping */
    uint8_t  world_id;
    uint8_t  topo;
    uint8_t  at_role;
    uint8_t  groove;
    uint8_t  v_color;
    uint8_t  v_alive;
    uint8_t  v_layer;
    uint8_t  v_mallet;
    uint8_t  v_trem;
    uint8_t  v_wt_a;
    uint8_t  v_wt_b;
    uint8_t  v_sub_lvl;
    uint16_t v_trim_q8;
    uint16_t v_env_atk;
    uint16_t v_env_rel;
    uint16_t v_mode_decay[4];
    uint16_t v_mode_gain[4];
    uint16_t delay_samp;
    uint32_t age;
    int32_t  env;
    int32_t  tine_env;
    uint32_t ph[3];
    uint32_t ph_sub;
    uint32_t inc;
    uint32_t target_inc;
    uint32_t dt20;
    uint32_t blep_inv;
    uint32_t lfo_ph[3];
    int32_t  m_s1[4], m_s2[4];
    int32_t  m_f[4];
    uint16_t exc_cnt;
    int32_t  exc_lp;
    int32_t  svf_lp, svf_bp;
    uint16_t ks_w, ks_len;
    uint8_t  ks_half, ks_tog;
    int16_t  ks_ap_a;
    int32_t  ks_ap_x, ks_ap_y, ks_lp, ks_prev;
    int16_t  pan_l, pan_r;
} tc_voice_t;

typedef struct {
    int32_t  at_q15;
    int32_t  spd_q12;
    int32_t  groove_mod;
    uint32_t rng;
    uint16_t thump_cnt;
    int32_t  thump_amp;
    int32_t  thump_lp1;
    int32_t  thump_lp2;
    uint32_t thump_ph;
    uint8_t  sub_active;
    uint8_t  sub_gate;
    uint8_t  sub_vel;
    uint32_t sub_ph;
    uint32_t sub_inc;
    int32_t  sub_env;
    int16_t  stem_g[4];
    const int16_t *sin_tbl;
    const int16_t (*wt_bank)[256];
    int16_t (*ks_buf)[512];
    tc_voice_t *voices;
} tc_synth_blk_t;

static int16_t tc_ks_buf[TC_NVOICE][512]; /* 8,192 B in .bss, 0 B .pool */
static tc_voice_t tc_v[TC_NVOICE];
static uint32_t tc_voice_age;
static uint32_t tc_last_mono_inc;
static uint32_t tc_synth_rng = 0x51A9F321u;
static uint32_t tc_trem_ph;
static uint8_t  tc_key_held_mask[27];
static int16_t  tc_vl_centroid;
static uint16_t tc_thump_cnt;
static int32_t  tc_thump_amp;
static int32_t  tc_thump_lp1;
static int32_t  tc_thump_lp2;
static uint32_t tc_thump_ph;
static struct {
    uint8_t  active;
    uint8_t  gate;
    uint8_t  vel;
    uint32_t ph;
    uint32_t inc;
    uint32_t target_inc;
    int32_t  env;
} tc_sub;

static void tc_synth_init(void)
{
    memset(tc_v, 0, sizeof tc_v);
    memset(tc_ks_buf, 0, sizeof tc_ks_buf);
    memset(tc_key_held_mask, 0, sizeof tc_key_held_mask);
    memset(&tc_sub, 0, sizeof tc_sub);
    tc_trem_ph = 0;
    tc_last_mono_inc = 0;
    tc_vl_centroid = 0;
    tc_thump_cnt = 0;
    tc_thump_amp = 0;
    tc_thump_lp1 = 0;
    tc_thump_lp2 = 0;
    tc_thump_ph = 0;
    str_cpy(tc.last_chord_str, "READY", sizeof tc.last_chord_str);
}

static void tc_trigger_keyoff_thump(uint8_t vel)
{
    if (!TC_WORLDS[tc.world % TC_NWORLDS].keyoff_thump)
        return;
    tc_thump_cnt = 768u;
    tc_thump_amp = 420 + ((int32_t)vel * 5);
    tc_thump_ph = 0;
}

static void tc_synth_all_off_src(uint8_t src_mask)
{
    uint32_t i;
    for (i = 0; i < TC_NVOICE; i++) {
        if (tc_v[i].active && ((src_mask >> tc_v[i].src) & 1u)) {
            tc_v[i].gate = 0;
            tc_v[i].stage = 3u;
        }
    }
    if (src_mask & (1u << TC_SRC_LIVE))
        memset(tc_key_held_mask, 0, sizeof tc_key_held_mask);
}

static void tc_synth_all_off(void) { tc_synth_all_off_src(0x0Fu); }

static void tc_synth_hold_off(void)
{
    uint32_t i, any_rel = 0, any_phys = 0;
    uint8_t max_v = 0;
    tc.hold_on = 0;
    tc.hold_key_mask = 0;
    for (i = 0; i < TC_NVOICE; i++) {
        if (tc_v[i].active && tc_v[i].src == TC_SRC_LIVE && tc_v[i].gate) {
            if (tc_v[i].owner_key >= 27u || !tc_key_held_mask[tc_v[i].owner_key]) {
                tc_v[i].gate = 0;
                tc_v[i].stage = 3u;
                tc_looper_rec_note(tc_v[i].note, 0, 0);
                if (tc_v[i].vel > max_v) max_v = tc_v[i].vel;
                any_rel = 1;
            }
        }
    }
    if (any_rel) tc_trigger_keyoff_thump(max_v);
    for (i = 0; i < 27u; i++) if (tc_key_held_mask[i]) { any_phys = 1; break; }
    if (!any_phys) { tc_arp_clear(); tc_sub.gate = 0; }
}

static void tc_synth_hold_toggle(void)
{
    if (tc.hold_on) {
        tc_synth_hold_off();
    } else {
        uint32_t k, m = 0;
        for (k = 0; k < 27u; k++) if (tc_key_held_mask[k]) m |= (1u << k);
        tc.hold_key_mask = m;
        tc.hold_on = 1;
    }
}

static tc_voice_t *tc_alloc_voice(uint8_t src)
{
    uint32_t i, best = 0;
    uint32_t best_score = 0xFFFFFFFFu;
    for (i = 0; i < TC_NVOICE; i++) {
        if (!tc_v[i].active)
            return &tc_v[i];
    }
    for (i = 0; i < TC_NVOICE; i++) {
        uint32_t score = 0;
        if (tc_v[i].gate) score += 200000u;
        if (tc_v[i].src == TC_SRC_LOOP && src != TC_SRC_LOOP) score += 120000u;
        if (tc_v[i].note < 52u && tc_v[i].gate) score += 40000u;
        score += (uint32_t)(tc_v[i].env << 1) + (tc_v[i].age & 1023u);
        if (score < best_score) {
            best_score = score;
            best = i;
        }
    }
    return &tc_v[best];
}

static void tc_trigger_voice_world(uint8_t note, uint8_t vel, uint8_t owner_key, uint8_t src,
                                   uint16_t delay_samp, uint8_t slot_idx,
                                   uint8_t world_id, uint8_t c, uint8_t al,
                                   uint8_t la, uint8_t ma, uint8_t tr)
{
    uint8_t wid = (uint8_t)(world_id % TC_NWORLDS);
    const tc_world_t *w = &TC_WORLDS[wid];
    tc_voice_t *v = tc_alloc_voice(src);
    uint32_t n = note > 120u ? 120u : (note < 12u ? 12u : note);
    uint32_t k, vi = (uint32_t)(v - tc_v);

    v->active = 1;
    v->gate = 1;
    v->note = (uint8_t)n;
    v->owner_key = owner_key;
    v->src = src;
    v->take_id = (src == TC_SRC_LOOP) ? (tc_next_take_id ? tc_next_take_id : 1u) : 1u;
    v->vel = vel ? vel : 96u;
    v->stage = 1;
    v->v_idx = (uint8_t)(vi & (TC_NVOICE - 1u));
    /* Instrument & timbre snapshot */
    v->world_id = wid;
    v->topo = w->topo;
    v->at_role = w->at_role;
    v->groove = w->groove;
    v->v_color = c;
    v->v_alive = al;
    v->v_layer = la;
    v->v_mallet = ma;
    v->v_trem = tr;
    v->v_wt_a = w->wt_a;
    v->v_wt_b = w->wt_b;
    v->v_sub_lvl = w->sub_lvl;
    v->v_trim_q8 = w->trim_q8;
    v->v_env_atk = w->env_atk;
    v->v_env_rel = w->env_rel;
    for (k = 0; k < 4u; k++) {
        v->v_mode_decay[k] = w->mode_decay[k];
        v->v_mode_gain[k]  = w->mode_gain[k];
    }

    v->delay_samp = delay_samp;
    v->age = ++tc_voice_age;
    v->env = 0;
    v->tine_env = 32767;

    v->target_inc = TC_NOTE_INC[n];
    if (w->glide > 0u && (tc.play_mode == TC_PLAY_SINGLE || w->topo == TOPO_VOCAL_CHOP) && tc_last_mono_inc > 0u)
        v->inc = tc_last_mono_inc;
    else
        v->inc = v->target_inc;
    if (src != TC_SRC_LOOP)
        tc_last_mono_inc = v->target_inc;

    v->exc_cnt = (uint16_t)(160u + ((127u - ma) * 3u));
    v->exc_lp = 0;
    v->svf_lp = v->svf_bp = 0;
    v->ph[0] = slot_idx * 400000000u;
    v->ph[1] = v->ph[0] + 130000000u;
    v->ph[2] = v->ph[0] + 290000000u;
    v->ph_sub = 0;
    v->lfo_ph[0] = tc_synth_rng;
    v->lfo_ph[1] = tc_synth_rng * 3u + 17u;
    v->lfo_ph[2] = tc_synth_rng * 7u + 91u;

    uint32_t base_f = (uint32_t)TC_MODAL_F[n];
    for (k = 0; k < 4u; k++) {
        uint32_t mf = (base_f * w->mode_ratio[k]) >> 8;
        if (mf > 24000u) mf = 24000u;
        if (mf < 24u) mf = 24u;
        v->m_f[k] = (int32_t)mf;
        v->m_s1[k] = 0;
        v->m_s2[k] = 0;
    }

    if (w->topo == TOPO_STRING_KS) {
        memset(tc_ks_buf[v->v_idx], 0, sizeof(tc_ks_buf[0]));
        uint32_t inc7 = v->target_inc >> 7;
        if (inc7 < 1u) inc7 = 1u;
        uint32_t per_q6 = 0x80000000u / inc7;
        v->ks_half = 0;
        while (per_q6 > (502u << 6)) {
            per_q6 >>= 1;
            v->ks_half = 1;
        }
        /* Exact 1-pole loop LP phase delay compensation for tight A4 = 440 Hz tuning! */
        int32_t dk_init = 7800 + ((int32_t)ma << 6) + ((int32_t)c << 5);
        if (dk_init > 29000) dk_init = 29000;
        uint32_t lp_del_q6 = (uint32_t)(((32767 - dk_init) * 64) / dk_init);
        if (v->ks_half) lp_del_q6 >>= 1;
        if (per_q6 > lp_del_q6 + 256u) per_q6 -= lp_del_q6;
        uint32_t klen = per_q6 >> 6;
        uint32_t frac = per_q6 & 63u;
        if (frac < 16u && klen > 4u) { klen--; frac += 64u; }
        if (klen < 4u) klen = 4u;
        if (klen > 506u) klen = 506u;
        v->ks_len = (uint16_t)klen;
        v->ks_w = 0;
        v->ks_tog = 0;
        v->ks_ap_a = (int16_t)(((64 - (int32_t)frac) * 32767) / (64 + (int32_t)frac));
        v->ks_ap_x = v->ks_ap_y = v->ks_lp = v->ks_prev = 0;
        v->exc_cnt = (uint16_t)(klen < 220u ? klen : 220u);
    }

    static const int16_t PAN_L[8] = {29500, 18500, 26500, 16500, 24500, 20500, 28000, 19500};
    static const int16_t PAN_R[8] = {18500, 29500, 20500, 28500, 22500, 27500, 19500, 28000};
    uint32_t pi = (slot_idx + v->age) & 7u;
    v->pan_l = PAN_L[pi];
    v->pan_r = PAN_R[pi];
}

static void tc_trigger_voice_src(uint8_t note, uint8_t vel, uint8_t owner_key, uint8_t src,
                                 uint16_t delay_samp, uint8_t slot_idx)
{
    tc_trigger_voice_world(note, vel, owner_key, src, delay_samp, slot_idx,
                           tc.world, tc.color, tc.alive, tc.layer, tc.mallet, tc.trem);
}

static void tc_set_chord_label(uint8_t midi_note, const char *qual)
{
    char tmp[16];
    const char *nn = TC_NOTE_NAMES[midi_note % 12u];
    uint32_t k = 0, j = 0;
    while (nn[j] && k < 14u) tmp[k++] = nn[j++];
    if (qual && qual[0]) {
        tmp[k++] = ' ';
        j = 0;
        while (qual[j] && k < 15u) tmp[k++] = qual[j++];
    } else {
        int32_t oct = (int32_t)(midi_note / 12u) - 1;
        if (oct >= 0 && oct <= 9 && k < 15u)
            tmp[k++] = (char)('0' + oct);
    }
    tmp[k] = 0;
    str_cpy(tc.last_chord_str, tmp, sizeof tc.last_chord_str);
}

static void tc_synth_note_on_world(uint8_t note, uint8_t vel, uint8_t src, uint8_t world_id,
                                   uint8_t c, uint8_t al, uint8_t la, uint8_t ma, uint8_t tr)
{
    tc_trigger_voice_world(note, vel, 0xFFu, src, 0u, (uint8_t)(note & 7u), world_id, c, al, la, ma, tr);
}

static void tc_synth_note_on_src(uint8_t note, uint8_t vel, uint8_t src)
{
    tc_trigger_voice_src(note, vel, 0xFFu, src, 0u, (uint8_t)(note & 7u));
}

static void tc_synth_note_off_src(uint8_t note, uint8_t src)
{
    uint32_t i;
    for (i = 0; i < TC_NVOICE; i++) {
        if (tc_v[i].active && tc_v[i].src == src && tc_v[i].note == note) {
            tc_v[i].gate = 0;
            tc_v[i].stage = 3u;
        }
    }
}

static void tc_synth_midi_note(uint8_t note, uint8_t vel)
{
    if (vel == 0u) {
        tc_synth_note_off_src(note, TC_SRC_MIDI);
        return;
    }
    tc_synth_note_on_src(note, vel, TC_SRC_MIDI);
    tc_set_chord_label(note, 0);
}

/* 8 Curated 4-Chord Song-Starter Progressions (transposed to tc.key_root) */
typedef struct {
    int8_t  semi;  /* semitones above tc.key_root */
    uint8_t qual;  /* 0=Maj7/9, 1=min9, 2=dom9/13, 3=sus4/add9, 4=min7b5 */
} tc_prog_step_t;

static const char *const TC_PROG_NAMES[TC_PROG_COUNT] = {
    "ACTUAL LIFE", "UK GARAGE", "NEO SOUL", "MELANCHOLIA",
    "SUNSET HS", "AMBIENT DRF", "CINEMA FELT", "DUSTY LOFI"
};
static const tc_prog_step_t TC_PROGS[TC_PROG_COUNT][4] = {
    {{9, 1}, {5, 0}, {0, 0}, {7, 3}},   /* 01 ACTUAL LIFE: vi - IV - I - V */
    {{0, 1}, {10, 0}, {8, 0}, {7, 3}},  /* 02 UK GARAGE:   i9 - bVII - bVI7 - V7sus4 */
    {{2, 1}, {7, 2}, {0, 0}, {9, 2}},   /* 03 NEO SOUL:    ii9 - V13 - IM9 - VI7 */
    {{0, 1}, {8, 0}, {3, 0}, {10, 0}},  /* 04 MELANCHOLIA: i - bVI - bIII - bVII */
    {{5, 0}, {7, 0}, {4, 1}, {9, 1}},   /* 05 SUNSET HS:   IVM7 - V6 - iii7 - vi9 */
    {{0, 0}, {7, 0}, {5, 0}, {2, 1}},   /* 06 AMBIENT DRF: IM9 - IM7/5 - IVM9 - ii9 */
    {{9, 1}, {4, 0}, {5, 0}, {7, 3}},   /* 07 CINEMA FELT: vi - I/3 - IV - Vs4 */
    {{2, 1}, {10, 2}, {0, 0}, {8, 0}},  /* 08 DUSTY LOFI:  ii7 - bVII9 - IM7 - bVI6 */
};

static uint8_t tc_vel_apply(uint8_t vel)
{
    uint32_t v = vel > 127u ? 127u : vel;
    if (tc.vel_curve == 0u) {
        uint32_t d = 127u - v;
        return (uint8_t)((127u * 127u - d * d) / 127u); /* SOFT */
    }
    if (tc.vel_curve == 2u)
        return (uint8_t)((v * v) / 127u);               /* HARD */
    return (uint8_t)v;                                  /* LINEAR */
}

static uint8_t tc_prog_key_to_slot(uint8_t key, int *is_chord)
{
    uint32_t mpc = (53u + (uint32_t)key) % 12u;
    if (mpc == 0u) { *is_chord = 1; return 0u; }
    if (mpc == 2u) { *is_chord = 1; return 1u; }
    if (mpc == 4u) { *is_chord = 1; return 2u; }
    if (mpc == 5u) { *is_chord = 1; return 3u; }
    *is_chord = 0;
    return (uint8_t)mpc;
}

static void tc_synth_trigger_chord_vl(int32_t root, uint8_t qual, uint8_t vel, uint8_t key,
                                      uint8_t chord_n[6], uint8_t *n_out, const char **qname_out)
{
    static const uint8_t IV_SOFT[5][2] = {{4, 7}, {3, 7}, {4, 7}, {5, 7}, {3, 6}};
    static const uint8_t IV_MID[5][3]  = {{4, 7, 11}, {3, 10, 14}, {4, 10, 14}, {5, 7, 14}, {3, 6, 10}};
    static const uint8_t IV_LOUD[5][4] = {{4, 7, 11, 14}, {3, 10, 14, 17}, {4, 10, 14, 17}, {5, 7, 10, 14}, {3, 6, 10, 17}};
    static const char *const Q_SOFT[5] = {"M", "m", "M", "sus4", "m5b"};
    static const char *const Q_MID[5]  = {"M7", "m9", "9", "s4/9", "m7b5"};
    static const char *const Q_LOUD[5] = {"M9", "m11", "9/11", "9s4", "m11"};
    uint32_t q = qual < 5u ? qual : 0u;
    const uint8_t *iv;
    uint32_t n_up, i, j;
    uint8_t n_notes = 0;
    if (vel < 60u) { iv = IV_SOFT[q]; n_up = 2u; *qname_out = Q_SOFT[q]; }
    else if (vel < 100u) { iv = IV_MID[q]; n_up = 3u; *qname_out = Q_MID[q]; }
    else { iv = IV_LOUD[q]; n_up = 4u; *qname_out = Q_LOUD[q]; }

    chord_n[n_notes++] = (uint8_t)root;
    int32_t tgt = (tc_vl_centroid > 0) ? (int32_t)tc_vl_centroid : (root + 12);
    static const int8_t OCT_TRY[4] = {-12, 0, 12, 24};
    for (i = 0; i < n_up; i++) {
        int32_t pc = (int32_t)(iv[i] % 12u);
        int32_t best_n = -1, best_d = 999;
        int32_t min_lo = (root + 3 > 42) ? (root + 3) : 42;
        uint32_t pass;
        for (pass = 0; pass < 2u && best_n < 0; pass++) {
            int32_t lo = (pass == 0u) ? min_lo : (root + 3);
            for (j = 0; j < 4u; j++) {
                int32_t cand = root + pc + (int32_t)OCT_TRY[j];
                uint32_t m, dup = 0;
                if (cand < lo || cand > 104) continue;
                for (m = 0; m < n_notes; m++) if (chord_n[m] == (uint8_t)cand) { dup = 1; break; }
                if (dup) continue;
                int32_t dist = cand - tgt;
                if (dist < 0) dist = -dist;
                if (dist < best_d) { best_d = dist; best_n = cand; }
            }
        }
        if (best_n >= 18 && best_n <= 116)
            chord_n[n_notes++] = (uint8_t)best_n;
    }
    for (i = 2u; i < n_notes; i++) {
        uint8_t tmp = chord_n[i];
        j = i;
        while (j > 1u && chord_n[j - 1u] > tmp) { chord_n[j] = chord_n[j - 1u]; j--; }
        chord_n[j] = tmp;
    }
    if (n_notes > 1u) {
        int32_t sum = 0;
        for (i = 1u; i < n_notes; i++) sum += (int32_t)chord_n[i];
        int32_t cent = sum / (int32_t)(n_notes - 1u);
        if (cent < 55) cent = 55;
        if (cent > 84) cent = 84;
        tc_vl_centroid = (int16_t)cent;
    }
    (void)key;
    *n_out = n_notes;
}

static void tc_synth_key_down(uint8_t key, uint8_t vel)
{
    vel = tc_vel_apply(vel ? vel : 96u);
    if (vel < 12u) vel = 12u;
    int32_t root;
    if (tc.scale_lock == 1u) {
        static const uint8_t W_DEG[12] = {0, 0, 1, 1, 2, 3, 3, 4, 4, 5, 5, 6};
        const uint8_t *sc = tc.key_minor ? TC_SCALE_MIN : TC_SCALE_MAJ;
        int32_t m = 53 + (int32_t)key;
        int32_t oct_base = (m / 12) * 12;
        root = oct_base + (int32_t)tc.key_root + (int32_t)sc[W_DEG[m % 12]] + (int32_t)tc.octave * 12;
    } else {
        root = 53 + (int32_t)key + (int32_t)tc.octave * 12;
    }
    uint8_t chord_n[6];
    uint8_t n_notes = 0;
    uint32_t i, phys_any = 0;
    int is_prog_chord = 0;
    const char *qname = 0;
    if (root < 24) root = 24;
    if (root > 108) root = 108;

    for (i = 0; i < 27u; i++) if (tc_key_held_mask[i]) { phys_any = 1; break; }
    if (tc.hold_on && !phys_any) {
        for (i = 0; i < TC_NVOICE; i++) {
            if (tc_v[i].active && tc_v[i].src == TC_SRC_LIVE && tc_v[i].gate) {
                tc_v[i].gate = 0;
                tc_v[i].stage = 3u;
                tc_looper_rec_note(tc_v[i].note, 0, 0);
            }
        }
        tc.hold_key_mask = 0;
        if (tc.arp_on) tc_arp_clear();
    }
    if (key < 27u) {
        tc_key_held_mask[key] = 1;
        if (tc.hold_on) tc.hold_key_mask |= (1u << key);
    }

    if (tc.play_mode == TC_PLAY_SINGLE) {
        chord_n[0] = (uint8_t)root;
        n_notes = 1;
    } else if (tc.play_mode == TC_PLAY_TRIAD) {
        const uint8_t *sc = tc.key_minor ? TC_SCALE_MIN : TC_SCALE_MAJ;
        uint32_t pc_rel = (uint32_t)((root - (int32_t)tc.key_root + 120) % 12);
        int32_t deg = -1;
        static const uint8_t TRI_MAJ[3]  = {0, 4, 7};
        static const uint8_t TRI_MIN[3]  = {0, 3, 7};
        static const uint8_t TRI_SUS2[3] = {0, 2, 7};
        const uint8_t *tri = tc.key_minor ? TRI_MIN : TRI_MAJ;
        qname = tc.key_minor ? "m" : "M";
        for (i = 0; i < 7u; i++) {
            if (sc[i] == pc_rel) { deg = (int32_t)i; break; }
        }
        if (deg >= 0) {
            if (!tc.key_minor) {
                if (deg == 0 || deg == 3 || deg == 4) { tri = TRI_MAJ;  qname = "M"; }
                else if (deg == 6)                    { tri = TRI_SUS2; qname = "sus2"; }
                else                                  { tri = TRI_MIN;  qname = "m"; }
            } else {
                if (deg == 0 || deg == 3 || deg == 4) { tri = TRI_MIN;  qname = "m"; }
                else if (deg == 1)                    { tri = TRI_SUS2; qname = "sus2"; }
                else                                  { tri = TRI_MAJ;  qname = "M"; }
            }
        }
        for (i = 0; i < 3u; i++) {
            int32_t mn = root + (int32_t)tri[i];
            if (mn >= 18 && mn <= 116) chord_n[n_notes++] = (uint8_t)mn;
        }
    } else if (tc.play_mode == TC_PLAY_OCT5) {
        static const int8_t OCT5[3] = {-12, 0, 7};
        for (i = 0; i < 3u; i++) {
            int32_t mn = root + OCT5[i];
            if (mn >= 18 && mn <= 116) chord_n[n_notes++] = (uint8_t)mn;
        }
        qname = "O+5";
    } else if (tc.play_mode == TC_PLAY_PROG) {
        uint8_t slot = tc_prog_key_to_slot(key, &is_prog_chord);
        if (is_prog_chord) {
            const tc_prog_step_t *ps = &TC_PROGS[tc.prog_idx % TC_PROG_COUNT][slot & 3u];
            int32_t oct_base = 48 + (int32_t)tc.octave * 12;
            root = oct_base + (int32_t)tc.key_root + (int32_t)ps->semi;
            if (root > 64) root -= 12;
            if (root < 36) root += 12;
            tc.prog_step_cur = slot & 3u;
            tc_synth_trigger_chord_vl(root, ps->qual, vel, key, chord_n, &n_notes, &qname);
        } else {
            /* G/A/B (and black keys snapped to scale) act as melodic top-notes in key! */
            static const uint8_t TOP_DEG[12] = {0, 0, 1, 1, 2, 3, 3, 4, 4, 5, 5, 6};
            const uint8_t *sc = tc.key_minor ? TC_SCALE_MIN : TC_SCALE_MAJ;
            int32_t m = 53 + (int32_t)key;
            root = (m / 12) * 12 + (int32_t)tc.key_root + (int32_t)sc[TOP_DEG[m % 12]] + (int32_t)tc.octave * 12;
            if (root > 108) root -= 12;
            if (root < 36) root += 12;
            chord_n[0] = (uint8_t)root;
            n_notes = 1;
        }
    } else {
        const uint8_t *sc = tc.key_minor ? TC_SCALE_MIN : TC_SCALE_MAJ;
        uint32_t pc_rel = (uint32_t)((root - (int32_t)tc.key_root + 120) % 12);
        int32_t deg = -1;
        uint8_t qual = tc.key_minor ? 1u : 0u;
        for (i = 0; i < 7u; i++) {
            if (sc[i] == pc_rel) { deg = (int32_t)i; break; }
        }
        if (deg >= 0) {
            if (!tc.key_minor) {
                if (deg == 0 || deg == 3) qual = 0u;
                else if (deg == 4)        qual = 2u;
                else if (deg == 6)        qual = 4u;
                else                      qual = 1u;
            } else {
                if (deg == 0 || deg == 3 || deg == 4) qual = 1u;
                else if (deg == 1)                    qual = 4u;
                else                                  qual = 0u;
            }
        }
        tc_synth_trigger_chord_vl(root, qual, vel, key, chord_n, &n_notes, &qname);
    }

    tc_set_chord_label((uint8_t)root, qname);
    if (tc.auto_sub && (tc.play_mode == TC_PLAY_TRIAD || tc.play_mode == TC_PLAY_WIDE ||
                        (tc.play_mode == TC_PLAY_PROG && is_prog_chord))) {
        int32_t sn = root - 12;
        if (sn < 28) sn = 28;
        tc_sub.target_inc = TC_NOTE_INC[sn];
        if (!tc_sub.active) tc_sub.inc = tc_sub.target_inc;
        tc_sub.active = 1;
        tc_sub.gate = 1;
        tc_sub.vel = vel ? vel : 96u;
    }
    if (tc.arp_on && n_notes) {
        tc_arp_set_chord(chord_n, vel, n_notes);
        return;
    }

    static const uint16_t STRUM_TRIAD[3] = {0, 90, 180};
    static const uint16_t STRUM_NORM[5] = {0, 260, 560, 900, 1260};
    static const uint16_t STRUM_WIDE[5] = {0, 400, 860, 1380, 1940};
    const uint16_t *strum = (tc.play_mode == TC_PLAY_TRIAD) ? STRUM_TRIAD
                          : ((vel >= 100u) ? STRUM_WIDE : STRUM_NORM);
    for (i = 0; i < n_notes; i++) {
        uint8_t vv = (uint8_t)(i == 0u ? vel : (vel * 220u) >> 8);
        if (vv < 18u) vv = 18u;
        uint16_t ds = (n_notes == 1u) ? 0u : (tc.play_mode == TC_PLAY_TRIAD ? strum[i < 3u ? i : 2u] : strum[i < 5u ? i : 4u]);
        tc_trigger_voice_src(chord_n[i], vv, key, TC_SRC_LIVE, ds, (uint8_t)i);
        tc_looper_rec_note(chord_n[i], vv, 1);
    }
}

static void tc_synth_key_up(uint8_t key)
{
    uint32_t i, any = 0, any_rel = 0;
    uint8_t max_v = 0;
    if (key < 27u) tc_key_held_mask[key] = 0;
    if (tc.hold_on) return;
    for (i = 0; i < TC_NVOICE; i++) {
        if (tc_v[i].active && tc_v[i].owner_key == key) {
            tc_v[i].gate = 0;
            tc_v[i].stage = 3u;
            tc_looper_rec_note(tc_v[i].note, 0, 0);
            if (tc_v[i].vel > max_v) max_v = tc_v[i].vel;
            any_rel = 1;
        }
    }
    if (any_rel) tc_trigger_keyoff_thump(max_v);
    for (i = 0; i < 27u; i++) if (tc_key_held_mask[i]) { any = 1; break; }
    if (!any) { tc_arp_clear(); tc_sub.gate = 0; }
}

/* Optional 1-Bar Auto-Chord-Advance when PROG + Smart HOLD + Auto-Step + Transport running */
static void tc_prog_bar_tick(void)
{
    static const uint8_t SLOT_TO_KEY[4] = {7u, 9u, 11u, 12u}; /* C4, D4, E4, F4 */
    if (!tc_clk.bar_start) return;
    if (tc.play_mode != TC_PLAY_PROG || !tc.hold_on || !tc.prog_auto_step) return;
    if (!tc_clk.playing && !tc.groove_playing) return;
    uint8_t nxt = (uint8_t)((tc.prog_step_cur + 1u) & 3u);
    uint32_t i;
    for (i = 0; i < TC_NVOICE; i++) {
        if (tc_v[i].active && tc_v[i].src == TC_SRC_LIVE && tc_v[i].gate) {
            tc_v[i].gate = 0;
            tc_v[i].stage = 3u;
        }
    }
    memset(tc_key_held_mask, 0, sizeof tc_key_held_mask);
    tc.hold_key_mask = 0;
    tc_synth_key_down(SLOT_TO_KEY[nxt], 88u);
}

static void tc_synth_drain_events(void)
{
    while (tc_ev_r != tc_ev_w) {
        tc_ev_t ev;
        RING_PUBLISH();
        ev = tc_ev_q[tc_ev_r & (TC_EV_Q - 1u)];
        RING_PUBLISH();
        tc_ev_r++;
        switch (ev.type) {
        case TC_EV_KEY_ON:        tc_synth_key_down(ev.key, ev.vel); break;
        case TC_EV_KEY_OFF:       tc_synth_key_up(ev.key); break;
        case TC_EV_PANIC:
        case TC_EV_WORLD_RESET:
            tc.hold_on = 0;
            tc.hold_key_mask = 0;
            tc.stem_mute = 0;
            tc_sub.gate = 0;
            tc_arp_clear();
            tc_synth_all_off_src((1u << TC_SRC_LIVE) | (1u << TC_SRC_ARP) | (1u << TC_SRC_MIDI));
            break;
        case TC_EV_LOOP_REC_TAP:     tc_looper_rec_tap(); break;
        case TC_EV_LOOP_CLEAR:       tc_looper_clear(); break;
        case TC_EV_LOOP_UNDO:        tc_looper_undo_last_take(); break;
        case TC_EV_STEM_SYNC:
            if (tc.stem_mute & 3u) tc_synth_all_off_src(1u << TC_SRC_LOOP);
            if (tc.stem_mute & 8u) tc_synth_all_off_src(1u << TC_SRC_ARP);
            break;
        case TC_EV_TAPE_MODE_TOGGLE: tc_tape_cmd_pend = 3u; break;
        case TC_EV_TAPE_REC_TAP:     tc_tape_cmd_pend = 1u; break;
        case TC_EV_TAPE_CLEAR:       tc_tape_cmd_pend = 2u; break;
        case TC_EV_LOOP_PLAY_TAP:    tc_looper_play_tap(); break;
        case TC_EV_GROOVE_PLAY_TOGGLE:
            tc.groove_playing ^= 1u;
            if (tc.groove_playing) tc_groove_reset_bar();
            tc.ui_dirty_cc = 1;
            break;
        case TC_EV_LOOP_SLOT_TOGGLE: tc_looper_slot_toggle(); break;
        case TC_EV_HOLD_TOGGLE:      tc_synth_hold_toggle(); break;
        case TC_EV_HOLD_OFF:         tc_synth_hold_off(); break;
        case TC_EV_ARP_TOGGLE:
            tc.arp_on ^= 1u;
            if (!tc.arp_on) tc_arp_clear();
            tc.ui_dirty_cc = 1;
            break;
        default: break;
        }
    }
}

/* HOT RAMTEXT MULTI-TIMBRAL 5-TOPOLOGY INNER LOOP: ZERO XIP calls, ZERO divides! */
static TC_HOT_TC void tc_synth_render_hot(int16_t out_l[TC_CTL], int16_t out_r[TC_CTL],
                                          tc_synth_blk_t *b, uint32_t *trem_ph_io)
{
    int32_t at = b->at_q15;
    int32_t spd = b->spd_q12;
    uint32_t tph = *trem_ph_io;
    int32_t i, s, k;

    for (s = 0; s < (int32_t)TC_CTL; s++) {
        out_l[s] = 0;
        out_r[s] = 0;
    }

    for (i = 0; i < (int32_t)TC_NVOICE; i++) {
        tc_voice_t *v = &b->voices[i];
        if (!v->active) continue;

        int32_t color  = v->v_color;
        int32_t alive  = v->v_alive;
        int32_t mallet = v->v_mallet;
        int32_t trem   = v->v_trem;
        int32_t topo   = v->topo;
        int32_t mix_b  = (v->v_layer << 8) + (at >> 3);
        if (mix_b > 32767) mix_b = 32767;
        int32_t mix_a  = 32767 - (mix_b >> 1);
        int32_t tone   = (color << 8) + (at >> 2);
        if (tone > 32767) tone = 32767;
        int32_t trem_depth = (trem << 7) + (at >> 4);
        if (trem_depth > 28000) trem_depth = 28000;
        int32_t bellows_g = (v->at_role == TC_AT_BELLOWS) ? (32767 + (at >> 2)) : 32767;
        int32_t vib_amt = (v->at_role == TC_AT_VIBRATO) ? (30 + (at >> 7) + (trem >> 1)) : 0;
        uint32_t tinc = 480000u + (uint32_t)(trem * 2200);

        const int16_t *v_wta = b->wt_bank ? b->wt_bank[v->v_wt_a] : b->sin_tbl;
        const int16_t *v_wtb = b->wt_bank ? b->wt_bank[v->v_wt_b] : b->sin_tbl;
        const int16_t *ep_fund_tbl = (v->v_wt_a == WT_WURLI_REED) ? v_wta : b->sin_tbl;

        int32_t at_sus = at >> 11;
        int32_t d[4], mg[4];
        d[0] = (int32_t)v->v_mode_decay[0] + at_sus; if (d[0] > 32764) d[0] = 32764;
        d[1] = (int32_t)v->v_mode_decay[1] + (mallet >> 4) + at_sus; if (d[1] > 32760) d[1] = 32760;
        d[2] = (int32_t)v->v_mode_decay[2] + (mallet >> 3) + at_sus; if (d[2] > 32752) d[2] = 32752;
        d[3] = (int32_t)v->v_mode_decay[3] + (mallet >> 2) + at_sus; if (d[3] > 32744) d[3] = 32744;
        mg[0] = (int32_t)v->v_mode_gain[0];
        mg[1] = ((int32_t)v->v_mode_gain[1] * (64 + color + mallet + (at >> 8))) >> 8;
        mg[2] = ((int32_t)v->v_mode_gain[2] * (28 + (mallet << 1) + (at >> 7))) >> 8;
        mg[3] = ((int32_t)v->v_mode_gain[3] * (20 + (mallet << 1) + (at >> 7))) >> 8;

        int32_t lp_exc = 900 + (mallet << 6) + (color << 4);
        if (lp_exc > 26000) lp_exc = 26000;
        int32_t ks_dk = 7800 + (mallet << 6) + (color << 5) + (at >> 4);
        if (ks_dk > 29000) ks_dk = 29000;
        int32_t fc_base = 900 + (tone >> 2) + (v->groove ? b->groove_mod : 0);
        int32_t svf_q = 22000 - (color << 5);
        if (svf_q < 11000) svf_q = 11000;

        int32_t vel_g = (int32_t)v->vel * 256;
        uint32_t inc_eff = (uint32_t)(((uint64_t)v->inc * (uint32_t)(spd > 0 ? spd : 0)) >> 12);
        uint32_t inc_t1 = (inc_eff >> 8) * 706u;
        uint32_t inc_t2 = (inc_eff < 280000000u) ? ((inc_eff >> 8) * 1802u) : 0u;
        uint32_t det = (inc_eff >> 11) * (uint32_t)(1 + (alive >> 3));
        uint32_t v_tph = tph + ((uint32_t)i * 60000000u);
        int16_t *kb = b->ks_buf[v->v_idx];
        int32_t ep_tine_amt = ((int32_t)v->vel * (44 + (mallet >> 1) + (at >> 9))) >> 7;
        if (ep_tine_amt > 220) ep_tine_amt = 220;
        int32_t ep_bark_dr = (v->vel > 85u) ? ((int32_t)(v->vel - 85u) << 7) : 0;

        for (s = 0; s < (int32_t)TC_CTL; s++) {
            if (v->delay_samp) { v->delay_samp--; continue; }

            if (v->stage == 1u) {
                v->env += (int32_t)v->v_env_atk;
                if (v->env >= 32767) { v->env = 32767; v->stage = 2u; }
            } else if (v->stage == 3u) {
                v->env = (v->env * (int32_t)v->v_env_rel) >> 15;
                if (v->env < 8 && v->exc_cnt == 0u) {
                    v->active = 0; v->stage = 0; break;
                }
            }

            v_tph += tinc;
            int32_t tr_lfo = tc_sin_q15(v_tph, b->sin_tbl);
            int32_t tr_g = 32767 - ((trem_depth * (32767 - tr_lfo)) >> 16);
            int32_t drift_amt = 48 + (alive << 2) + (at >> 7);
            v->lfo_ph[0] += 6100u;
            v->lfo_ph[1] += 8731u;
            v->lfo_ph[2] += 11903u;
            int32_t da = (tc_sin_q15(v->lfo_ph[0], b->sin_tbl) * drift_amt) >> 15;
            int32_t vib = vib_amt ? ((tr_lfo * vib_amt) >> 15) : 0;
            int32_t sig_a = 0;

            if (topo == TOPO_STRING_KS) {
                v->ph[0] += inc_eff;
                if (v->ks_half) {
                    v->ks_tog ^= 1u;
                    if (!v->ks_tog) { sig_a = v->ks_prev; goto ks_emit; }
                }
                {
                    int32_t ex_ks = 0;
                    if (v->exc_cnt) {
                        int32_t ns = tc_rng_step(&b->rng);
                        v->exc_lp += ((ns - v->exc_lp) * lp_exc) >> 15;
                        ex_ks = (v->exc_lp * vel_g) >> 17;
                        v->exc_cnt--;
                    }
                    uint32_t rd = (v->ks_w + 512u - (uint32_t)v->ks_len) & 511u;
                    int32_t yd = kb[rd];
                    v->ks_lp += ((yd - v->ks_lp) * ks_dk) >> 15;
                    int32_t ap_out = (((int32_t)v->ks_ap_a * (v->ks_lp - v->ks_ap_y)) >> 15) + v->ks_ap_x;
                    v->ks_ap_x = v->ks_lp;
                    v->ks_ap_y = tc_clamp16(ap_out);
                    int32_t fb_g = (v->stage == 3u) ? 31600 : (32580 + (color >> 1) + (at >> 8));
                    if (fb_g > 32724) fb_g = 32724;
                    kb[v->ks_w] = (int16_t)tc_clamp16(((ap_out * fb_g) >> 15) + ex_ks);
                    v->ks_w = (v->ks_w + 1u) & 511u;
                    int32_t body = (((tc_sin_q15(v->ph[0], b->sin_tbl) * v->env) >> 15) * vel_g) >> 18;
                    sig_a = tc_clamp16(((ap_out * tr_g) >> 15) + body);
                    v->ks_prev = sig_a;
                }
            ks_emit: ;
            } else if (topo == TOPO_TINE_EP) {
                v->ph[0] += inc_eff + (uint32_t)((int32_t)(inc_eff >> 14) * da);
                v->ph[1] += inc_t1;
                v->ph[2] += inc_t2;
                v->tine_env = (v->tine_env * (32660 + (mallet >> 1))) >> 15;
                int32_t f0 = tc_sin_q15(v->ph[0], ep_fund_tbl);
                int32_t t1 = tc_sin_q15(v->ph[1], b->sin_tbl);
                int32_t t2 = inc_t2 ? tc_sin_q15(v->ph[2], b->sin_tbl) : 0;
                int32_t ep = f0 + ((((t1 + (t2 >> 1)) * v->tine_env) >> 15) * ep_tine_amt >> 8);
                if (ep_bark_dr)
                    ep += (ep > 0) ? ((ep * ep_bark_dr) >> 16) : -((ep * ep_bark_dr) >> 17);
                sig_a = (((tc_softclip(ep >> 1) * v->env) >> 15) * vel_g) >> 16;
            } else if (topo == TOPO_WAVETABLE) {
                int32_t db = (tc_sin_q15(v->lfo_ph[1], b->sin_tbl) * drift_amt) >> 15;
                v->ph[0] += inc_eff + (uint32_t)((int32_t)(inc_eff >> 14) * (da + vib));
                v->ph[1] += inc_eff + det + (uint32_t)((int32_t)(inc_eff >> 14) * (db + vib));
                v->ph_sub += (inc_eff >> 1);
                int32_t wa0 = tc_sin_q15(v->ph[0], v_wta);
                int32_t wb0 = tc_sin_q15(v->ph[0], v_wtb);
                int32_t wa1 = tc_sin_q15(v->ph[1], v_wta);
                int32_t wb1 = tc_sin_q15(v->ph[1], v_wtb);
                int32_t o0 = wa0 + (((wb0 - wa0) * tone) >> 15);
                int32_t o1 = wa1 + (((wb1 - wa1) * tone) >> 15);
                int32_t sub = (tc_sin_q15(v->ph_sub, b->sin_tbl) * (int32_t)v->v_sub_lvl) >> 7;
                int32_t air = ((tc_rng_step(&b->rng) >> 11) * (6 + (mallet >> 2))) >> 4;
                int32_t raw = (o0 + (o1 >> 1) + sub + air) >> 1;
                int32_t fc = fc_base + ((v->env * (40 + color)) >> 10);
                if (fc > 21000) fc = 21000;
                if (fc < 220) fc = 220;
                int32_t hp = raw - v->svf_lp - ((v->svf_bp * svf_q) >> 15);
                v->svf_bp += (fc * hp) >> 15;
                v->svf_lp += (fc * v->svf_bp) >> 15;
                v->svf_lp = tc_clamp16(v->svf_lp);
                v->svf_bp = tc_clamp16(v->svf_bp);
                int32_t wt_s = (((v->svf_lp * v->env) >> 15) * vel_g) >> 16;
                sig_a = (((wt_s * bellows_g) >> 15) * tr_g) >> 15;
            } else if (topo == TOPO_ANALOG_BLEP) {
                int32_t db = (tc_sin_q15(v->lfo_ph[1], b->sin_tbl) * drift_amt) >> 15;
                int32_t dc = (tc_sin_q15(v->lfo_ph[2], b->sin_tbl) * drift_amt) >> 15;
                v->ph[0] += inc_eff + (uint32_t)((int32_t)(inc_eff >> 14) * (da + vib));
                v->ph[1] += inc_eff + det + (uint32_t)((int32_t)(inc_eff >> 14) * (db + vib));
                v->ph[2] += inc_eff - det + (uint32_t)((int32_t)(inc_eff >> 14) * (dc + vib));
                v->ph_sub += (inc_eff >> 1);
                int32_t s0 = tc_blep_saw(v->ph[0], v->dt20, v->blep_inv);
                int32_t s1 = tc_blep_saw(v->ph[1], v->dt20, v->blep_inv);
                int32_t s2 = tc_blep_saw(v->ph[2], v->dt20, v->blep_inv);
                uint32_t pw = 0x40000000u + ((uint32_t)mallet << 22);
                int32_t pls = (s0 - tc_blep_saw(v->ph[0] + pw, v->dt20, v->blep_inv)) >> 1;
                int32_t osc0 = s0 + (((pls - s0) * (mallet << 8)) >> 15);
                int32_t sub = (tc_sin_q15(v->ph_sub, b->sin_tbl) * (int32_t)v->v_sub_lvl) >> 7;
                int32_t raw = (osc0 + (s1 >> 1) + (s2 >> 1) + sub) >> 2;
                int32_t fc = fc_base + ((v->env * (46 + color)) >> 10);
                if (fc > 21000) fc = 21000;
                if (fc < 200) fc = 200;
                int32_t hp = raw - v->svf_lp - ((v->svf_bp * svf_q) >> 15);
                v->svf_bp += (fc * hp) >> 15;
                v->svf_lp += (fc * v->svf_bp) >> 15;
                v->svf_lp = tc_clamp16(v->svf_lp);
                v->svf_bp = tc_clamp16(v->svf_bp);
                int32_t sat = tc_softclip((v->svf_lp * (17500 + (v->groove ? 8000 : 1800))) >> 14);
                sig_a = (((sat * v->env) >> 15) * vel_g) >> 16;
                sig_a = (sig_a * tr_g) >> 15;
            } else if (topo == TOPO_VOCAL_CHOP) {
                /* 3-Formant Vocal Chop (F1, F2, F3 parallel SVF across 5 vowels, ZERO divides) */
                v->ph[0] += inc_eff + (uint32_t)((int32_t)(inc_eff >> 14) * (da + vib));
                v->ph_sub += (inc_eff >> 1);
                int32_t glot = (tc_sin_q15(v->ph[0], v_wta) >> 1) + (tc_sin_q15(v->ph[0], b->sin_tbl) >> 2);
                int32_t breath = ((tc_rng_step(&b->rng) >> 10) * (12 + (mallet >> 1))) >> 4;
                int32_t sub = (tc_sin_q15(v->ph_sub, b->sin_tbl) * (int32_t)v->v_sub_lvl) >> 8;
                int32_t exc = tc_clamp16(glot + breath);
                int32_t f1 = v->m_f[0], f2 = v->m_f[1], f3 = v->m_f[2], q = v->m_f[3];
                int32_t hp1 = exc - v->m_s1[0] - ((v->m_s2[0] * q) >> 15);
                v->m_s2[0] = tc_clamp16(v->m_s2[0] + ((f1 * hp1) >> 15));
                v->m_s1[0] = tc_clamp16(v->m_s1[0] + ((f1 * v->m_s2[0]) >> 15));
                int32_t hp2 = exc - v->m_s1[1] - ((v->m_s2[1] * q) >> 15);
                v->m_s2[1] = tc_clamp16(v->m_s2[1] + ((f2 * hp2) >> 15));
                v->m_s1[1] = tc_clamp16(v->m_s1[1] + ((f2 * v->m_s2[1]) >> 15));
                int32_t hp3 = exc - v->m_s1[2] - ((v->m_s2[2] * q) >> 15);
                v->m_s2[2] = tc_clamp16(v->m_s2[2] + ((f3 * hp3) >> 15));
                v->m_s1[2] = tc_clamp16(v->m_s1[2] + ((f3 * v->m_s2[2]) >> 15));
                int32_t vox = tc_softclip((v->m_s2[0] + ((v->m_s2[1] * 24000) >> 15) + ((v->m_s2[2] * 14000) >> 15) + (sub >> 1)) >> 1);
                int32_t vs = (((vox * v->env) >> 15) * vel_g) >> 16;
                sig_a = (((vs * bellows_g) >> 15) * tr_g) >> 15;
            } else {
                v->ph[0] += inc_eff;
                int32_t ex = 0;
                if (v->exc_cnt) {
                    int32_t ns = tc_rng_step(&b->rng);
                    v->exc_lp += ((ns - v->exc_lp) * lp_exc) >> 15;
                    int32_t thump = tc_sin_q15((uint32_t)v->exc_cnt * 12000000u, b->sin_tbl) >> 2;
                    ex = (((v->exc_lp * (24 + mallet)) >> 7) + ((thump * (140 - mallet)) >> 7));
                    ex = (ex * vel_g) >> 16;
                    v->exc_cnt--;
                }
                if (v->gate && at > 2048)
                    ex += ((tc_rng_step(&b->rng) >> 7) * (at >> 11)) >> 4;
                int32_t ms = 0;
                for (k = 0; k < 4; k++) {
                    int32_t mf = (v->m_f[k] * spd) >> 12;
                    v->m_s1[k] += (mf * v->m_s2[k]) >> 15;
                    v->m_s2[k] -= (mf * (v->m_s1[k] - ex)) >> 15;
                    v->m_s1[k] = (v->m_s1[k] * d[k]) >> 15;
                    v->m_s2[k] = (v->m_s2[k] * d[k]) >> 15;
                    ms += (v->m_s1[k] * mg[k]) >> 8;
                }
                int32_t body = (((tc_sin_q15(v->ph[0], b->sin_tbl) * v->env) >> 15) * vel_g) >> 16;
                sig_a = (((ms + (body >> 1)) >> 1) * tr_g) >> 15;
            }

            int32_t sig = sig_a;
            if (mix_b > 256) {
                int32_t bosc = tc_sin_q15(v->ph[0], v_wtb);
                int32_t sig_b = (((bosc * v->env) >> 15) * vel_g) >> 17;
                sig = ((sig_a * mix_a) + (sig_b * mix_b)) >> 15;
            }
            sig = (sig * (int32_t)v->v_trim_q8) >> 8;
            if (v->src == TC_SRC_LOOP) {
                int32_t sg = (v->take_id <= 1u) ? (int32_t)b->stem_g[0] : (int32_t)b->stem_g[1];
                sig = (sig * sg) >> 15;
            } else if (v->src == TC_SRC_ARP) {
                sig = (sig * (int32_t)b->stem_g[3]) >> 15;
            }

            int32_t pl = v->pan_l, pr = v->pan_r;
            if (topo == TOPO_TINE_EP && trem_depth > 0) {
                int32_t pm = (tr_lfo * trem_depth) >> 16;
                pl = tc_clamp16(24000 + pm);
                pr = tc_clamp16(24000 - pm);
            }
            out_l[s] = (int16_t)tc_clamp16((int32_t)out_l[s] + ((sig * pl) >> 16));
            out_r[s] = (int16_t)tc_clamp16((int32_t)out_r[s] + ((sig * pr) >> 16));
        }
    }

    /* Smart Auto-Sub-Bass (-1 OCT mono warm sine under TRIAD/WIDE chords) */
    if (b->sub_active) {
        int32_t sv = (int32_t)b->sub_vel * 256;
        uint32_t si = (uint32_t)(((uint64_t)b->sub_inc * (uint32_t)(spd > 0 ? spd : 0)) >> 12);
        for (s = 0; s < (int32_t)TC_CTL; s++) {
            if (b->sub_gate) {
                b->sub_env += 64;
                if (b->sub_env > 32767) b->sub_env = 32767;
            } else {
                b->sub_env = (b->sub_env * 32724) >> 15;
                if (b->sub_env < 12) { b->sub_active = 0; b->sub_env = 0; break; }
            }
            b->sub_ph += si;
            int32_t s1 = tc_sin_q15(b->sub_ph, b->sin_tbl);
            int32_t s2 = tc_sin_q15(b->sub_ph << 1, b->sin_tbl) >> 3;
            int32_t ss = ((((s1 + s2) * b->sub_env) >> 15) * sv) >> 18;
            out_l[s] = (int16_t)tc_clamp16((int32_t)out_l[s] + ss);
            out_r[s] = (int16_t)tc_clamp16((int32_t)out_r[s] + ss);
        }
    }

    if (b->thump_cnt) {
        for (s = 0; s < (int32_t)TC_CTL && b->thump_cnt; s++) {
            int32_t ns = tc_rng_step(&b->rng);
            b->thump_lp1 += ((ns - b->thump_lp1) * 1400) >> 15;
            b->thump_lp2 += ((b->thump_lp1 - b->thump_lp2) * 1100) >> 15;
            b->thump_ph += 11200000u;
            int32_t body = tc_sin_q15(b->thump_ph, b->sin_tbl) >> 2;
            int32_t env = (b->thump_cnt > 736u)
                ? (int32_t)((768u - b->thump_cnt) << 4)
                : (int32_t)b->thump_cnt;
            int32_t th = ((((b->thump_lp2 + body) * b->thump_amp) >> 15) * env) >> 10;
            out_l[s] = (int16_t)tc_clamp16((int32_t)out_l[s] + th);
            out_r[s] = (int16_t)tc_clamp16((int32_t)out_r[s] + th);
            b->thump_cnt--;
        }
    }
    *trem_ph_io = tph + (480000u << 5);
}

static void tc_synth_render(int16_t out_l[TC_CTL], int16_t out_r[TC_CTL], uint32_t phase_q16)
{
    uint32_t i;
    for (i = 0; i < TC_NVOICE; i++) {
        tc_voice_t *v = &tc_v[i];
        if (!v->active) continue;
        /* Live voices matching the active world track live knob changes smoothly */
        if (v->src != TC_SRC_LOOP && v->world_id == tc.world) {
            v->v_color  = tc.color;
            v->v_alive  = tc.alive;
            v->v_layer  = tc.layer;
            v->v_mallet = tc.mallet;
            v->v_trem   = tc.trem;
        }
        uint8_t gl = TC_WORLDS[v->world_id % TC_NWORLDS].glide;
        if (gl > 0u && (tc.play_mode == TC_PLAY_SINGLE || v->topo == TOPO_VOCAL_CHOP) && v->inc != v->target_inc) {
            int32_t diff = (int32_t)(v->target_inc - v->inc);
            int32_t sh = 2 + (gl >> 5);
            int32_t step = diff >> sh;
            if (step == 0) v->inc = v->target_inc;
            else v->inc = (uint32_t)((int32_t)v->inc + step);
        }
        if (v->topo == TOPO_VOCAL_CHOP) {
            /* 5-vowel morph Ah -> Eh -> Oh -> Oo -> Ee (COLOR + AT + optional groove) */
            static const int16_t VF1[5] = {3403, 2472, 2658, 1400, 1260};
            static const int16_t VF2[5] = {5077, 8548, 3914, 4054, 10620};
            static const int16_t VF3[5] = {11320, 11500, 11100, 10400, 13800};
            int32_t vm = ((int32_t)v->v_color * 32) + (tc.at_q15 >> 4)
                       + (v->groove ? ((int32_t)(phase_q16 >> 8) * 3) : 0);
            if (vm < 0) vm = 0;
            if (vm > 4095) vm = 4095;
            uint32_t idx = (uint32_t)(vm >> 10);
            if (idx > 3u) idx = 3u;
            int32_t fr = vm & 1023;
            v->m_f[0] = VF1[idx] + (((VF1[idx + 1u] - VF1[idx]) * fr) >> 10);
            v->m_f[1] = VF2[idx] + (((VF2[idx + 1u] - VF2[idx]) * fr) >> 10);
            v->m_f[2] = VF3[idx] + (((VF3[idx + 1u] - VF3[idx]) * fr) >> 10);
            int32_t q = 6600 + ((127 - (int32_t)v->v_mallet) * 34);
            if (q < 5600) q = 5600;
            if (q > 12400) q = 12400;
            v->m_f[3] = q;
        }
        if (v->topo == TOPO_ANALOG_BLEP) {
            uint32_t dt20 = v->inc >> 12;
            if (dt20 < 1u) dt20 = 1u;
            v->dt20 = dt20;
            v->blep_inv = (1u << 24) / dt20;
        }
    }
    if (tc_sub.active && tc_sub.inc != tc_sub.target_inc) {
        int32_t d = (int32_t)(tc_sub.target_inc - tc_sub.inc) >> 3;
        tc_sub.inc = d ? (uint32_t)((int32_t)tc_sub.inc + d) : tc_sub.target_inc;
    }

    tc_synth_blk_t blk;
    blk.at_q15 = tc.at_q15;
    blk.spd_q12 = tc_tape_speed_q12;
    blk.groove_mod = (int32_t)(65535u - ((phase_q16 * 2u) & 65535u)) >> 3;
    blk.rng = tc_synth_rng;
    blk.thump_cnt = tc_thump_cnt;
    blk.thump_amp = tc_thump_amp;
    blk.thump_lp1 = tc_thump_lp1;
    blk.thump_lp2 = tc_thump_lp2;
    blk.thump_ph = tc_thump_ph;
    blk.sub_active = tc_sub.active;
    blk.sub_gate = tc_sub.gate;
    blk.sub_vel = tc_sub.vel;
    blk.sub_ph = tc_sub.ph;
    blk.sub_inc = tc_sub.inc;
    blk.sub_env = tc_sub.env;
    blk.stem_g[0] = tc_stem_g[0]; blk.stem_g[1] = tc_stem_g[1];
    blk.stem_g[2] = tc_stem_g[2]; blk.stem_g[3] = tc_stem_g[3];
    blk.sin_tbl = TC_SIN;
    blk.wt_bank = cr_res_ok ? TC_WT : 0;
    blk.ks_buf = tc_ks_buf;
    blk.voices = tc_v;

    FM1_FAR(tc_synth_render_hot)(out_l, out_r, &blk, &tc_trem_ph);
    tc_synth_rng = blk.rng;
    tc_thump_cnt = blk.thump_cnt;
    tc_thump_lp1 = blk.thump_lp1;
    tc_thump_lp2 = blk.thump_lp2;
    tc_thump_ph  = blk.thump_ph;
    tc_sub.active = blk.sub_active;
    tc_sub.ph     = blk.sub_ph;
    tc_sub.env    = blk.sub_env;
}
