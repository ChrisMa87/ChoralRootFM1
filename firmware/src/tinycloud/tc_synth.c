/* SPDX-License-Identifier: GPL-3.0-only
 * TinyOS 3.0 — Core 0 Organic Fixed-Point Synth (6 voices)
 * Engine A: Modal / Felt Resonator (3 coupled-form 2-pole modes + felt exciter)
 * Engine B: Detuned Tape Swarm (3 drifting warm oscillators + sub + SVF + tape sat)
 * NO root-shifting: CHORD mode always roots chords on the exact pressed key! */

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

static inline int32_t tc_sin_q15(uint32_t ph32)
{
    uint32_t i = ph32 >> 24;
    uint32_t f = (ph32 >> 16) & 255u;
    int32_t a = TC_SIN[i];
    int32_t b = TC_SIN[(i + 1u) & 255u];
    return a + (((b - a) * (int32_t)f) >> 8);
}

static inline int32_t tc_softclip(int32_t x)
{
    /* Smooth cubic soft-clip in Q15: x - x^3/3, clamped at +-32767 */
    if (x > 32767) return 32767;
    if (x < -32767) return -32767;
    int32_t t = (x * x) >> 15;
    int32_t y = x - (((x * t) >> 15) / 3);
    return (y * 3) >> 1;
}

static inline int32_t tc_clamp16(int32_t x)
{
    if (x > 32767) return 32767;
    if (x < -32768) return -32768;
    return x;
}

/* Voice structure (6 voices) */
typedef struct {
    uint8_t  active;
    uint8_t  gate;
    uint8_t  note;
    uint8_t  owner_key;    /* 0..26 panel key, or 0xFF for MIDI note */
    uint8_t  vel;          /* 1..127 */
    uint8_t  stage;        /* 0=off, 1=attack, 2=sustain/decay, 3=release */
    uint16_t delay_samp;   /* organic strum delay */
    uint32_t age;
    int32_t  env;          /* 0..32767 */
    uint32_t ph[3];        /* 3 oscillators / fundamental sine */
    uint32_t ph_sub;       /* sub-octave */
    uint32_t inc;          /* base phase inc */
    uint32_t lfo_ph[3];    /* incommensurable drift LFOs */
    /* Engine A: Modal / Felt Resonator */
    int32_t  m_s1[3], m_s2[3];
    int32_t  m_f[3];
    uint16_t exc_cnt;
    int32_t  exc_lp;
    /* Engine B: 2-pole SVF */
    int32_t  svf_lp, svf_bp;
    int16_t  pan_l, pan_r; /* Q15 */
} tc_voice_t;

static tc_voice_t tc_v[TC_NVOICE];
static uint32_t tc_voice_age;
static uint32_t tc_synth_rng = 0x51A9F321u;
static uint8_t  tc_key_held_mask[27];

static inline int32_t tc_noise(void)
{
    tc_synth_rng ^= tc_synth_rng << 13;
    tc_synth_rng ^= tc_synth_rng >> 17;
    tc_synth_rng ^= tc_synth_rng << 5;
    return (int32_t)(tc_synth_rng & 65535u) - 32768;
}

static void tc_synth_init(void)
{
    memset(tc_v, 0, sizeof tc_v);
    memset(tc_key_held_mask, 0, sizeof tc_key_held_mask);
    str_cpy(tc.last_chord_str, "READY", sizeof tc.last_chord_str);
}

static void tc_synth_all_off(void)
{
    uint32_t i;
    for (i = 0; i < TC_NVOICE; i++) {
        tc_v[i].gate = 0;
        tc_v[i].stage = tc_v[i].active ? 3u : 0u;
    }
    memset(tc_key_held_mask, 0, sizeof tc_key_held_mask);
}

