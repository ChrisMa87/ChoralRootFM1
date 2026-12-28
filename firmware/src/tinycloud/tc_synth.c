/* SPDX-License-Identifier: GPL-3.0-only
 * TinyOS 3.1 — Core 0 Dual-Layer Organic Fixed-Point Synth (8 voices)
 * Layer A (Body/Tactile): Modal/Felt Resonator + Vibraphone Motor Tremolo
 * Layer B (Bed/Warmth): Detuned Tape Swarm + Sub + Optional 2-Band Formant Choir
 * Hot 32-sample inner loop lives in .rhot.tc (RAMTEXT, zero XIP calls, zero divides). */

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

TC_AI int32_t tc_sin_q15(uint32_t ph32, const int16_t *sin_tbl)
{
    uint32_t i = ph32 >> 24;
    uint32_t f = (ph32 >> 16) & 255u;
    int32_t a = sin_tbl[i];
    int32_t b = sin_tbl[(i + 1u) & 255u];
    return a + (((b - a) * (int32_t)f) >> 8);
}

/* Soft analog cubic saturation in Q15 (shift-based approximation: x - (x^3 * 21845 >> 31), ZERO divides!) */
TC_AI int32_t tc_softclip(int32_t x)
{
    if (x > 32767) return 32767;
    if (x < -32767) return -32767;
    int32_t t = (x * x) >> 15;
    int32_t x3 = (x * t) >> 15;
    int32_t y = x - ((x3 * 10923) >> 15); /* ~x - x^3/3 */
    return (y * 3) >> 1;
}

TC_AI int32_t tc_clamp16(int32_t x)
{
    if (x > 32767) return 32767;
    if (x < -32768) return -32768;
    return x;
}

/* Voice structure (8 voices) */
typedef struct {
    uint8_t  active;
    uint8_t  gate;
    uint8_t  note;
    uint8_t  owner_key;    /* 0..26 panel key, or 0xFF for MIDI/loop/arp */
    uint8_t  src;          /* TC_SRC_LIVE / LOOP / ARP / MIDI */
    uint8_t  vel;          /* 1..127 */
    uint8_t  stage;        /* 0=off, 1=attack, 2=sustain/decay, 3=release */
    uint8_t  pad;
    uint16_t delay_samp;   /* organic strum delay */
    uint32_t age;
    int32_t  env;          /* 0..32767 */
    uint32_t ph[3];        /* Layer B oscillators + Layer A fundamental */
    uint32_t ph_sub;       /* Layer B sub-octave */
    uint32_t inc;          /* base phase inc */
    uint32_t lfo_ph[3];    /* incommensurable drift LFOs */
    /* Layer A: Modal / Felt Resonator */
    int32_t  m_s1[3], m_s2[3];
    int32_t  m_f[3];
    uint16_t exc_cnt;
    int32_t  exc_lp;
    /* Layer B: 2-pole SVF + 2-band Formant Choir */
    int32_t  svf_lp, svf_bp;
    int32_t  fm1_lp, fm1_bp;
    int32_t  fm2_lp, fm2_bp;
    int16_t  pan_l, pan_r; /* Q15 */
} tc_voice_t;

typedef struct {
    int32_t  color;
    int32_t  alive;
    int32_t  layer;        /* 0..127 (A <-> B crossfade) */
    int32_t  mallet;       /* 0..127 (felt <-> glass) */
    int32_t  trem;         /* 0..127 (vibraphone motor tremolo) */
    int32_t  at_q15;       /* 0..32767 */
    int32_t  spd_q12;      /* 0..4096 tape stop inertia */
    int32_t  groove_mod;   /* DEEP PULSE beat-synced SVF mod */
    int32_t  mode_decay[3];
    int32_t  mode_gain[3];
    int32_t  env_atk;
    int32_t  env_rel;
    int32_t  sub_lvl;
    uint8_t  formant_choir;
    uint8_t  groove;
    uint16_t pad;
    uint32_t rng;
    uint16_t thump_cnt;
    int32_t  thump_amp;
    int32_t  thump_lp1;
    int32_t  thump_lp2;
    uint32_t thump_ph;
    const int16_t *sin_tbl;
    tc_voice_t *voices;
} tc_synth_blk_t;

