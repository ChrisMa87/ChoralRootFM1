/* SPDX-License-Identifier: GPL-3.0-only
 * TinyOS 6.5 — Real-Engine Bridge (Core 0)
 * Routes TinyOS musical play logic (SINGLE/TRIAD/OCT+5/WIDE/PROG, voice-leading,
 * SCALE LOCK, HOLD, velocity/aftertouch curves, Auto-Sub) directly to the real
 * synthesis engines: FM6 (DX7), P5 (Prophet-5), FMT (QUAD), VA, WHEEL, CZ-1. */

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

TC_AI int32_t tc_sin_q15(uint32_t ph32, const int16_t *tbl)
{
    uint32_t i = ph32 >> 24;
    uint32_t f = (ph32 >> 16) & 255u;
    int32_t a = tbl[i];
    int32_t b = tbl[(i + 1u) & 255u];
    return a + (((b - a) * (int32_t)f) >> 8);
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

TC_AI int32_t tc_clamp16(int32_t x)
{
    if (x > 32767) return 32767;
    if (x < -32768) return -32768;
    return x;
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

/* Note-inc table for Auto-Sub sine oscillator (-1 OCT mono sub) */
static const uint32_t TC_SUB_INC[48] = {
    795935u, 843264u, 893407u, 946532u, 1002816u, 1062446u, 1125622u, 1192555u,
    1263468u, 1338598u, 1418195u, 1502526u, 1591870u, 1686528u, 1786814u, 1893064u,
    2005631u, 2124892u, 2251245u, 2385111u, 2526937u, 2677196u, 2836391u, 3005051u,
    3183741u, 3373056u, 3573628u, 3786127u, 4011262u, 4249784u, 4502490u, 4770221u,
    5053874u, 5354393u, 5672781u, 6010102u, 6367482u, 6746112u, 7147257u, 7572255u,
    8022524u, 8499568u, 9004979u, 9540443u, 10107747u, 10708785u, 11345563u, 12020205u,
};

/* Base preset macro snapshot so K1/K2/EDIT apply clean offsets */
static int16_t tc_base_e[8];
static int16_t tc_base_rel;
static int16_t tc_base_atk;
static int16_t tc_base_qfreq;
static uint8_t tc_active_world = 0xFFu;
static int32_t tc_trim_cur_q8 = 256;
static int32_t tc_trim_tgt_q8 = 256;
static uint8_t tc_xfade_fade;    /* short click-free 6 ms gain fade on preset switch */
static uint8_t tc_xfade_pending;
static uint8_t tc_xfade_world;
static int16_t tc_vl_centroid;

/* Lightweight note tracker for clean key-up & stem-mute release */
static uint8_t tc_key_held_mask[27];
static uint8_t tc_key_notes[27][6];
static uint8_t tc_key_nn[27];
static uint8_t tc_src_notes[4][12];
static uint8_t tc_src_nn[4];

static struct {
    uint8_t  active;
    uint8_t  gate;
    uint8_t  vel;
    uint32_t ph;
    uint32_t inc;
    uint32_t target_inc;
    int32_t  env;
} tc_sub;

static int32_t tc_eng_mid[TC_CTL];

static void tc_src_track_add(uint8_t src, uint8_t note)
{
    if (src >= 4u) return;
    uint32_t i;
    for (i = 0; i < tc_src_nn[src]; i++)
        if (tc_src_notes[src][i] == note) return;
    if (tc_src_nn[src] < 12u)
        tc_src_notes[src][tc_src_nn[src]++] = note;
}

static void tc_src_track_rem(uint8_t src, uint8_t note)
{
    if (src >= 4u) return;
    uint32_t i, w = 0;
    for (i = 0; i < tc_src_nn[src]; i++)
        if (tc_src_notes[src][i] != note)
            tc_src_notes[src][w++] = tc_src_notes[src][i];
    tc_src_nn[src] = (uint8_t)w;
}

static void tc_synth_all_off_src(uint8_t src_mask)
{
    uint32_t s, i;
    for (s = 0; s < 4u; s++) {
        if (!((src_mask >> s) & 1u)) continue;
        for (i = 0; i < tc_src_nn[s]; i++)
            trk_note_off(&trk[0], tc_src_notes[s][i]);
        tc_src_nn[s] = 0;
    }
    if (src_mask & (1u << TC_SRC_LIVE)) {
        memset(tc_key_held_mask, 0, sizeof tc_key_held_mask);
        memset(tc_key_nn, 0, sizeof tc_key_nn);
    }
}

static void tc_synth_all_off(void)
{
    tc_synth_all_off_src(0x0Fu);
    trk_all_off(&trk[0]);
    tc_sub.gate = 0;
}

static void tc_synth_load_preset_now(uint8_t widx)
{
    uint8_t wi = (uint8_t)(widx % TC_NWORLDS);
    const tc_world_t *w = &TC_WORLDS[wi];
    track_t *t = &trk[0];
    const engine_t *en = ENGINES[w->eng_id];
    const preset_t *pr = 0;
    uint32_t i;

    trk_all_off(t);
    memset(tc_src_nn, 0, sizeof tc_src_nn);
    memset(tc_key_nn, 0, sizeof tc_key_nn);

    t->eng_req = w->eng_id;
    t->engine  = w->eng_id;
    eng_state_clear(0);
    t->preset  = w->eng_preset;
    t->xf_on = 0; t->xf = 0; t->nmono = 0; t->mono_note = 0; t->xp_n = 0;

    /* Reset track parameters cleanly before loading preset */
    memset(t->p, 0, sizeof t->p);
    t->p[P_LEVEL] = 104;
    t->p[P_VOICE] = V_POLY;
    t->p[P_ATK]   = 0;
    t->p[P_DEC]   = 70;
    t->p[P_SUS]   = 127;
    t->p[P_REL]   = 48;
    t->p[P_DIST]  = 0;
    t->p[P_CHOR]  = 0;
    t->p[P_DLY]   = 0;
    t->p[P_REV]   = 0;
    t->p[P_DETUNE]= 40;
    t->at = 0;

    if (w->eng_badge == TC_ENG_DX7) {
        /* User DX7 slot (33..40) from tc_dx7_slots[0..7] */
        uint8_t v[FP_SIZE + 1u];
        uint8_t slot = (uint8_t)(w->eng_preset % TC_DX7_NSLOTS);
        memcpy(fm6_fn[0], FM6_FNDEF, FM6_NFN);
        fm6_unpack(tc_dx7_slots[slot], v);
        fm6_put_patch(0, v, 1);
    } else if (en && en->presets && w->eng_preset < en->npresets) {
        pr = eng_preset(en, w->eng_preset);
        for (i = 0; i < 8u; i++) t->p[P_E0 + i] = pr->e[i];
        t->p[P_ATK] = pr->env[0];
        t->p[P_DEC] = pr->env[1];
        t->p[P_SUS] = pr->env[2];
        t->p[P_REL] = pr->env[3];
        if (w->eng_id == ENGI_FM6) {
            memcpy(fm6_fn[0], FM6_FNDEF, FM6_NFN);
            fm6_blob_preset(t, w->eng_preset);
        } else if (w->eng_id == ENGI_PROPHET) {
            p5_blob_preset(t, w->eng_preset);
            /* Always allow polyphonic chords on TinyOS unless user plays SINGLE */
            t->p[P_VOICE] = V_POLY;
        } else if (w->eng_id == ENGI_VA) {
            va_blob_preset(t, w->eng_preset);
        } else if (w->eng_id == ENGI_QUAD) {
            quad_blob_preset(t, w->eng_preset);
            tc_base_qfreq = quad_patch[0][QP_FREQ];
        } else if (w->eng_id == ENGI_CZ) {
            cz_blob_preset(t, w->eng_preset);
        }
    }

    for (i = 0; i < 8u; i++) tc_base_e[i] = t->p[P_E0 + i];
    tc_base_atk = t->p[P_ATK];
    tc_base_rel = t->p[P_REL];
    tc_active_world = wi;
    tc_trim_tgt_q8 = (int32_t)w->trim_q8;
    if (tc_trim_cur_q8 <= 0) tc_trim_cur_q8 = tc_trim_tgt_q8;
}

static void tc_synth_load_preset(uint8_t widx)
{
    tc_xfade_world = (uint8_t)(widx % TC_NWORLDS);
    tc_xfade_fade = 6u; /* ~4.4 ms soft fade-out before switching engine */
    tc_xfade_pending = 1u;
}

static void tc_synth_init(void)
{
    memset(&tc_sub, 0, sizeof tc_sub);
    memset(tc_key_held_mask, 0, sizeof tc_key_held_mask);
    memset(tc_key_nn, 0, sizeof tc_key_nn);
    memset(tc_src_nn, 0, sizeof tc_src_nn);
    tc_vl_centroid = 64;
    tc_xfade_fade = 0;
    tc_xfade_pending = 0;
    cr_touch_mode = CR_TOUCH_VEL;
    cr_touch_vsens = 0;
    cr_touch_atsens = 0;
    song.g[G_BPM] = (int16_t)(tc.int_bpm ? tc.int_bpm : 120u);
    song.g[G_TUNE] = 0;
    tc_synth_load_preset_now(tc.world);
}

/* Map TinyOS live macros (K1 COLOR, K2 ALIVE, EDIT K1 ENV, EDIT K2 RES, AT) directly onto active engine */
static void tc_synth_apply_live_macros(void)
{
    track_t *t = &trk[0];
    int32_t d_col = (int32_t)tc.color - 64;     /* -64..+63 */
    int32_t alv   = (int32_t)tc.alive;          /*   0..127 */
    int32_t d_env = (int32_t)tc.layer - 64;     /* -64..+63 */
    int32_t d_res = (int32_t)tc.mallet - 64;    /* -64..+63 */
    int32_t at7   = (int32_t)(tc.at_q15 >> 8);  /*   0..127 */

    t->at = (uint8_t)(at7 > 127 ? 127 : (at7 < 0 ? 0 : at7));
    /* Subtle analog pitch breathing from ALIVE on all engines (P_LD_PIT) */
    t->p[P_LD_PIT] = (int16_t)((alv * 3) >> 5);
    t->p[P_LRATE]  = (int16_t)(38 + (tc.trem >> 1));
    t->p[P_LWAVE]  = 0; /* sine */
    t->p[P_LD_AMP] = (int16_t)((tc.trem * 3) >> 2);

    switch (t->engine) {
    case ENGI_PROPHET:
        t->p[P_E0] = (int16_t)clamp(tc_base_e[0] + d_col, -63, 63);      /* CUT */
        t->p[P_E1] = (int16_t)clamp(tc_base_e[1] + d_res, -63, 63);      /* RES */
        break;
    case ENGI_FM6:
        t->p[P_E2] = (int16_t)clamp(tc_base_e[2] + (d_col >> 1), -36, 36); /* MLVL brightness */
        t->p[P_E6] = (int16_t)clamp(tc_base_e[6] + (alv >> 2), 0, 127);    /* DTUN carriers */
        t->p[P_E4] = (int16_t)clamp(tc_base_e[4] + (d_env >> 1), -64, 63); /* MEG mod env time */
        t->p[P_E1] = (int16_t)clamp(tc_base_e[1] + (d_res >> 4), -7, 7);   /* FB grit */
        break;
    case ENGI_VA:
        t->p[P_E0] = (int16_t)clamp(tc_base_e[0] + d_col, 0, 127);       /* CUT */
        t->p[P_E1] = (int16_t)clamp(tc_base_e[1] + d_res, 0, 127);       /* RES */
        t->p[P_E5] = (int16_t)clamp(tc_base_e[5] + (alv >> 1), 0, 127);  /* DTN */
        t->p[P_E7] = (int16_t)clamp(tc_base_e[7] + d_env, 0, 127);       /* REL */
        break;
    case ENGI_QUAD:
        quad_patch[0][QP_FREQ] = (int16_t)clamp(tc_base_qfreq + (d_col * 100), 0, 12700);
        t->p[P_E5] = (int16_t)clamp(tc_base_e[5] + (alv >> 1), 0, 127);  /* DTUNE */
        t->p[P_E6] = (int16_t)clamp(tc_base_e[6] + d_res, 0, 127);       /* FDBK */
        break;
    case 7u: /* WHEEL */
        t->p[P_E3] = (int16_t)clamp(tc_base_e[3] + (d_col >> 3), -8, 8); /* TOP drawbars */
        t->p[P_E6] = (int16_t)clamp(tc_base_e[6] + d_res, 0, 127);       /* DRV */
        t->p[P_E7] = (int16_t)(alv >= 86 ? 2 : (alv >= 34 ? 1 : 0));     /* ROTR */
        break;
    case ENGI_CZ:
        t->p[P_ED_FLT] = (int16_t)clamp(d_col, -64, 63);
        t->p[P_REL] = (int16_t)clamp(tc_base_rel + d_env, 0, 127);
        break;
    default:
        break;
    }
}

static void tc_synth_hold_off(void)
{
    uint32_t k, j, any_phys = 0;
    tc.hold_on = 0;
    tc.hold_key_mask = 0;
    for (k = 0; k < 27u; k++) {
        if (!tc_key_held_mask[k] && tc_key_nn[k]) {
            for (j = 0; j < tc_key_nn[k]; j++) {
                uint8_t n = tc_key_notes[k][j];
                trk_note_off(&trk[0], n);
                tc_src_track_rem(TC_SRC_LIVE, n);
                tc_looper_rec_note(n, 0, 0);
            }
            tc_key_nn[k] = 0;
        }
        if (tc_key_held_mask[k]) any_phys = 1;
    }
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

static void tc_synth_note_on_src(uint8_t note, uint8_t vel, uint8_t src)
{
    if (note < 12u || note > 116u) return;
    uint8_t v = vel ? vel : 96u;
    if (src == TC_SRC_LOOP && (tc.stem_mute & 3u) == 3u) return;
    if (src == TC_SRC_ARP && (tc.stem_mute & 8u)) return;
    trk_note_on(&trk[0], note, v);
    tc_src_track_add(src, note);
}

static void tc_synth_note_on_world(uint8_t note, uint8_t vel, uint8_t src, uint8_t world_id,
                                   uint8_t c, uint8_t al, uint8_t la, uint8_t ma, uint8_t tr)
{
    (void)world_id; (void)c; (void)al; (void)la; (void)ma; (void)tr;
    tc_synth_note_on_src(note, vel, src);
}

static void tc_synth_note_off_src(uint8_t note, uint8_t src)
{
    trk_note_off(&trk[0], note);
    tc_src_track_rem(src, note);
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
    int8_t  semi;
    uint8_t qual;
} tc_prog_step_t;

static const char *const TC_PROG_NAMES[TC_PROG_COUNT] = {
    "ACTUAL LIFE", "UK GARAGE", "NEO SOUL", "MELANCHOLIA",
    "SUNSET HS", "AMBIENT DRF", "CINEMA FELT", "DUSTY LOFI"
};
static const tc_prog_step_t TC_PROGS[TC_PROG_COUNT][4] = {
    {{9, 1}, {5, 0}, {0, 0}, {7, 3}},
    {{0, 1}, {10, 0}, {8, 0}, {7, 3}},
    {{2, 1}, {7, 2}, {0, 0}, {9, 2}},
    {{0, 1}, {8, 0}, {3, 0}, {10, 0}},
    {{5, 0}, {7, 0}, {4, 1}, {9, 1}},
    {{0, 0}, {7, 0}, {5, 0}, {2, 1}},
    {{9, 1}, {4, 0}, {5, 0}, {7, 3}},
    {{2, 1}, {10, 2}, {0, 0}, {8, 0}},
};

static uint8_t tc_vel_apply(uint8_t vel)
{
    uint32_t v = vel > 127u ? 127u : vel;
    if (tc.vel_curve == 0u) {
        uint32_t d = 127u - v;
        return (uint8_t)((127u * 127u - d * d) / 127u);
    }
    if (tc.vel_curve == 2u)
        return (uint8_t)((v * v) / 127u);
    return (uint8_t)v;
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

static void tc_synth_trigger_chord_vl(int32_t root, uint8_t qual, uint8_t vel,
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
        root = (m / 12) * 12 + (int32_t)tc.key_root + (int32_t)sc[W_DEG[m % 12]] + (int32_t)tc.octave * 12;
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
        for (i = 0; i < tc_src_nn[TC_SRC_LIVE]; i++) {
            uint8_t n = tc_src_notes[TC_SRC_LIVE][i];
            trk_note_off(&trk[0], n);
            tc_looper_rec_note(n, 0, 0);
        }
        tc_src_nn[TC_SRC_LIVE] = 0;
        memset(tc_key_nn, 0, sizeof tc_key_nn);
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
        for (i = 0; i < 7u; i++) if (sc[i] == pc_rel) { deg = (int32_t)i; break; }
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
            tc_synth_trigger_chord_vl(root, ps->qual, vel, chord_n, &n_notes, &qname);
        } else {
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
        for (i = 0; i < 7u; i++) if (sc[i] == pc_rel) { deg = (int32_t)i; break; }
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
        tc_synth_trigger_chord_vl(root, qual, vel, chord_n, &n_notes, &qname);
    }

    tc_set_chord_label((uint8_t)root, qname);
    if (tc.auto_sub && (tc.play_mode == TC_PLAY_TRIAD || tc.play_mode == TC_PLAY_WIDE ||
                        (tc.play_mode == TC_PLAY_PROG && is_prog_chord))) {
        int32_t sn = root - 12;
        if (sn < 28) sn = 28;
        if (sn > 47) sn = 47;
        tc_sub.target_inc = TC_SUB_INC[sn];
        if (!tc_sub.active) tc_sub.inc = tc_sub.target_inc;
        tc_sub.active = 1;
        tc_sub.gate = 1;
        tc_sub.vel = vel ? vel : 96u;
    }
    if (tc.arp_on && n_notes) {
        tc_arp_set_chord(chord_n, vel, n_notes);
        return;
    }

    if (key < 27u) tc_key_nn[key] = 0;
    for (i = 0; i < n_notes; i++) {
        uint8_t vv = (uint8_t)(i == 0u ? vel : (vel * 224u) >> 8);
        if (vv < 18u) vv = 18u;
        tc_synth_note_on_src(chord_n[i], vv, TC_SRC_LIVE);
        if (key < 27u && tc_key_nn[key] < 6u)
            tc_key_notes[key][tc_key_nn[key]++] = chord_n[i];
        tc_looper_rec_note(chord_n[i], vv, 1);
    }
}

static void tc_synth_key_up(uint8_t key)
{
    uint32_t i, any = 0;
    if (key < 27u) tc_key_held_mask[key] = 0;
    if (tc.hold_on) return;
    if (key < 27u) {
        for (i = 0; i < tc_key_nn[key]; i++) {
            uint8_t n = tc_key_notes[key][i];
            trk_note_off(&trk[0], n);
            tc_src_track_rem(TC_SRC_LIVE, n);
            tc_looper_rec_note(n, 0, 0);
        }
        tc_key_nn[key] = 0;
    }
    for (i = 0; i < 27u; i++) if (tc_key_held_mask[i]) { any = 1; break; }
    if (!any) { tc_arp_clear(); tc_sub.gate = 0; }
}

static void tc_prog_bar_tick(void)
{
    static const uint8_t SLOT_TO_KEY[4] = {7u, 9u, 11u, 12u};
    if (!tc_clk.bar_start) return;
    if (tc.play_mode != TC_PLAY_PROG || !tc.hold_on || !tc.prog_auto_step) return;
    if (!tc_clk.playing && !tc.groove_playing) return;
    uint8_t nxt = (uint8_t)((tc.prog_step_cur + 1u) & 3u);
    tc_synth_all_off_src(1u << TC_SRC_LIVE);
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
        case TC_EV_PRESET_LOAD:   tc_synth_load_preset(ev.key); break;
        case TC_EV_PANIC:
        case TC_EV_WORLD_RESET:
            tc.hold_on = 0;
            tc.hold_key_mask = 0;
            tc.stem_mute = 0;
            tc_sub.gate = 0;
            tc_arp_clear();
            tc_synth_all_off();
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

static void tc_synth_render(int16_t out_l[TC_CTL], int16_t out_r[TC_CTL], uint32_t phase_q16)
{
    uint32_t i;
    (void)phase_q16;

    /* Click-free 6 ms fade-out/swap when changing presets */
    if (tc_xfade_pending && tc_xfade_fade > 0u) {
        tc_xfade_fade--;
        if (tc_xfade_fade == 0u) {
            tc_synth_load_preset_now(tc_xfade_world);
            tc_xfade_pending = 0u;
        }
    }

    song.g[G_BPM] = (int16_t)(tc_clk.bpm_display ? tc_clk.bpm_display : 120u);
    tc_synth_apply_live_macros();

    engine_block(&trk[0]);
    mod_begin(&trk[0]);
    (void)track_render(&trk[0], tc_eng_mid, TC_CTL);
    mod_end(&trk[0]);

    /* Smooth trim ramp */
    if (tc_trim_cur_q8 != tc_trim_tgt_q8) {
        int32_t d = tc_trim_tgt_q8 - tc_trim_cur_q8;
        tc_trim_cur_q8 += (d > 0) ? ((d + 3) >> 2) : ((d - 3) >> 2);
    }

    int32_t fade_q12 = tc_xfade_pending ? ((int32_t)tc_xfade_fade * 682) : 4096;
    int32_t g_q8 = (tc_trim_cur_q8 * fade_q12) >> 12;
    int32_t spd = tc_tape_speed_q12;
    if (spd < 0) spd = 0;

    for (i = 0; i < TC_CTL; i++) {
        int32_t mid = tc_eng_mid[i];
        int32_t side = part_side_on ? part_side[i] : 0;
        int32_t ml = ((mid - side) * g_q8) >> 8;
        int32_t mr = ((mid + side) * g_q8) >> 8;
        if (tc_sub.active) {
            if (tc_sub.gate) {
                tc_sub.env += 64;
                if (tc_sub.env > 32767) tc_sub.env = 32767;
            } else {
                tc_sub.env = (tc_sub.env * 32724) >> 15;
                if (tc_sub.env < 12) { tc_sub.active = 0; tc_sub.env = 0; }
            }
            if (tc_sub.inc != tc_sub.target_inc) {
                int32_t dd = (int32_t)(tc_sub.target_inc - tc_sub.inc) >> 3;
                tc_sub.inc = dd ? (uint32_t)((int32_t)tc_sub.inc + dd) : tc_sub.target_inc;
            }
            tc_sub.ph += (uint32_t)(((uint64_t)tc_sub.inc * (uint32_t)spd) >> 12);
            int32_t s1 = osc_sine(tc_sub.ph);
            int32_t ss = ((((s1 * tc_sub.env) >> 15) * ((int32_t)tc_sub.vel * 256)) >> 17);
            ml += ss;
            mr += ss;
        }
        out_l[i] = (int16_t)tc_clamp16(ml);
        out_r[i] = (int16_t)tc_clamp16(mr);
    }
}