static tc_voice_t *tc_alloc_voice(void)
{
    uint32_t i, best = 0;
    uint32_t best_score = 0xFFFFFFFFu;
    for (i = 0; i < TC_NVOICE; i++) {
        if (!tc_v[i].active)
            return &tc_v[i];
    }
    for (i = 0; i < TC_NVOICE; i++) {
        uint32_t score = (tc_v[i].gate ? 100000u : 0u) + (uint32_t)(tc_v[i].env << 1) + (tc_v[i].age & 1023u);
        if (score < best_score) {
            best_score = score;
            best = i;
        }
    }
    return &tc_v[best];
}

static void tc_trigger_voice(uint8_t note, uint8_t vel, uint8_t owner_key, uint16_t delay_samp, uint8_t slot_idx)
{
    const tc_world_t *w = &TC_WORLDS[tc.world % TC_NWORLDS];
    tc_voice_t *v = tc_alloc_voice();
    uint32_t n = note > 120u ? 120u : (note < 12u ? 12u : note);
    uint32_t k;

    v->active = 1;
    v->gate = 1;
    v->note = (uint8_t)n;
    v->owner_key = owner_key;
    v->vel = vel ? vel : 96u;
    v->stage = 1;
    v->delay_samp = delay_samp;
    v->age = ++tc_voice_age;
    v->env = 0;
    v->inc = TC_NOTE_INC[n];
    v->exc_cnt = (uint16_t)(280u + ((127u - v->vel) * 2u));
    v->exc_lp = 0;
    v->svf_lp = v->svf_bp = 0;
    /* Keep oscillator phase gently offset for wide organic sound */
    v->ph[0] = (slot_idx * 400000000u);
    v->ph[1] = v->ph[0] + 120000000u;
    v->ph[2] = v->ph[0] + 290000000u;
    v->ph_sub = 0;
    v->lfo_ph[0] = tc_synth_rng;
    v->lfo_ph[1] = tc_synth_rng * 3u + 17u;
    v->lfo_ph[2] = tc_synth_rng * 7u + 91u;

    /* Modal frequencies clamped safely below Nyquist (<= 24000) */
    uint32_t base_f = (uint32_t)TC_MODAL_F[n];
    for (k = 0; k < 3u; k++) {
        uint32_t mf = (base_f * w->mode_ratio[k]) >> 8;
        if (mf > 24000u) mf = 24000u;
        if (mf < 24u) mf = 24u;
        v->m_f[k] = (int32_t)mf;
        v->m_s1[k] = 0;
        v->m_s2[k] = 0;
    }

    /* Gentle stereo spread per voice */
    static const int16_t PAN_L[6] = {29500, 19500, 26000, 16500, 24000, 21000};
    static const int16_t PAN_R[6] = {19500, 29500, 21000, 28500, 23000, 27000};
    uint32_t pi = (slot_idx + v->age) % 6u;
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

static void tc_synth_midi_note(uint8_t note, uint8_t vel)
{
    uint32_t i;
    if (vel == 0u) {
        for (i = 0; i < TC_NVOICE; i++) {
            if (tc_v[i].active && tc_v[i].owner_key == 0xFFu && tc_v[i].note == note) {
                tc_v[i].gate = 0;
                tc_v[i].stage = 3;
            }
        }
        return;
    }
    tc_trigger_voice(note, vel, 0xFFu, 0u, (uint8_t)(note % 6u));
    tc_set_chord_label(note, 0);
}

static void tc_synth_key_down(uint8_t key, uint8_t vel)
{
    int32_t root = 53 + (int32_t)key + (int32_t)tc.octave * 12;
    if (root < 24) root = 24;
    if (root > 108) root = 108;
    if (key < 27u) tc_key_held_mask[key] = 1;

    if (tc.play_mode == TC_PLAY_SINGLE) {
        tc_trigger_voice((uint8_t)root, vel, key, 0u, 0u);
        tc_set_chord_label((uint8_t)root, 0);
        return;
    }
    if (tc.play_mode == TC_PLAY_OCT5) {
        static const int8_t OCT5[3] = {-12, 0, 7};
        uint32_t j;
        for (j = 0; j < 3u; j++) {
            int32_t mn = root + OCT5[j];
            if (mn >= 18 && mn <= 116)
                tc_trigger_voice((uint8_t)mn, vel, key, (uint16_t)(j * 220u), (uint8_t)j);
        }
        tc_set_chord_label((uint8_t)root, "O+5");
        return;
    }

    /* TC_PLAY_CHORD: ALWAYS rooted on exact pressed key — NEVER shifts root! */
    const uint8_t *sc = tc.key_minor ? TC_SCALE_MIN : TC_SCALE_MAJ;
    uint32_t pc_rel = (uint32_t)((root - (int32_t)tc.key_root + 120) % 12);
    int32_t deg = -1;
    uint32_t i;
    for (i = 0; i < 7u; i++) {
        if (sc[i] == pc_rel) {
            deg = (int32_t)i;
            break;
        }
    }

    static const int8_t V_MAJ9[4] = {0, 7, 14, 16};
    static const int8_t V_MIN9[4] = {0, 7, 14, 15};
    static const int8_t V_DOM9[4] = {0, 7, 10, 14};
    static const int8_t V_MIN7[4] = {0, 7, 10, 15};
    const int8_t *voic = tc.key_minor ? V_MIN9 : V_MAJ9;
    const char *qname = tc.key_minor ? "MIN9" : "MAJ9";

    if (deg >= 0) {
        if (!tc.key_minor) {
            if (deg == 0 || deg == 3) { voic = V_MAJ9; qname = "MAJ9"; }
            else if (deg == 4)        { voic = V_DOM9; qname = "DOM9"; }
            else if (deg == 6)        { voic = V_MIN7; qname = "M7b5"; }
            else                      { voic = V_MIN9; qname = "MIN9"; }
        } else {
            if (deg == 0 || deg == 3 || deg == 4) { voic = V_MIN9; qname = "MIN9"; }
            else if (deg == 1)                    { voic = V_MIN7; qname = "MIN7"; }
            else                                  { voic = V_MAJ9; qname = "MAJ9"; }
        }
    }

    static const uint16_t STRUM[4] = {0, 320, 680, 1100};
    for (i = 0; i < 4u; i++) {
        int32_t mn = root + voic[i];
        if (mn >= 18 && mn <= 116) {
            uint8_t vv = (uint8_t)(i == 0u ? vel : (vel * 220u) >> 8);
            if (vv < 18u) vv = 18u;
            tc_trigger_voice((uint8_t)mn, vv, key, STRUM[i], (uint8_t)i);
        }
    }
    tc_set_chord_label((uint8_t)root, qname);
}

static void tc_synth_key_up(uint8_t key)
{
    uint32_t i;
    if (key < 27u) tc_key_held_mask[key] = 0;
    for (i = 0; i < TC_NVOICE; i++) {
        if (tc_v[i].active && tc_v[i].owner_key == key) {
            tc_v[i].gate = 0;
            tc_v[i].stage = 3;
        }
    }
}

static void tc_synth_drain_events(void)
{
    while (tc_ev_r != tc_ev_w) {
        tc_ev_t ev;
        RING_PUBLISH();
        ev = tc_ev_q[tc_ev_r & (TC_EV_Q - 1u)];
        RING_PUBLISH();
        tc_ev_r++;
        if (ev.type == TC_EV_KEY_ON)
            tc_synth_key_down(ev.key, ev.vel);
        else if (ev.type == TC_EV_KEY_OFF)
            tc_synth_key_up(ev.key);
        else if (ev.type == TC_EV_PANIC || ev.type == TC_EV_WORLD_RESET)
            tc_synth_all_off();
    }
}

/* Render one 32-sample stereo block on Core 0 */
static void tc_synth_render(int16_t out_l[TC_CTL], int16_t out_r[TC_CTL], uint32_t phase_q16)
{
    const tc_world_t *w = &TC_WORLDS[tc.world % TC_NWORLDS];
    int32_t color = (int32_t)tc.color;     /* 0..127 */
    int32_t alive = (int32_t)tc.alive;     /* 0..127 */
    int32_t at    = (int32_t)tc.at_q15;    /* 0..32767 */
    int32_t spd   = (int32_t)tc_tape_speed_q12; /* 0..4096 */
    int32_t i, s;

    /* Color + aftertouch filter / tone target */
    int32_t tone = (color << 8) + (at >> 2);
    if (tone > 32767) tone = 32767;

    /* Groove LFO for DEEP PULSE world (synced to quarter note phase_q16) */
    int32_t groove_mod = 0;
    if (w->groove) {
        uint32_t gph = (phase_q16 * 2u) & 65535u;
        groove_mod = (int32_t)(65535u - gph) >> 3; /* 0..8191 crisp pump */
    }

    for (s = 0; s < (int32_t)TC_CTL; s++) {
        out_l[s] = 0;
        out_r[s] = 0;
    }

    for (i = 0; i < (int32_t)TC_NVOICE; i++) {
        tc_voice_t *v = &tc_v[i];
        if (!v->active) continue;

        int32_t vel_g = (int32_t)v->vel * 256; /* ~0..32512 */
        uint32_t inc_eff = (uint32_t)(((uint64_t)v->inc * (uint32_t)(spd > 0 ? spd : 0)) >> 12);

        /* Pre-compute modal damping scaled by COLOR & aftertouch */
        int32_t at_sustain = at >> 11; /* 0..15 subtle bloom */
        int32_t d0 = (int32_t)w->mode_decay[0] + at_sustain; if (d0 > 32764) d0 = 32764;
        int32_t d1 = (int32_t)w->mode_decay[1] + (color >> 4) + at_sustain; if (d1 > 32760) d1 = 32760;
        int32_t d2 = (int32_t)w->mode_decay[2] + (color >> 3) + at_sustain; if (d2 > 32750) d2 = 32750;
        int32_t g1 = ((int32_t)w->mode_gain[1] * (96 + color + (at >> 8))) >> 8;
        int32_t g2 = ((int32_t)w->mode_gain[2] * (32 + (color << 1) + (at >> 7))) >> 8;

        for (s = 0; s < (int32_t)TC_CTL; s++) {
            if (v->delay_samp) {
                v->delay_samp--;
                continue;
            }

            /* Envelope */
            if (v->stage == 1u) {
                v->env += (int32_t)w->env_atk;
                if (v->env >= 32767) {
                    v->env = 32767;
                    v->stage = 2u;
                }
            } else if (v->stage == 3u) {
                v->env = (v->env * (int32_t)w->env_rel) >> 15;
                if (v->env < 8 && v->exc_cnt == 0u) {
                    v->active = 0;
                    v->stage = 0;
                    break;
                }
            }

            int32_t sig = 0;

            if (w->engine == TC_ENG_MODAL) {
                /* Exciter: velocity-shaped filtered noise + soft felt half-sine */
                int32_t ex = 0;
                if (v->exc_cnt) {
                    int32_t ns = tc_noise();
                    /* 1-pole LP brightness controlled by COLOR + exc_noise */
                    int32_t lp_k = 1200 + (color << 5) + ((int32_t)w->exc_noise << 4);
                    if (lp_k > 24000) lp_k = 24000;
                    v->exc_lp += ((ns - v->exc_lp) * lp_k) >> 15;
                    ex = (((v->exc_lp * (int32_t)w->exc_noise) >> 7) + (ns >> 4));
                    ex = (ex * vel_g) >> 16;
                    v->exc_cnt--;
                }
                /* Gentle continuous aftertouch excitation for living felt/glass bloom */
                if (v->gate && at > 2048) {
                    int32_t breath = (tc_noise() >> 7) * (at >> 11);
                    ex += breath >> 4;
                }

                /* 3 coupled-form 2-pole modal resonators */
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

                /* Warm fundamental sine body */
                v->ph[0] += inc_eff;
                int32_t body = (tc_sin_q15(v->ph[0]) * v->env) >> 15;
                body = (body * vel_g) >> 16;

                int32_t ms = ((v->m_s1[0] * (int32_t)w->mode_gain[0]) >> 8)
                           + ((v->m_s1[1] * g1) >> 8)
                           + ((v->m_s1[2] * g2) >> 8);
                sig = (ms + (body >> 1)) >> 1;
            } else {
                /* Engine B: Detuned Tape Swarm (3 drifting oscillators + sub + SVF) */
                int32_t drift_amt = 60 + (alive << 2) + (at >> 7);
                v->lfo_ph[0] += 6100u;
                v->lfo_ph[1] += 8731u;
                v->lfo_ph[2] += 11903u;
                int32_t d_a = (tc_sin_q15(v->lfo_ph[0]) * drift_amt) >> 15;
                int32_t d_b = (tc_sin_q15(v->lfo_ph[1]) * drift_amt) >> 15;
                int32_t d_c = (tc_sin_q15(v->lfo_ph[2]) * drift_amt) >> 15;

                uint32_t det = (inc_eff >> 11) * (uint32_t)(1 + (alive >> 3));
                v->ph[0] += inc_eff + (uint32_t)((int32_t)(inc_eff >> 14) * d_a);
                v->ph[1] += inc_eff + det + (uint32_t)((int32_t)(inc_eff >> 14) * d_b);
                v->ph[2] += inc_eff - det + (uint32_t)((int32_t)(inc_eff >> 14) * d_c);
                v->ph_sub += (inc_eff >> 1);

                /* Warm blend of sine + soft triangle-ish saw (minimal aliasing) */
                int32_t o0 = tc_sin_q15(v->ph[0]);
                int32_t o1 = (int32_t)(v->ph[1] >> 17) - 16384; /* soft saw */
                int32_t o2 = (int32_t)(v->ph[2] >> 17) - 16384;
                int32_t sub = (tc_sin_q15(v->ph_sub) * (int32_t)w->sub_lvl) >> 7;
                int32_t hiss = ((tc_noise() >> 10) * (12 + (alive >> 2))) >> 4;
                int32_t raw = (o0 + (o1 >> 1) + (o2 >> 1) + sub + hiss) >> 2;

                /* Chamberlin 2-pole SVF lowpass */
                int32_t fc = 1200 + (tone >> 2) + ((v->env * (40 + color)) >> 10) + groove_mod;
                if (fc > 21000) fc = 21000;
                if (fc < 220) fc = 220;
                int32_t q = 22000 - (color << 5); /* warm smooth resonance */
                if (q < 12000) q = 12000;
                int32_t hp = raw - v->svf_lp - ((v->svf_bp * q) >> 15);
                v->svf_bp += (fc * hp) >> 15;
                v->svf_lp += (fc * v->svf_bp) >> 15;
                /* Soft tape clamp inside SVF to prevent blow-up */
                v->svf_lp = tc_clamp16(v->svf_lp);
                v->svf_bp = tc_clamp16(v->svf_bp);

                int32_t sat = tc_softclip((v->svf_lp * (16384 + (w->groove ? 10000 : 2000))) >> 14);
                sig = (((sat * v->env) >> 15) * vel_g) >> 16;
            }

            /* Accumulate with voice stereo pan (scale down for 6-voice headroom) */
            int32_t l = (int32_t)out_l[s] + ((sig * v->pan_l) >> 17);
            int32_t r = (int32_t)out_r[s] + ((sig * v->pan_r) >> 17);
            out_l[s] = (int16_t)tc_clamp16(l);
            out_r[s] = (int16_t)tc_clamp16(r);
        }
    }
}