static tc_voice_t tc_v[TC_NVOICE];
static uint32_t tc_voice_age;
static uint32_t tc_synth_rng = 0x51A9F321u;
static uint32_t tc_trem_ph;
static uint8_t  tc_key_held_mask[27];
static int16_t  tc_vl_centroid;
static uint16_t tc_thump_cnt;
static int32_t  tc_thump_amp;
static int32_t  tc_thump_lp1;
static int32_t  tc_thump_lp2;
static uint32_t tc_thump_ph;

TC_AI int32_t tc_rng_step(uint32_t *st)
{
    uint32_t r = *st;
    r ^= r << 13;
    r ^= r >> 17;
    r ^= r << 5;
    *st = r;
    return (int32_t)(r & 65535u) - 32768;
}

static void tc_synth_init(void)
{
    memset(tc_v, 0, sizeof tc_v);
    memset(tc_key_held_mask, 0, sizeof tc_key_held_mask);
    tc_trem_ph = 0;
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
    if (!any_phys) tc_arp_clear();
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

/* Musical voice stealing: protects active TC_SRC_LOOP & lowest bass foundation */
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

static void tc_trigger_voice_src(uint8_t note, uint8_t vel, uint8_t owner_key, uint8_t src,
                                 uint16_t delay_samp, uint8_t slot_idx)
{
    const tc_world_t *w = &TC_WORLDS[tc.world % TC_NWORLDS];
    tc_voice_t *v = tc_alloc_voice(src);
    uint32_t n = note > 120u ? 120u : (note < 12u ? 12u : note);
    uint32_t k;

    v->active = 1;
    v->gate = 1;
    v->note = (uint8_t)n;
    v->owner_key = owner_key;
    v->src = src;
    v->vel = vel ? vel : 96u;
    v->stage = 1;
    v->delay_samp = delay_samp;
    v->age = ++tc_voice_age;
    v->env = 0;
    v->inc = TC_NOTE_INC[n];
    /* Shorter, crisper exciter as MALLET increases */
    v->exc_cnt = (uint16_t)(160u + ((127u - tc.mallet) * 3u));
    v->exc_lp = 0;
    v->svf_lp = v->svf_bp = 0;
    v->fm1_lp = v->fm1_bp = 0;
    v->fm2_lp = v->fm2_bp = 0;
    v->ph[0] = slot_idx * 400000000u;
    v->ph[1] = v->ph[0] + 130000000u;
    v->ph[2] = v->ph[0] + 290000000u;
    v->ph_sub = 0;
    v->lfo_ph[0] = tc_synth_rng;
    v->lfo_ph[1] = tc_synth_rng * 3u + 17u;
    v->lfo_ph[2] = tc_synth_rng * 7u + 91u;

    uint32_t base_f = (uint32_t)TC_MODAL_F[n];
    for (k = 0; k < 3u; k++) {
        uint32_t mf = (base_f * w->mode_ratio[k]) >> 8;
        if (mf > 24000u) mf = 24000u;
        if (mf < 24u) mf = 24u;
        v->m_f[k] = (int32_t)mf;
        v->m_s1[k] = 0;
        v->m_s2[k] = 0;
    }

    static const int16_t PAN_L[8] = {29500, 18500, 26500, 16500, 24500, 20500, 28000, 19500};
    static const int16_t PAN_R[8] = {18500, 29500, 20500, 28500, 22500, 27500, 19500, 28000};
    uint32_t pi = (slot_idx + v->age) & 7u;
    v->pan_l = PAN_L[pi];
    v->pan_r = PAN_R[pi];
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

static void tc_synth_key_down(uint8_t key, uint8_t vel)
{
    int32_t root = 53 + (int32_t)key + (int32_t)tc.octave * 12;
    uint8_t chord_n[6];
    uint8_t n_notes = 0;
    uint32_t i, j, phys_any = 0;
    const char *qname = 0;
    if (root < 24) root = 24;
    if (root > 108) root = 108;

    for (i = 0; i < 27u; i++) if (tc_key_held_mask[i]) { phys_any = 1; break; }
    if (tc.hold_on && !phys_any) {
        /* Seamlessly hand off previously latched HOLD chord to the new press */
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
    } else if (tc.play_mode == TC_PLAY_OCT5) {
        static const int8_t OCT5[3] = {-12, 0, 7};
        for (i = 0; i < 3u; i++) {
            int32_t mn = root + OCT5[i];
            if (mn >= 18 && mn <= 116) chord_n[n_notes++] = (uint8_t)mn;
        }
        qname = "O+5";
    } else {
        /* TC_PLAY_CHORD: ALWAYS rooted on exact pressed key — NEVER shifts root! */
        const uint8_t *sc = tc.key_minor ? TC_SCALE_MIN : TC_SCALE_MAJ;
        uint32_t pc_rel = (uint32_t)((root - (int32_t)tc.key_root + 120) % 12);
        int32_t deg = -1;
        uint8_t qual = tc.key_minor ? 1u : 0u; /* 0=maj, 1=min, 2=dom, 3=hdim */
        for (i = 0; i < 7u; i++) {
            if (sc[i] == pc_rel) { deg = (int32_t)i; break; }
        }
        if (deg >= 0) {
            if (!tc.key_minor) {
                if (deg == 0 || deg == 3) qual = 0u;
                else if (deg == 4)        qual = 2u;
                else if (deg == 6)        qual = 3u;
                else                      qual = 1u;
            } else {
                if (deg == 0 || deg == 3 || deg == 4) qual = 1u;
                else if (deg == 1)                    qual = 3u;
                else                                  qual = 0u;
            }
        }

        /* Velocity-Harmonie-Bloom: soft=triad, mid=M7/m9/9, loud=9/11 extensions */
        static const uint8_t IV_SOFT[4][2] = {{4, 7}, {3, 7}, {4, 7}, {3, 6}};
        static const uint8_t IV_MID[4][3]  = {{4, 7, 11}, {3, 10, 14}, {4, 10, 14}, {3, 6, 10}};
        static const uint8_t IV_LOUD[4][4] = {{4, 7, 11, 14}, {3, 10, 14, 17}, {4, 10, 14, 17}, {3, 6, 10, 17}};
        static const char *const Q_SOFT[4] = {"M", "m", "M", "m5b"};
        static const char *const Q_MID[4]  = {"M7", "m9", "9", "m7b5"};
        static const char *const Q_LOUD[4] = {"M9", "m11", "9/11", "m11"};
        const uint8_t *iv;
        uint32_t n_up;
        if (vel < 60u) {
            iv = IV_SOFT[qual]; n_up = 2u; qname = Q_SOFT[qual];
        } else if (vel < 100u) {
            iv = IV_MID[qual];  n_up = 3u; qname = Q_MID[qual];
        } else {
            iv = IV_LOUD[qual]; n_up = 4u; qname = Q_LOUD[qual];
        }

        chord_n[n_notes++] = (uint8_t)root;

        /* Pianist voice-leading: minimize motion of upper voices around previous centroid */
        int32_t tgt = (tc_vl_centroid > 0) ? (int32_t)tc_vl_centroid : (root + 12);
        static const int8_t OCT_TRY[4] = {-12, 0, 12, 24};
        for (i = 0; i < n_up; i++) {
            int32_t pc = (int32_t)(iv[i] % 12u);
            int32_t best_n = -1;
            int32_t best_d = 999;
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

        /* Sort upper voices ascending for natural pianist strum */
        for (i = 2u; i < n_notes; i++) {
            uint8_t tmp = chord_n[i];
            j = i;
            while (j > 1u && chord_n[j - 1u] > tmp) {
                chord_n[j] = chord_n[j - 1u];
                j--;
            }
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
    }

    tc_set_chord_label((uint8_t)root, qname);
    if (tc.arp_on && n_notes) {
        tc_arp_set_chord(chord_n, vel, n_notes);
        return;
    }

    static const uint16_t STRUM_NORM[5] = {0, 260, 560, 900, 1260};
    static const uint16_t STRUM_WIDE[5] = {0, 400, 860, 1380, 1940};
    const uint16_t *strum = (vel >= 100u) ? STRUM_WIDE : STRUM_NORM;
    for (i = 0; i < n_notes; i++) {
        uint8_t vv = (uint8_t)(i == 0u ? vel : (vel * 220u) >> 8);
        if (vv < 18u) vv = 18u;
        uint16_t ds = (n_notes == 1u) ? 0u : strum[i < 5u ? i : 4u];
        tc_trigger_voice_src(chord_n[i], vv, key, TC_SRC_LIVE, ds, (uint8_t)i);
        tc_looper_rec_note(chord_n[i], vv, 1);
    }
}

static void tc_synth_key_up(uint8_t key)
{
    uint32_t i, any = 0, any_rel = 0;
    uint8_t max_v = 0;
    if (key < 27u) tc_key_held_mask[key] = 0;
    if (tc.hold_on) return; /* Smart Chord-Hold keeps voices & arp latched */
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
    if (!any) tc_arp_clear();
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
            tc_arp_clear();
            tc_synth_all_off_src((1u << TC_SRC_LIVE) | (1u << TC_SRC_ARP) | (1u << TC_SRC_MIDI));
            break;
        case TC_EV_LOOP_REC_TAP:     tc_looper_rec_tap(); break;
        case TC_EV_LOOP_CLEAR:       tc_looper_clear(); break;
        case TC_EV_LOOP_PLAY_TAP:    tc_looper_play_tap(); break;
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

/* HOT RAMTEXT DUAL-LAYER INNER LOOP: ZERO XIP calls, ZERO divides! */
static TC_HOT_TC void tc_synth_render_hot(int16_t out_l[TC_CTL], int16_t out_r[TC_CTL],
                                          tc_synth_blk_t *b, uint32_t *trem_ph_io)
{
    int32_t color = b->color;
    int32_t alive = b->alive;
    int32_t mallet = b->mallet;
    int32_t at = b->at_q15;
    int32_t spd = b->spd_q12;
    int32_t mix_b = (b->layer << 8) + (at >> 3); /* aftertouch warms in Layer B */
    if (mix_b > 32767) mix_b = 32767;
    int32_t mix_a = 32767 - (mix_b >> 1);
    int32_t tone = (color << 8) + (at >> 2);
    if (tone > 32767) tone = 32767;
    int32_t trem_depth = (b->trem << 7) + (at >> 4);
    if (trem_depth > 28000) trem_depth = 28000;
    uint32_t tph = *trem_ph_io;
    uint32_t tinc = 480000u + (uint32_t)(b->trem * 2200);
    int32_t i, s;

    /* Precompute Layer A modal damping & gains */
    int32_t at_sus = at >> 11;
    int32_t d0 = b->mode_decay[0] + at_sus; if (d0 > 32764) d0 = 32764;
    int32_t d1 = b->mode_decay[1] + (mallet >> 4) + at_sus; if (d1 > 32760) d1 = 32760;
    int32_t d2 = b->mode_decay[2] + (mallet >> 3) + at_sus; if (d2 > 32750) d2 = 32750;
    int32_t g1 = (b->mode_gain[1] * (64 + color + mallet + (at >> 8))) >> 8;
    int32_t g2 = (b->mode_gain[2] * (20 + (mallet << 1) + (at >> 7))) >> 8;
    int32_t lp_exc = 900 + (mallet << 6) + (color << 4);
    if (lp_exc > 26000) lp_exc = 26000;

    /* Formant filter coefficients (~520 Hz & ~1150 Hz modulated by COLOR + AT) */
    int32_t f1_c = 2100 + (color << 3) + (at >> 5);
    int32_t f2_c = 4900 + (color << 4) + (at >> 4);

    for (s = 0; s < (int32_t)TC_CTL; s++) {
        out_l[s] = 0;
        out_r[s] = 0;
    }

    for (i = 0; i < (int32_t)TC_NVOICE; i++) {
        tc_voice_t *v = &b->voices[i];
        if (!v->active) continue;

        int32_t vel_g = (int32_t)v->vel * 256;
        uint32_t inc_eff = (uint32_t)(((uint64_t)v->inc * (uint32_t)(spd > 0 ? spd : 0)) >> 12);
        uint32_t v_tph = tph + ((uint32_t)i * 60000000u);

        for (s = 0; s < (int32_t)TC_CTL; s++) {
            if (v->delay_samp) {
                v->delay_samp--;
                continue;
            }
            if (v->stage == 1u) {
                v->env += b->env_atk;
                if (v->env >= 32767) { v->env = 32767; v->stage = 2u; }
            } else if (v->stage == 3u) {
                v->env = (v->env * b->env_rel) >> 15;
                if (v->env < 8 && v->exc_cnt == 0u) {
                    v->active = 0;
                    v->stage = 0;
                    break;
                }
            }

            /* --- Layer A: Modal / Felt / Vibraphone Body --- */
            int32_t ex = 0;
            if (v->exc_cnt) {
                int32_t ns = tc_rng_step(&b->rng);
                v->exc_lp += ((ns - v->exc_lp) * lp_exc) >> 15;
                /* Soft wool thump (low mallet) -> crisp pluck (high mallet) */
                int32_t thump = tc_sin_q15((uint32_t)v->exc_cnt * 12000000u, b->sin_tbl) >> 2;
                ex = (((v->exc_lp * (24 + mallet)) >> 7) + ((thump * (140 - mallet)) >> 7));
                ex = (ex * vel_g) >> 16;
                v->exc_cnt--;
            }
            if (v->gate && at > 2048) {
                ex += ((tc_rng_step(&b->rng) >> 7) * (at >> 11)) >> 4;
            }

            int32_t mf0 = (v->m_f[0] * spd) >> 12;
            int32_t mf1 = (v->m_f[1] * spd) >> 12;
            int32_t mf2 = (v->m_f[2] * spd) >> 12;

            v->m_s1[0] += (mf0 * v->m_s2[0]) >> 15;
            v->m_s2[0] -= (mf0 * (v->m_s1[0] - ex)) >> 15;
            v->m_s1[0] = (v->m_s1[0] * d0) >> 15;
            v->m_s2[0] = (v->m_s2[0] * d0) >> 15;

            v->m_s1[1] += (mf1 * v->m_s2[1]) >> 15;
            v->m_s2[1] -= (mf1 * (v->m_s1[1] - ex)) >> 15;
            v->m_s1[1] = (v->m_s1[1] * d1) >> 15;
            v->m_s2[1] = (v->m_s2[1] * d1) >> 15;

            v->m_s1[2] += (mf2 * v->m_s2[2]) >> 15;
            v->m_s2[2] -= (mf2 * (v->m_s1[2] - ex)) >> 15;
            v->m_s1[2] = (v->m_s1[2] * d2) >> 15;
            v->m_s2[2] = (v->m_s2[2] * d2) >> 15;

            /* Vibraphone motor tremolo on Layer A */
            v_tph += tinc;
            int32_t tr_lfo = tc_sin_q15(v_tph, b->sin_tbl);
            int32_t tr_g = 32767 - ((trem_depth * (32767 - tr_lfo)) >> 16);

            int32_t sig_a = 0;
            if (mix_a > 64) {
                int32_t ms = ((v->m_s1[0] * b->mode_gain[0]) >> 8)
                           + ((v->m_s1[1] * g1) >> 8)
                           + ((v->m_s1[2] * g2) >> 8);
                int32_t body = (tc_sin_q15(v->ph[0], b->sin_tbl) * v->env) >> 15;
                body = (body * vel_g) >> 16;
                sig_a = (((ms + (body >> 1)) >> 1) * tr_g) >> 15;
            }

            /* --- Layer B: Detuned Tape Swarm + Optional 2-Band Formant Choir --- */
            int32_t drift_amt = 55 + (alive << 2) + (at >> 7);
            v->lfo_ph[0] += 6100u;
            v->lfo_ph[1] += 8731u;
            v->lfo_ph[2] += 11903u;
            int32_t da = (tc_sin_q15(v->lfo_ph[0], b->sin_tbl) * drift_amt) >> 15;
            int32_t db = (tc_sin_q15(v->lfo_ph[1], b->sin_tbl) * drift_amt) >> 15;
            int32_t dc = (tc_sin_q15(v->lfo_ph[2], b->sin_tbl) * drift_amt) >> 15;
            uint32_t det = (inc_eff >> 11) * (uint32_t)(1 + (alive >> 3));
            v->ph[0] += inc_eff + (uint32_t)((int32_t)(inc_eff >> 14) * da);
            v->ph[1] += inc_eff + det + (uint32_t)((int32_t)(inc_eff >> 14) * db);
            v->ph[2] += inc_eff - det + (uint32_t)((int32_t)(inc_eff >> 14) * dc);
            v->ph_sub += (inc_eff >> 1);

            int32_t sig_b = 0;
            if (mix_b > 64) {
                int32_t o0 = tc_sin_q15(v->ph[0], b->sin_tbl);
                int32_t o1 = (int32_t)(v->ph[1] >> 17) - 16384;
                int32_t o2 = (int32_t)(v->ph[2] >> 17) - 16384;
                int32_t sub = (tc_sin_q15(v->ph_sub, b->sin_tbl) * b->sub_lvl) >> 7;
                int32_t hiss = ((tc_rng_step(&b->rng) >> 10) * (10 + (alive >> 2))) >> 4;
                int32_t raw = (o0 + (o1 >> 1) + (o2 >> 1) + sub + hiss) >> 2;

                int32_t fc = 1000 + (tone >> 2) + ((v->env * (36 + color)) >> 10) + b->groove_mod;
                if (fc > 21000) fc = 21000;
                if (fc < 220) fc = 220;
                int32_t q = 22000 - (color << 5);
                if (q < 12000) q = 12000;
                int32_t hp = raw - v->svf_lp - ((v->svf_bp * q) >> 15);
                v->svf_bp += (fc * hp) >> 15;
                v->svf_lp += (fc * v->svf_bp) >> 15;
                v->svf_lp = tc_clamp16(v->svf_lp);
                v->svf_bp = tc_clamp16(v->svf_bp);

                int32_t bed = v->svf_lp;
                if (b->formant_choir) {
                    /* Parallel 2-band vocal formant resonators ("oo/ah" warmth) */
                    int32_t h1 = raw - v->fm1_lp - ((v->fm1_bp * 6800) >> 15);
                    v->fm1_bp += (f1_c * h1) >> 15;
                    v->fm1_lp += (f1_c * v->fm1_bp) >> 15;
                    int32_t h2 = raw - v->fm2_lp - ((v->fm2_bp * 7400) >> 15);
                    v->fm2_bp += (f2_c * h2) >> 15;
                    v->fm2_lp += (f2_c * v->fm2_bp) >> 15;
                    v->fm1_bp = tc_clamp16(v->fm1_bp);
                    v->fm2_bp = tc_clamp16(v->fm2_bp);
                    bed = (bed + v->fm1_bp + (v->fm2_bp >> 1)) >> 1;
                }
                int32_t sat = tc_softclip((bed * (16384 + (b->groove ? 9000 : 1800))) >> 14);
                sig_b = (((sat * v->env) >> 15) * vel_g) >> 16;
            }

            /* Dual-layer crossfade & calibrated headroom for 8 simultaneous voices */
            int32_t sig = ((sig_a * mix_a) + (sig_b * mix_b)) >> 15;
            int32_t l = (int32_t)out_l[s] + ((sig * v->pan_l) >> 18);
            int32_t r = (int32_t)out_r[s] + ((sig * v->pan_r) >> 18);
            out_l[s] = (int16_t)tc_clamp16(l);
            out_r[s] = (int16_t)tc_clamp16(r);
        }
    }
    /* Subtle mechanical felt/wood key-off damper thump (RAMTEXT, zero divides) */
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
    *trem_ph_io = tph + (tinc << 5);
}

static void tc_synth_render(int16_t out_l[TC_CTL], int16_t out_r[TC_CTL], uint32_t phase_q16)
{
    const tc_world_t *w = &TC_WORLDS[tc.world % TC_NWORLDS];
    tc_synth_blk_t blk;
    blk.color = tc.color;
    blk.alive = tc.alive;
    blk.layer = tc.layer;
    blk.mallet = tc.mallet;
    blk.trem = tc.trem;
    blk.at_q15 = tc.at_q15;
    blk.spd_q12 = tc_tape_speed_q12;
    blk.groove_mod = w->groove ? (int32_t)(65535u - ((phase_q16 * 2u) & 65535u)) >> 3 : 0;
    blk.mode_decay[0] = w->mode_decay[0];
    blk.mode_decay[1] = w->mode_decay[1];
    blk.mode_decay[2] = w->mode_decay[2];
    blk.mode_gain[0] = w->mode_gain[0];
    blk.mode_gain[1] = w->mode_gain[1];
    blk.mode_gain[2] = w->mode_gain[2];
    blk.env_atk = w->env_atk;
    blk.env_rel = w->env_rel;
    blk.sub_lvl = w->sub_lvl;
    blk.formant_choir = w->formant_choir;
    blk.groove = w->groove;
    blk.rng = tc_synth_rng;
    blk.thump_cnt = tc_thump_cnt;
    blk.thump_amp = tc_thump_amp;
    blk.thump_lp1 = tc_thump_lp1;
    blk.thump_lp2 = tc_thump_lp2;
    blk.thump_ph = tc_thump_ph;
    blk.sin_tbl = TC_SIN;
    blk.voices = tc_v;

    FM1_FAR(tc_synth_render_hot)(out_l, out_r, &blk, &tc_trem_ph);
    tc_synth_rng = blk.rng;
    tc_thump_cnt = blk.thump_cnt;
    tc_thump_lp1 = blk.thump_lp1;
    tc_thump_lp2 = blk.thump_lp2;
    tc_thump_ph  = blk.thump_ph;
}
