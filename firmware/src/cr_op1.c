/* SPDX-License-Identifier: GPL-3.0-only
 * Copyright (C) 2026 ChoralRoot FM-1 contributors (OP-1 Studio OS v2) */
/* ChoralRoot FM-1 × OP-1 Studio OS:
 *   - Boots straight into the intuitive 5-World OP-1 Studio (turn SELECT to switch worlds — ZERO shift combos!):
 *       0 SYN  : TONE / MORPH / DIRT / SPACE (all 7 synths incl. CZ-1 + Stereo Tape Flutter/Sat/Widener)
 *       1 TAPE : HEAD (off, 1/8..1/64, PUMP, CHOP, HALF -1Oct, REV, OCT+ Shimmer) / BRAKE / CRUSH / FREEZ
 *       2 LFO  : Living OP-1 Element LFO (RATE / DEPTH / SHAPE / DEST) with dedicated live LFO Oscilloscope!
 *       3 LAB  : 1-Knob Sound Lab: SCENE (A-D smooth 300ms morph) / TOY (1-8) / VIBE (1-10) / DICE (right=roll, left=reset)
 *       4 PLAY : ChoralRoot live VOIC / BASS / PERF / FX right inside the OP-1 animated world!
 *   - 8 Animated OP-1 Vector Toys (TAPE, ORBIT, WAVE, COW, PRISM, SKIER, DNA, NITRO) + Stereo LED VU Meter
 *   - 4 Scene Snapshots (A/B/C/D) with smooth 300ms crossfade morphing & power-cycle flash persistence
 *   - Bidirectional MPC Q-Link MIDI CC Bridge (CC 9 Scene, CC 12..15 Sculpt, CC 114..117 Tape/Punch, CC 118 Spark, CC 119 Dice)
 *
 * Included by cr_ui.c right before cu_view_screen(). */

#define CU_HOT_OP1 0xFEu
#define OP_SESS_MAGIC 0xA1u

enum { OP_TOY_TAPE, OP_TOY_ORBIT, OP_TOY_WAVE, OP_TOY_COW, OP_TOY_PRISM, OP_TOY_SKIER, OP_TOY_DNA, OP_TOY_NITRO, OP_TOY_N };
enum { OP_M_TONE, OP_M_MORPH, OP_M_DIRT, OP_M_SPACE, OP_M_N };
enum { OP_P_STUT, OP_P_BRAKE, OP_P_CRUSH, OP_P_FREEZE, OP_P_N };
enum { OP_L_RATE, OP_L_DEPTH, OP_L_SHAPE, OP_L_DEST, OP_L_N };
enum { OP_KMODE_SCULPT, OP_KMODE_ENV, OP_KMODE_PUNCH, OP_KMODE_MOTION, OP_KMODE_LAB, OP_KMODE_PLAY, OP_KMODE_N };
#define OP_NVIBES 12u

static const char *const OP_TOY_NAME[OP_TOY_N] = {"TAPE", "ORBIT", "WAVE", "COW", "PRISM", "SKIER", "DNA", "NITRO"};
static const uint8_t OP_TOY_COL[OP_TOY_N] = {CR_COL_ORANGE, CR_COL_BLUE, CR_COL_GREEN, CR_COL_YELLOW,
                                             CR_COL_MAGENTA, CR_COL_WHITE, CR_COL_PURPLE, CR_COL_RED};
static const char *const OP_MAC_NAME[OP_M_N] = {"TONE", "MORPH", "DIRT", "SPACE"};
static const char *const OP_ENV_NAME[4] = {"ATK", "DEC", "SUS", "REL"};
static const char *const OP_PUNCH_NAME[OP_P_N] = {"HEAD", "BRAKE", "CRUSH", "FREEZ"};
static const char *const OP_LFO_NAME[OP_L_N] = {"RATE", "DEPTH", "SHAPE", "DEST"};
static const char *const OP_LAB_NAME[4] = {"SCENE", "TOY", "VIBE", "DICE"};
static const uint8_t OP_MAC_COL[OP_M_N] = {CR_COL_BLUE, CR_COL_ORANGE, CR_COL_WHITE, CR_COL_GREEN};
static const char *const OP_STUT_TXT[12] = {"off", "1/8", "1/16", "1/32", "1/64", "PUMP", "CHOP", "HALF", "REV", "OCT+", "PHONE", "SWIRL"};
static const char *const OP_LRATE_TXT[9] = {"off", "8bar", "4bar", "2bar", "1bar", "1/2", "1/4", "1/8", "1/16"};
static const char *const OP_LSHAPE_TXT[5] = {"SINE", "DRIFT", "STEP", "BRTH", "PULS"};
static const char *const OP_LDEST_TXT[6] = {"TONE", "MORPH", "DIRT", "SPACE", "T+M", "ALL"};

typedef struct {
    const char *name;
    uint8_t tone, morph, dirt, space;
    int8_t atk, rel;
    uint8_t ddiv;
} op_vibe_t;

static const op_vibe_t OP_VIBES[OP_NVIBES] RES2_PRESET = {
    {"Tape Lo-Fi",     42, 48, 68, 52,  6, 58, 6},
    {"Dilla Rhodes",   46, 32, 62, 42,  2, 54, 7},
    {"BoC Warped",     38, 64, 82, 66, 16, 74, 8},
    {"Glass Toybox",   92, 76, 12, 70,  0, 82, 5},
    {"Dream Cloud",    58, 84, 24, 94, 36, 98, 9},
    {"Acid Pocket",    78, 88, 56, 32,  0, 24, 3},
    {"Dusty Soul",     50, 38, 54, 46,  8, 52, 6},
    {"Cassette Choir", 48, 72, 72, 84, 28, 88, 8},
    {"Glitch Arp Toy", 86, 92, 48, 44,  0, 20, 2},
    {"Cosmic Swell",   66, 94, 34, 90, 48, 96, 10},
    {"SP-303 Vinyl",   40, 44, 78, 38,  4, 42, 6},
    {"Neo-Soul Glide", 54, 62, 34, 76, 18, 80, 8},
};

typedef struct {
    uint8_t m[OP_M_N];
    uint8_t p[OP_P_N];
    uint8_t lfo[OP_L_N];
    uint8_t toy;
} op_scene_t;

static struct {
    uint8_t sculpt_on;       /* 1: KNOB 1..4 are OP-1 Sculpt macros on non-Playground home views */
    uint8_t kmode;           /* 0 SYN, 1 TAPE, 2 LFO, 3 LAB, 4 PLAY */
    uint8_t toy;             /* OP_TOY_* (0..7) */
    uint8_t prev_view;       /* view to return to on OPT + EDIT toggle */
    uint8_t scene;           /* active OP-1 Scene slot 0..3 (A..D) */
    op_scene_t sc[4];        /* 4 instant Scene Snapshots (A/B/C/D) */
    uint8_t m[OP_M_N];       /* base Sculpt macros 0..100 */
    uint8_t eff[OP_M_N];     /* live modulated Sculpt macros 0..100 (base + LFO + AT) */
    uint8_t morph_tgt[OP_M_N]; /* smooth 300ms scene crossfade target */
    uint8_t morph_rem;       /* remaining morph ticks (0 = settled) */
    uint8_t p[OP_P_N];       /* Tape/Punch-In FX: head 0..9, brake 0..100, crush 0..100, freeze 0..100 */
    uint8_t lfo[OP_L_N];     /* MOTION LFO: rate 0..8, depth 0..100, shape 0..4, dest 0..5 */
    uint16_t lfo_ph;         /* MOTION LFO phase 0..65535 */
    int16_t lfo_drift;       /* smooth random walk target (-127..+127) */
    int16_t lfo_step_v;      /* held sample-and-hold value (-127..+127) */
    int8_t lfo_cur;          /* current bipolar LFO output (-127..+127) */
    uint8_t focus;           /* last turned knob 0..3, 4 = center/none */
    uint8_t vibe;            /* active SPARK vibe index 0..9 */
    uint8_t level;           /* smoothed live audio peak 0..255 */
    uint8_t hit;             /* chord/arp attack impulse 0..255 */
    uint8_t spark;           /* SPARK/MUTATE burst timer 0..255 */
    uint8_t blink;           /* creature/cow blink phase 0..255 */
    uint8_t seed;            /* visual seed */
    uint16_t phase;          /* continuous animation phase 0..65535 */
    uint8_t at_smooth;       /* smoothed key aftertouch 0..127 for expressive bloom */
    uint32_t last_ms;        /* last tick timestamp */
    uint32_t rng;            /* xorshift32 PRNG */
    uint32_t last_chord_sig; /* detect chord changes for hit impulse */
    int8_t last_perf_pos;    /* detect arp step for hit impulse */
    uint8_t last_beat;       /* detect drum/loop beat for automatic toy dance */
    uint8_t env_shape;       /* 0 CUSTOM, 1..6 curated ADSR shape */
    uint8_t env_ph;          /* 0..255 animated live ADSR tracer cursor */
    uint8_t env_was_snd;     /* edge detect for ADSR tracer */
    uint8_t undo_ok;         /* 1: K4- in LAB reverts last DICE / SPARK */
    uint8_t undo_eng;
    uint8_t undo_vibe;
    uint16_t undo_pos;
    uint8_t undo_m[OP_M_N];
    uint8_t undo_p[OP_P_N];
    uint8_t init_done;
} cu_op;

static uint32_t cu_op_rand(void)
{
    uint32_t x = cu_op.rng ? cu_op.rng : (cu_now() ^ 0x9E3779B9u);
    x ^= x << 13;
    x ^= x >> 17;
    x ^= x << 5;
    cu_op.rng = x;
    return x;
}

static int32_t cu_op_clamp(int32_t v, int32_t lo, int32_t hi)
{
    return v < lo ? lo : v > hi ? hi : v;
}

static void cu_op_tset(uint32_t id, int32_t v, int32_t lo, int32_t hi)
{
    track_t *t = &trk[CR_PART_CHORD];
    v = cu_op_clamp(v, lo, hi);
    fm1_irq_off();
    t->p[id] = (int16_t)v;
    fm1_irq_on();
}

static void cu_op_sync_dsp(void)
{
#if CR_OP_DSP
    op_dsp.dirt = cu_op.eff[OP_M_DIRT];
    op_dsp.space = cu_op.eff[OP_M_SPACE];
    op_dsp.stutter = cu_op.p[OP_P_STUT];
    op_dsp.brake = cu_op.p[OP_P_BRAKE];
    op_dsp.crush = cu_op.p[OP_P_CRUSH];
    op_dsp.bpm_hi = (uint8_t)(cs.bpm > 255u ? 255u : cs.bpm ? cs.bpm : 120u);
#endif
}

static void cu_op_init(void)
{
    uint32_t k;
    if (cu_op.init_done)
        return;
    cu_op.init_done = 1;
    cu_op.sculpt_on = 0;
    cu_op.kmode = OP_KMODE_SCULPT;
    cu_op.toy = OP_TOY_TAPE;
    cu_op.prev_view = V_CHORD;
    cu_op.m[OP_M_TONE] = 75;
    cu_op.m[OP_M_MORPH] = 35;
    cu_op.m[OP_M_DIRT] = 0;
    cu_op.m[OP_M_SPACE] = 28;
    for (k = 0; k < OP_M_N; k++)
        cu_op.eff[k] = cu_op.m[k];
    cu_op.p[0] = cu_op.p[1] = cu_op.p[2] = cu_op.p[3] = 0;
    cu_op.lfo[OP_L_RATE] = 0;
    cu_op.lfo[OP_L_DEPTH] = 40;
    cu_op.lfo[OP_L_SHAPE] = 1; /* DRIFT default */
    cu_op.lfo[OP_L_DEST] = 4;  /* T+M default */
    cu_op.focus = 4;
    cu_op.last_perf_pos = -1;
    cu_op.rng = 0x51A7F00Du;
    /* 4 MPC-ready studio scenes: A Warm Lo-Fi, B Wide Chorus, C Halftime Crush (-1 Oct!), D Frozen Cloud */
    {
        static const op_scene_t DEF_SC[4] = {
            {{58, 42, 44, 42}, {0, 0, 0, 0},  {0, 40, 1, 4}, OP_TOY_TAPE},
            {{84, 72, 22, 76}, {0, 0, 0, 0},  {3, 48, 0, 4}, OP_TOY_ORBIT},
            {{68, 54, 52, 34}, {7, 0, 38, 0}, {0, 40, 2, 0}, OP_TOY_NITRO},
            {{46, 82, 36, 92}, {0, 0, 0, 92}, {2, 64, 1, 5}, OP_TOY_DNA},
        };
        for (k = 0; k < 4u; k++)
            cu_op.sc[k] = DEF_SC[k];
        cu_op.scene = 0;
    }
    cu_op_sync_dsp();
}

static int cu_op_active(void)
{
    cu_op_init();
    if (cs.view == V_PLAY)
        return 1;
    return cu_op.sculpt_on != 0u;
}

static void cu_op_apply_space_val(int32_t v)
{
    int32_t frz = (int32_t)cu_op.p[OP_P_FREEZE];
    int32_t chor = v == 0 && !frz ? 0 : cu_op_clamp(12 + (v * 68) / 100 + (frz >> 2), 0, 96);
    int32_t dly = v < 22 ? 0 : cu_op_clamp(((v - 22) * 86) / 78, 0, 92);
    int32_t rev = v == 0 && !frz ? 0 : cu_op_clamp(14 + (v * 102) / 100 + (frz * 70) / 100, 0, 127);
    cu_send_set(0, P_CHOR, chor);
    cu_send_set(0, P_DLY, dly);
    cu_send_set(0, P_REV, rev);
    xfp[XP_RSIZE] = (int16_t)cu_op_clamp(34 + (v * 90) / 100 + (frz >> 1), 0, 127);
    xfp[XP_RDECAY] = (int16_t)(frz >= 75 ? 127 : cu_op_clamp(24 + (v * 86) / 100 + (frz * 52) / 100, 0, 126));
    xfp[XP_RDAMP] = (int16_t)cu_op_clamp(frz > 30 ? 48 - (frz >> 2) : 56, 8, 96);
    xfp[XP_RWIDTH] = (int16_t)cu_op_clamp(48 + (v * 79) / 100 + frz, 0, 127);
    xfp[XP_DFDBK] = (int16_t)cu_op_clamp(26 + (v * 64) / 100, 0, 96);
    xfp[XP_DMODE] = (v > 50 || frz > 40) ? 1 : 0;
}

static void cu_op_apply_val(uint32_t k, int32_t v)
{
    uint32_t e = trk[CR_PART_CHORD].eng_req % NENGINES;
    int32_t v127;
    v = cu_op_clamp(v, 0, 100);
    cu_op.eff[k & 3u] = (uint8_t)v;
    v127 = (v * 127 + 50) / 100;

    switch (k) {
    case OP_M_TONE: {
        int32_t hi = 36 + (v * 91) / 100;
#if FELUCCA_VA
        if (e == ENGI_VA) {
            cu_op_tset(P_E0, 18 + (v * 109) / 100, 0, 127);
            cu_op_tset(P_E1, v < 50 ? (50 - v) * 2 / 3 : (v - 50) / 2, 0, 96);
        } else
#endif
#if FELUCCA_PROPHET
        if (e == ENGI_PROPHET) {
            cu_op_tset(P_E0, -56 + (v * 119) / 100, -63, 63);
        } else
#endif
#if FELUCCA_QUAD
        if (e == ENGI_QUAD) {
            cu_op_tset(P_E4, -24 + (v * 48) / 100, -26, 26);
        } else
#endif
#if FELUCCA_GRAIN
        if (e == ENGI_GRAIN) {
            cu_op_tset(P_E1, v127, 0, 127);
        } else
#endif
        if (e == ENGI_FM6) {
            cu_op_tset(P_E2, -48 + (v * 96) / 100, -64, 63);
        } else if (e == 7u) {
            cu_op_tset(P_E3, -8 + (v * 16) / 100, -8, 8);
        }
        xfp[XP_FHIGH] = (int16_t)cu_op_clamp(v >= 92 ? 127 : hi, 0, 127);
        if (v < 92 || cu_op.eff[OP_M_DIRT] > 45u) {
            if (!xfp[XP_FON])
                xfp[XP_FON] = 2;
            if (!cs.fx_on) {
                cs.fx_on = 1;
                cu_fx_apply();
            }
        }
        break;
    }

    case OP_M_MORPH: {
#if FELUCCA_VA
        if (e == ENGI_VA) {
            cu_op_tset(P_E5, (v * 96) / 100, 0, 127);
            cu_op_tset(P_E2, -16 + (v * 64) / 100, -64, 63);
            cu_op_tset(P_E4, v127, 0, 127);
        } else
#endif
#if FELUCCA_GRAIN
        if (e == ENGI_GRAIN) {
            cu_op_tset(P_E4, v127, 0, 127);
            cu_op_tset(P_E2, 24 + (v * 96) / 100, 0, 127);
        } else
#endif
#if FELUCCA_QUAD
        if (e == ENGI_QUAD) {
            cu_op_tset(P_E6, (v * 108) / 100, 0, 127);
            cu_op_tset(P_E5, (v * 72) / 100, 0, 127);
            cu_op_tset(P_E7, -64 + (v * 127) / 100, -64, 63);
        } else
#endif
#if FELUCCA_PROPHET
        if (e == ENGI_PROPHET) {
            int32_t pw = -48 + (v * 96) / 100;
            cu_op_tset(P_E4, pw, -63, 63);
            cu_op_tset(P_E5, -pw / 2, -63, 63);
            cu_op_tset(P_E1, -24 + (v * 68) / 100, -63, 63);
        } else
#endif
#if FELUCCA_CZ
        if (e == ENGI_CZ) {
            cz_dset(&trk[CR_PART_CHORD], 2u, 3u, (v * 52) / 100);  /* Line 2 Fine Detune */
            cz_dset(&trk[CR_PART_CHORD], 35u, 3u, (v * 68) / 100); /* CZ Vibrato Depth */
        } else
#endif
        if (e == ENGI_FM6) {
            cu_op_tset(P_E1, -4 + (v * 11) / 100, -7, 7);
            cu_op_tset(P_E6, (v * 88) / 100, 0, 127);
        } else if (e == 7u) {
            cu_op_tset(P_E4, (v * 6) / 100, 0, 6);
            cu_op_tset(P_E7, v < 30 ? 0 : v < 72 ? 1 : 2, 0, 2);
        } else {
            song.g[G_CDEPTH] = (int16_t)cu_op_clamp(16 + v, 0, 127);
            cu_op_tset(P_REL, 24 + (v * 76) / 100, 0, 127);
        }
        break;
    }

    case OP_M_DIRT: {
        int32_t lo = v > 45 ? ((v - 45) * 46) / 55 : 0;
        cu_send_set(0, P_DIST, (v * 114) / 100);
        xfp[XP_DWOW] = (int16_t)cu_op_clamp(8 + (v * 116) / 100, 0, 127);
        xfp[XP_DTONE] = (int16_t)cu_op_clamp(96 - (v * 72) / 100, 0, 127);
        xfp[XP_FLOW] = (int16_t)cu_op_clamp(lo, 0, 127);
        if (lo > 0 && !xfp[XP_FON])
            xfp[XP_FON] = 2;
#if FELUCCA_VA
        if (e == ENGI_VA)
            cu_op_tset(P_E3, (v * 92) / 100, 0, 127);
#endif
        if (e == 7u)
            cu_op_tset(P_E6, (v * 110) / 100, 0, 127);
        cu_op_sync_dsp();
        break;
    }

    case OP_M_SPACE:
        cu_op_apply_space_val(v);
        cu_op_sync_dsp();
        break;
    default:
        break;
    }
}

static void cu_op_apply(uint32_t k)
{
    cu_op_apply_val(k, (int32_t)cu_op.m[k & 3u]);
}

static void cu_op_cc_out(uint32_t cc, uint32_t v127)
{
    if ((cr_cc_mode & 2u) && cc < 128u)
        cu_cc_send(0, cc, v127);
}

/* Universal 7-Engine OP-1 ADSR & Glide Bridge (0..100%) */
static uint8_t cu_op_env_get(uint32_t k)
{
    static const uint8_t PID[4] = {P_ATK, P_DEC, P_SUS, P_REL};
    const track_t *t = &trk[CR_PART_CHORD];
    uint32_t e = t->eng_req % NENGINES;
    int32_t v = 0;
    k &= 3u;
#if FELUCCA_VA
    if (e == ENGI_VA) {
        v = ENGINES[ENGI_VA]->deep->get(t, 10u, k);
        return (uint8_t)cu_op_clamp((v * 100 + 63) / 127, 0, 100);
    }
#endif
#if FELUCCA_PROPHET
    if (e == ENGI_PROPHET) {
        v = ENGINES[ENGI_PROPHET]->deep->get(t, 7u, k);
        return (uint8_t)cu_op_clamp((v * 100 + 63) / 127, 0, 100);
    }
#endif
#if FELUCCA_QUAD
    if (e == ENGI_QUAD) {
        v = ENGINES[ENGI_QUAD]->deep->get(t, 12u, k);
        return (uint8_t)cu_op_clamp((v * 100 + 63) / 127, 0, 100);
    }
#endif
    if (e == ENGI_FM6) {
        v = ENGINES[ENGI_FM6]->deep->get(t, k == 2u ? 20u : 19u, k);
        return (uint8_t)cu_op_clamp(k == 2u ? (v * 100) / 99 : ((99 - v) * 100) / 80, 0, 100);
    }
#if FELUCCA_CZ
    if (e == ENGI_CZ) {
        v = ENGINES[ENGI_CZ]->deep->get(t, k == 2u ? 16u : 15u, k == 2u ? 1u : k);
        return (uint8_t)cu_op_clamp(k == 2u ? (v * 100) / 99 : ((99 - v) * 100) / 76, 0, 100);
    }
#endif
    return (uint8_t)cu_op_clamp((t->p[PID[k]] * 100 + 63) / 127, 0, 100);
}

static void cu_op_env_set(uint32_t k, int32_t pct)
{
    static const uint8_t PID[4] = {P_ATK, P_DEC, P_SUS, P_REL};
    track_t *t = &trk[CR_PART_CHORD];
    uint32_t e = t->eng_req % NENGINES;
    int32_t v127;
    k &= 3u;
    pct = cu_op_clamp(pct, 0, 100);
    v127 = (pct * 127 + 50) / 100;
#if FELUCCA_VA
    if (e == ENGI_VA) {
        ENGINES[ENGI_VA]->deep->set(t, 10u, k, v127);
        return;
    }
#endif
#if FELUCCA_PROPHET
    if (e == ENGI_PROPHET) {
        ENGINES[ENGI_PROPHET]->deep->set(t, 7u, k, v127);
        if (k == 3u && v127 > 0)
            ENGINES[ENGI_PROPHET]->deep->set(t, 8u, 1u, 1);
        return;
    }
#endif
#if FELUCCA_QUAD
    if (e == ENGI_QUAD) {
        ENGINES[ENGI_QUAD]->deep->set(t, 12u, k, (k == 1u || k == 3u) && v127 > 126 ? 126 : v127);
        return;
    }
#endif
    if (e == ENGI_FM6) {
        uint32_t op;
        for (op = 0; op < 6u; op++) {
            uint32_t pg = 19u + op * 2u;
            if (k == 2u) ENGINES[ENGI_FM6]->deep->set(t, pg + 1u, 2u, (pct * 99) / 100);
            else ENGINES[ENGI_FM6]->deep->set(t, pg, k, 99 - (pct * (k == 3u ? 82 : 79)) / 100);
        }
        return;
    }
#if FELUCCA_CZ
    if (e == ENGI_CZ) {
        uint32_t ln;
        for (ln = 0; ln < 2u; ln++) {
            uint32_t pg = ln ? 30u : 15u;
            if (k == 2u) {
                ENGINES[ENGI_CZ]->deep->set(t, pg + 1u, 1u, (pct * 99) / 100);
            } else if (k == 3u) {
                int32_t r = 99 - (pct * 78) / 100;
                ENGINES[ENGI_CZ]->deep->set(t, pg, 2u, r);
                ENGINES[ENGI_CZ]->deep->set(t, pg, 3u, r);
            } else {
                ENGINES[ENGI_CZ]->deep->set(t, pg, k, 99 - (pct * 74) / 100);
            }
        }
        return;
    }
#endif
    cu_op_tset(PID[k], v127, 0, 127);
}

static uint8_t cu_op_glide_get(void)
{
    const track_t *t = &trk[CR_PART_CHORD];
    uint32_t e = t->eng_req % NENGINES;
    int32_t v;
#if FELUCCA_PROPHET
    if (e == ENGI_PROPHET)
        v = ENGINES[ENGI_PROPHET]->deep->get(t, 17u, 3u);
    else
#endif
    if (e == ENGI_FM6)
        v = ENGINES[ENGI_FM6]->deep->get(t, 35u, 1u);
    else
        v = t->p[P_GLIDE];
    return (uint8_t)cu_op_clamp((v * 100 + 63) / 127, 0, 100);
}

static void cu_op_glide_set(int32_t pct)
{
    track_t *t = &trk[CR_PART_CHORD];
    uint32_t e = t->eng_req % NENGINES;
    int32_t g127 = (cu_op_clamp(pct, 0, 100) * 127 + 50) / 100;
#if FELUCCA_PROPHET
    if (e == ENGI_PROPHET)
        ENGINES[ENGI_PROPHET]->deep->set(t, 17u, 3u, g127);
    else
#endif
    if (e == ENGI_FM6)
        ENGINES[ENGI_FM6]->deep->set(t, 35u, 1u, g127);
    else
        cu_op_tset(P_GLIDE, g127, 0, 127);
}

static void cu_op_glide_step(int32_t s)
{
    int32_t nv = cu_op_clamp((int32_t)cu_op_glide_get() + (kn.snap ? (s > 0 ? 15 : -15) : s * 4), 0, 100);
    cu_op_glide_set(nv);
    cu_op.hit = 140;
    cu_popup_num(nv, 0, "%", "GLIDE", CR_COL_ORANGE, 0, 100, 10);
}

static void cu_op_env_shape_next(void)
{
    static const char *const ENM[6] = {"ENV \267 PLUCK", "ENV \267 STAB", "ENV \267 KEYS",
                                       "ENV \267 PAD", "ENV \267 SWELL", "ENV \267 DRONE"};
    static const uint8_t ESHP[6][4] = {
        {0, 26, 0, 24}, {0, 36, 48, 22}, {4, 58, 66, 46},
        {42, 68, 86, 72}, {74, 72, 92, 86}, {56, 80, 100, 96}
    };
    uint32_t k, sh = cu_op.env_shape % 6u;
    cu_op_init();
    cu_op.env_shape = (uint8_t)(sh + 1u);
    for (k = 0; k < 4u; k++)
        cu_op_env_set(k, ESHP[sh][k]);
    cu_op.spark = 180;
    cu_op.hit = 200;
    cu_message(ENM[sh], CR_COL_ORANGE);
}

static void cu_op_undo_snap(void)
{
    uint32_t k;
    cu_op.undo_eng = (uint8_t)(trk[CR_PART_CHORD].eng_req % NENGINES);
    cu_op.undo_pos = cs.sound;
    cu_op.undo_vibe = cu_op.vibe;
    for (k = 0; k < 4u; k++) {
        cu_op.undo_m[k] = cu_op.m[k];
        cu_op.undo_p[k] = cu_op.p[k];
    }
    cu_op.undo_ok = 1;
}

static void cu_op_dice_undo(void)
{
    uint32_t k;
    cu_op_init();
    if (!cu_op.undo_ok)
        return;
    cu_pos_sync();
    cu_pool_load(0, cu_op.undo_eng, cu_op.undo_pos);
    cu_sends_to_fx();
    cu_op.morph_rem = 0;
    cu_op.vibe = cu_op.undo_vibe;
    for (k = 0; k < 4u; k++) {
        cu_op.m[k] = cu_op.undo_m[k];
        cu_op.p[k] = cu_op.undo_p[k];
        cu_op_apply(k);
    }
    cu_op_sync_dsp();
    cu_op_apply_space_val((int32_t)cu_op.eff[OP_M_SPACE]);
    cu_op.undo_ok = 0;
    cu_op.hit = 210;
    cu_message("Undo Dice!", CR_COL_BLUE);
}

static void cu_op_apply_vibe(uint32_t idx, int jitter)
{
    uint32_t k;
    const op_vibe_t *vb;
    cu_op_init();
    if (CR_RES2_GONE(OP_VIBES))
        return;
    idx %= OP_NVIBES;
    cu_op.vibe = (uint8_t)idx;
    vb = &OP_VIBES[idx];
    {
        int32_t base[4] = {vb->tone, vb->morph, vb->dirt, vb->space};
        cu_op.morph_rem = 0;
        for (k = 0; k < OP_M_N; k++) {
            int32_t jit = jitter ? ((int32_t)((cu_op_rand() % 19u)) - 9) : 0;
            cu_op.m[k] = (uint8_t)cu_op_clamp(base[k] + jit, 4, 98);
            cu_op_apply(k);
        }
    }
    xfp[XP_DSYNC] = 1;
    xfp[XP_DDIV] = (int16_t)vb->ddiv;
    cu_op_env_set(0u, vb->atk + (jitter ? ((int32_t)(cu_op_rand() % 7u) - 3) : 0));
    cu_op_env_set(3u, vb->rel + (jitter ? ((int32_t)(cu_op_rand() % 13u) - 6) : 0));
    cu_op.env_shape = 0;
    cu_op.spark = 255;
    cu_op.hit = 255;
    cu_op.seed = (uint8_t)(cu_op_rand() & 255u);
    cu_message(vb->name, CR_COL_YELLOW);
}

static void cu_op_spark_ex(int save_undo)
{
    uint32_t r = cu_op_rand();
    cu_op_init();
    if (save_undo)
        cu_op_undo_snap();
    cu_op_apply_vibe((cu_op.vibe + 1u + (r % (OP_NVIBES - 1u))) % OP_NVIBES, 1);
}

static void cu_op_spark(void)
{
    cu_op_spark_ex(1);
}

static void cu_op_dice(void)
{
    uint32_t neng = 0, cur, r, e, np, pos;
    char msg[24];
    cu_op_init();
    cu_op_undo_snap();
    cu_engine_at(0, &neng);
    if (!neng)
        return;
    cur = (uint32_t)cu_engine_rank(trk[CR_PART_CHORD].eng_req % NENGINES);
    r = neng > 1u ? (cur + 1u + (cu_op_rand() % (neng - 1u))) % neng : 0u;
    e = cu_engine_at(r, 0);
    cu_pos_sync();
    np = pool_count(e);
    pos = np > 1u ? (1u + (cu_op_rand() % (np - 1u))) : 0u;
    cu_pool_load(0, e, pos);
    cu_sends_to_fx();
    cu_op_spark_ex(0);
    cu_cpy(msg, "DICE \267 ", sizeof msg);
    cu_cat(msg, ENGINES[e % NENGINES]->name, sizeof msg);
    cu_message(msg, CR_COL_MAGENTA);
}

static void cu_op_reset(void)
{
    uint32_t k;
    cu_op_init();
    cu_op.morph_rem = 0;
    cu_op.p[0] = cu_op.p[1] = cu_op.p[2] = cu_op.p[3] = 0;
    cu_op.lfo[OP_L_RATE] = 0;
    cu_op.lfo_cur = 0;
    cu_op.m[OP_M_TONE] = 75;
    cu_op.m[OP_M_MORPH] = 35;
    cu_op.m[OP_M_DIRT] = 0;
    cu_op.m[OP_M_SPACE] = 25;
    for (k = 0; k < OP_M_N; k++)
        cu_op_apply(k);
    cu_op_sync_dsp();
    xfp[XP_FON] = 0;
    xfp[XP_FHIGH] = 127;
    xfp[XP_FLOW] = 0;
    cu_op.focus = 4;
    cu_message("OP-1 Clean Reset", CR_COL_WHITE);
}

static void cu_op_scene_load(uint32_t idx)
{
    static const uint8_t SCOL[4] = {CR_COL_BLUE, CR_COL_ORANGE, CR_COL_GREEN, CR_COL_PURPLE};
    uint32_t k;
    char msg[16];
    const op_scene_t *sc;
    cu_op_init();
    idx &= 3u;
    cu_op.scene = (uint8_t)idx;
    sc = &cu_op.sc[idx];
    cu_op.toy = (uint8_t)(sc->toy % OP_TOY_N);
    for (k = 0; k < 4u; k++) {
        cu_op.morph_tgt[k] = sc->m[k];
        cu_op.p[k] = sc->p[k];
        cu_op.lfo[k] = sc->lfo[k];
    }
    cu_op.morph_rem = 20u; /* silky ~320 ms smooth crossfade morph! */
    cu_op.lfo_cur = 0;
    cu_op_sync_dsp();
    cu_op_apply_space_val((int32_t)cu_op.eff[OP_M_SPACE]);
    cu_op.hit = 230;
    cu_op.spark = 180;
    cu_cpy(msg, "Scene A", sizeof msg);
    msg[6] = (char)('A' + idx);
    cu_message(msg, SCOL[idx]);
    cu_op_cc_out(9u, idx * 32u + 16u);
}

static void cu_op_scene_save(void)
{
    uint32_t k;
    char msg[16];
    op_scene_t *sc;
    cu_op_init();
    sc = &cu_op.sc[cu_op.scene & 3u];
    sc->toy = cu_op.toy;
    for (k = 0; k < 4u; k++) {
        sc->m[k] = cu_op.m[k];
        sc->p[k] = cu_op.p[k];
        sc->lfo[k] = cu_op.lfo[k];
    }
    cu_op.spark = 220;
    cu_cpy(msg, "Scene A Saved", sizeof msg);
    msg[6] = (char)('A' + (cu_op.scene & 3u));
    cu_message(msg, CR_COL_YELLOW);
}

static void cu_op_scene_next(void)
{
    cu_op_init();
    cu_op_scene_load((cu_op.scene + 1u) & 3u);
}

/* Direct SELECT encoder step inside OP-1 Studio: glide seamlessly across all 5 OP-1 Worlds! */
static void cu_op_world_step(int32_t s)
{
    cu_op_init();
    cu_op.kmode = (uint8_t)(((int32_t)cu_op.kmode + (s > 0 ? 1 : -1) + (int32_t)OP_KMODE_N) % (int32_t)OP_KMODE_N);
    cu_op.hit = 160;
    cu_hot.until = 0;
}

static int cu_op_in_env(void)
{
    cu_op_init();
    return cu_op.kmode == OP_KMODE_ENV;
}

static int cu_op_in_tape(void)
{
    cu_op_init();
    return cu_op.kmode == OP_KMODE_PUNCH;
}

static int cu_op_in_lab(void)
{
    cu_op_init();
    return cu_op.kmode == OP_KMODE_LAB;
}

static int cu_op_in_play(void)
{
    cu_op_init();
    return cu_op.kmode == OP_KMODE_PLAY;
}

static int cu_op_fx_live(void)
{
    cu_op_init();
    return cu_op.p[OP_P_STUT] != 0u || cu_op.p[OP_P_BRAKE] > 5u || cu_op.p[OP_P_CRUSH] > 5u || cu_op.p[OP_P_FREEZE] > 5u;
}

/* Direct zero-combo 1-Finger Chord Progression Dial on ALGORITHM knob inside PLAY World! */
static void cu_op_prog_step(int32_t s)
{
    char nm[CRPG_NAME + 1], msg[24];
    int32_t cur = cs.prog_on ? (int32_t)cs.prog_sel + 1 : 0;
    int32_t nxt = cur + (s > 0 ? 1 : -1);
    cu_op_init();
    while (nxt > 0 && nxt <= (int32_t)CRPG_N && !crp_nkeys((uint32_t)(nxt - 1)))
        nxt += (s > 0 ? 1 : -1);
    if (nxt < 0) {
        nxt = (int32_t)CRPG_N;
        while (nxt > 0 && !crp_nkeys((uint32_t)(nxt - 1)))
            nxt--;
    } else if (nxt > (int32_t)CRPG_N) {
        nxt = 0;
    }
    if (nxt == 0) {
        cu_prog_set(0);
        cs.prog_off = 0;
        cu_message("Keys: Chords", CR_COL_GREEN);
    } else {
        cs.prog_sel = (uint8_t)(nxt - 1);
        cs.prog_off = 0;
        cu_prog_fit();
        cu_prog_set(1);
        crp_name(cs.prog_sel, nm);
        cu_cpy(msg, "PROG \267 ", sizeof msg);
        cu_cat(msg, nm, sizeof msg);
        cu_message(msg, CR_COL_PURPLE);
    }
    cu_op.hit = 180;
}

static int cu_op_home_tap(void)
{
    cu_op_init();
    if (cu_op.kmode != OP_KMODE_SCULPT) {
        cu_op.kmode = OP_KMODE_SCULPT;
        cu_op.hit = 180;
        cu_hot.until = 0;
        return 1;
    }
    return 0;
}

/* Direct zero-combo Synth Engine Switcher on PRESETS knob inside LAB World! */
static void cu_op_eng_step(int32_t s)
{
    uint32_t neng = 0, cur, nxt, e, pos, n;
    char msg[24];
    cu_op_init();
    cu_engine_at(0, &neng);
    if (!neng)
        return;
    cur = (uint32_t)cu_engine_rank(trk[CR_PART_CHORD].eng_req % NENGINES);
    nxt = (uint32_t)(((int32_t)cur + (s > 0 ? 1 : -1) + (int32_t)neng) % (int32_t)neng);
    e = cu_engine_at(nxt, 0);
    cu_pos_sync();
    n = pool_count(e);
    pos = cs.pool_pos[0][eng_rank(e)];
    if (pos >= n)
        pos = n > 1u ? 1u : 0u;
    cu_pool_load(0, e, pos);
    cu_sends_to_fx();
    cu_op.hit = 220;
    cu_op.spark = 160;
    cu_cpy(msg, "ENG \267 ", sizeof msg);
    cu_cat(msg, ENGINES[e % NENGINES]->name, sizeof msg);
    cu_message(msg, CR_COL_BLUE);
}

static void cu_op_knob(uint32_t knob, int32_t s)
{
    int32_t step, nv;
    cu_op_init();
    knob &= 3u;
    cu_op.focus = (uint8_t)knob;

    if (cs.view == V_PLAY && cu_op.kmode == OP_KMODE_ENV) {
        step = kn.snap ? (s > 0 ? 10 : -10) : s * 3;
        nv = cu_op_clamp((int32_t)cu_op_env_get(knob) + step, 0, 100);
        cu_op_env_set(knob, nv);
        cu_op.env_shape = 0;
        cu_op.hit = 140;
        cu_hot_set(CU_HOT_OP1, knob);
        return;
    }

    if (cs.view == V_PLAY && cu_op.kmode == OP_KMODE_PUNCH) {
        if (knob == OP_P_STUT) {
            nv = cu_op_clamp((int32_t)cu_op.p[OP_P_STUT] + (s > 0 ? 1 : -1), 0, (int32_t)OP_ST_N - 1);
            cu_op.p[OP_P_STUT] = (uint8_t)nv;
            cu_op_cc_out(114u, (uint32_t)((nv * 127) / ((int32_t)OP_ST_N - 1)));
        } else {
            step = kn.snap ? (s > 0 ? 20 : -20) : s * 4;
            nv = cu_op_clamp((int32_t)cu_op.p[knob] + step, 0, 100);
            cu_op.p[knob] = (uint8_t)nv;
            cu_op_cc_out(114u + knob, (uint32_t)((nv * 127 + 50) / 100));
        }
        cu_op_sync_dsp();
        if (knob == OP_P_FREEZE)
            cu_op_apply_space_val((int32_t)cu_op.eff[OP_M_SPACE]);
        cu_hot_set(CU_HOT_OP1, knob);
        return;
    }

    if (cs.view == V_PLAY && cu_op.kmode == OP_KMODE_MOTION) {
        static const uint8_t LMAX[4] = {8, 100, 4, 5};
        if (knob == OP_L_DEPTH) {
            step = kn.snap ? (s > 0 ? 10 : -10) : s * 4;
            nv = cu_op_clamp((int32_t)cu_op.lfo[OP_L_DEPTH] + step, 0, 100);
        } else {
            nv = cu_op_clamp((int32_t)cu_op.lfo[knob] + (s > 0 ? 1 : -1), 0, (int32_t)LMAX[knob]);
        }
        cu_op.lfo[knob] = (uint8_t)nv;
        if (!cu_op.lfo[OP_L_RATE]) {
            uint32_t k;
            cu_op.lfo_cur = 0;
            for (k = 0; k < OP_M_N; k++)
                cu_op_apply(k);
        }
        cu_hot_set(CU_HOT_OP1, knob);
        return;
    }

    if (cs.view == V_PLAY && cu_op.kmode == OP_KMODE_LAB) {
        if (knob == 0u) {
            cu_op_scene_load((uint32_t)(((int32_t)cu_op.scene + (s > 0 ? 1 : 3)) & 3));
        } else if (knob == 1u) {
            cu_op.toy = (uint8_t)(((int32_t)cu_op.toy + (s > 0 ? 1 : -1) + (int32_t)OP_TOY_N) % (int32_t)OP_TOY_N);
            cu_op.hit = 200;
        } else if (knob == 2u) {
            cu_op_apply_vibe((uint32_t)(((int32_t)cu_op.vibe + (s > 0 ? 1 : (int32_t)OP_NVIBES - 1)) % (int32_t)OP_NVIBES), 0);
        } else {
            if (s > 0) cu_op_dice();
            else if (cu_op.undo_ok) cu_op_dice_undo();
            else cu_op_spark();
        }
        cu_hot_set(CU_HOT_OP1, knob);
        return;
    }

    if (cs.view == V_PLAY && cu_op.kmode == OP_KMODE_PLAY) {
        if (knob == 0u) {
            cr_post(CRE_VOICING, 0, 0, s);
        } else if (knob == 1u) {
            int32_t cur = cs.perform_on ? (int32_t)(cs.perf_sel % 7u) + 1 : 0;
            nv = cu_op_clamp(cur + (s > 0 ? 1 : -1), 0, 7);
            if (nv == 0) {
                if (cs.perform_on) cu_perf_toggle();
            } else {
                cu_perf_pick((uint32_t)(nv - 1));
                if (!cs.perform_on) cu_perf_toggle();
            }
        } else if (knob == 2u) {
            if (!cs.perform_on) cu_perf_toggle();
            cu_param_turn(0, cu_perf_mode(0), CU_PERF_MAIN[cu_perf_mode(0)], s, 0);
        } else {
            if (!cs.bass_on) {
                if (s > 0) {
                    if (!cs.bass_sound) cs.bass_sound = (uint16_t)(cu_part_pos(1) + 1u);
                    cs.bass_on = 1;
                    cr_post(CRE_BASS, 0, 0, 1);
                }
            } else if (s < 0 && cr_snap.bass_voicing <= -2) {
                cs.bass_on = 0;
                cr_post(CRE_BASS, 0, 0, 0);
            } else {
                cr_post(CRE_BASS_VOICING, 0, 0, s);
            }
        }
        cu_op.hit = 150;
        cu_hot_set(CU_HOT_OP1, knob);
        return;
    }

    cu_op.morph_rem = 0;
    step = kn.snap ? (s > 0 ? 10 : -10) : s * 2;
    nv = cu_op_clamp((int32_t)cu_op.m[knob] + step, 0, 100);
    cu_op.m[knob] = (uint8_t)nv;
    cu_op_apply(knob);
    cu_op_cc_out(12u + knob, (uint32_t)((nv * 127 + 50) / 100));
    if (cs.view == V_PLAY) {
        cu_hot_set(CU_HOT_OP1, knob);
    } else {
        cu_popup_num(nv, 0, "%", OP_MAC_NAME[knob], OP_MAC_COL[knob], 0, 100, 10);
    }
}

static void cu_op_toggle_sculpt(void)
{
    cu_op_init();
    if (cs.view == V_PLAY) {
        cu_op.kmode = cu_op.kmode == OP_KMODE_PLAY ? OP_KMODE_SCULPT : OP_KMODE_PLAY;
        cu_message(cu_op.kmode == OP_KMODE_PLAY ? "Knobs: Play" : "Knobs: Sculpt",
                   cu_op.kmode == OP_KMODE_PLAY ? CR_COL_BLUE : CR_COL_GREEN);
    } else {
        cu_op.sculpt_on ^= 1u;
        cu_message(cu_op.sculpt_on ? "Sculpt: On" : "Sculpt: Play",
                   cu_op.sculpt_on ? CR_COL_GREEN : CR_COL_BLUE);
    }
}

/* OPT + PLAY: power shortcut cycling SYN -> TAPE -> LFO -> LAB -> SYN */
static void cu_op_toggle_punch(void)
{
    cu_op_init();
    if (cs.view != V_PLAY) {
        cu_op.prev_view = cs.view;
        cs.view = V_PLAY;
        cu_op.kmode = OP_KMODE_PUNCH;
    } else {
        cu_op.kmode = (uint8_t)((cu_op.kmode + 1u) % OP_KMODE_N);
    }
    cu_op.hit = 180;
}

static void cu_op_toggle_view(void)
{
    cu_op_init();
    if (cs.view == V_PLAY) {
        cs.view = cu_op.prev_view < V_PLAY ? cu_op.prev_view : V_CHORD;
        cu_message(CU_VIEW[cs.view % V_N], CR_COL_WHITE);
    } else {
        cu_op.prev_view = cs.view;
        cs.view = V_PLAY;
        if (cu_op.kmode == OP_KMODE_PLAY)
            cu_op.kmode = OP_KMODE_SCULPT;
        cu_message("OP-1 Studio", CR_COL_ORANGE);
    }
}

static void cu_op_toy_next(void)
{
    char m[24];
    cu_op_init();
    cu_op.toy = (uint8_t)((cu_op.toy + 1u) % OP_TOY_N);
    cu_op.hit = 220;
    cu_cpy(m, "Toy: ", sizeof m);
    cu_cat(m, OP_TOY_NAME[cu_op.toy], sizeof m);
    cu_message(m, OP_TOY_COL[cu_op.toy]);
}

/* Session Flash Persistence inside cr_session_t.rsv_end[12] (zero size/format change!) */
static void cu_op_sess_save(uint8_t out[12])
{
    uint32_t k;
    cu_op_init();
    out[0] = OP_SESS_MAGIC;
    out[1] = (uint8_t)((cu_op.toy & 7u) | ((cu_op.kmode & 3u) << 3) | ((cu_op.scene & 3u) << 5) | (cu_op.sculpt_on ? 0x80u : 0u));
    for (k = 0; k < 4u; k++) {
        out[2u + k] = cu_op.m[k];
        out[6u + k] = cu_op.lfo[k];
    }
    out[10] = (uint8_t)((cu_op.p[OP_P_CRUSH] & 0x7Fu) | ((cu_op.kmode & 4u) ? 0x80u : 0u));
    out[11] = cu_op.p[OP_P_FREEZE];
}

static void cu_op_sess_load(const uint8_t in[12])
{
    uint32_t k;
    cu_op_init();
    if (in[0] != OP_SESS_MAGIC) {
        /* First power-on after upgrading from stock ChoralRoot -> greet user directly inside OP-1 Studio! */
        cs.view = V_PLAY;
        return;
    }
    cu_op.toy = (uint8_t)(in[1] & 7u);
    cu_op.kmode = (uint8_t)(((in[1] >> 3) & 3u) | ((in[10] & 0x80u) ? 4u : 0u));
    if (cu_op.kmode >= OP_KMODE_N) cu_op.kmode = 0u;
    cu_op.scene = (uint8_t)((in[1] >> 5) & 3u);
    cu_op.sculpt_on = (uint8_t)((in[1] >> 7) & 1u);
    for (k = 0; k < 4u; k++) {
        cu_op.m[k] = in[2u + k] <= 100u ? in[2u + k] : 50u;
        cu_op.lfo[k] = in[6u + k];
    }
    if (cu_op.lfo[0] > 8u) cu_op.lfo[0] = 0;
    if (cu_op.lfo[1] > 100u) cu_op.lfo[1] = 40;
    if (cu_op.lfo[2] > 4u) cu_op.lfo[2] = 1;
    if (cu_op.lfo[3] > 5u) cu_op.lfo[3] = 4;
    cu_op.p[OP_P_STUT] = 0;
    cu_op.p[OP_P_BRAKE] = 0;
    cu_op.p[OP_P_CRUSH] = (in[10] & 0x7Fu) <= 100u ? (uint8_t)(in[10] & 0x7Fu) : 0u;
    cu_op.p[OP_P_FREEZE] = in[11] <= 100u ? in[11] : 0u;
    for (k = 0; k < OP_M_N; k++)
        cu_op_apply(k);
    cu_op_sync_dsp();
}

/* Poll incoming MPC Q-Link MIDI CCs from cr_out.c lock-free ring (called from cu_midi_poll) */
static void cu_op_midi_poll(void)
{
    uint8_t cc, v;
    uint32_t ch = cu_cc_ch(0);
    while (cr_op_cc_take(&cc, &v)) {
        if (ch && crm_echo_hit(&cu_echo, ch - 1u, cc, v, cu_now()))
            continue;
        cu_op_init();
        if (cc >= 12u && cc <= 15u) {
            uint32_t k = cc - 12u;
            cu_op.morph_rem = 0;
            cu_op.m[k] = (uint8_t)((v * 100u + 63u) / 127u);
            cu_op.focus = (uint8_t)k;
            cu_op_apply(k);
            if (cs.view == V_PLAY) cu_hot_set(CU_HOT_OP1, k);
        } else if (cc == 114u) {
            cu_op.p[OP_P_STUT] = (uint8_t)((v * (uint32_t)OP_ST_N) / 128u);
            cu_op_sync_dsp();
        } else if (cc >= 115u && cc <= 117u) {
            uint32_t k = cc - 114u;
            cu_op.p[k] = (uint8_t)((v * 100u + 63u) / 127u);
            cu_op_sync_dsp();
            if (k == OP_P_FREEZE)
                cu_op_apply_space_val((int32_t)cu_op.eff[OP_M_SPACE]);
        } else if (cc == 9u) {
            cu_op_scene_load(v >> 5);
        } else if (cc == 118u && v >= 64u) {
            cu_op_spark();
        } else if (cc == 119u && v >= 64u) {
            cu_op_dice();
        }
    }
}

/* Step Living OP-1 MOTION LFO (BPM-synced, 5 shapes, 6 destinations) */
static void cu_op_lfo_tick(uint32_t dt)
{
    static const uint16_t RATE_MUL[9] = {0, 8, 16, 32, 64, 128, 256, 512, 1024};
    uint32_t r = cu_op.lfo[OP_L_RATE], dep = cu_op.lfo[OP_L_DEPTH], shp = cu_op.lfo[OP_L_SHAPE], dst = cu_op.lfo[OP_L_DEST];
    uint32_t bpm = cs.bpm ? cs.bpm : 120u;
    uint16_t prev = cu_op.lfo_ph, next;
    int32_t w = 0;

    if (!r || !dep)
        return;
    next = (uint16_t)(prev + ((bpm * RATE_MUL[r > 8u ? 8u : r] * dt) >> 13));
    cu_op.lfo_ph = next;

    if (next < prev) {
        cu_op.lfo_step_v = (int16_t)((int32_t)(cu_op_rand() & 255u) - 128);
        cu_op.lfo_drift = (int16_t)((int32_t)(cu_op_rand() & 255u) - 128);
    }

    switch (shp) {
    case 0u: w = cr_sin(next) >> 7; break;
    case 1u:
        cu_op.lfo_step_v = (int16_t)(cu_op.lfo_step_v + ((cu_op.lfo_drift - cu_op.lfo_step_v) >> 4));
        w = cu_op.lfo_step_v;
        break;
    case 2u: w = cu_op.lfo_step_v; break;
    case 3u:
        w = (cr_sin(next) >> 7);
        w = (w * w * (w < 0 ? -1 : 1)) >> 7;
        break;
    default: w = next < 16384u ? 120 : -80; break;
    }
    cu_op.lfo_cur = (int8_t)cu_op_clamp(w, -127, 127);

    {
        int32_t ofs = (w * (int32_t)dep * 44) >> 14;
        if (dst < 4u) {
            cu_op_apply_val(dst, (int32_t)cu_op.m[dst] + ofs);
        } else if (dst == 4u) {
            cu_op_apply_val(OP_M_TONE, (int32_t)cu_op.m[OP_M_TONE] + ofs);
            cu_op_apply_val(OP_M_MORPH, (int32_t)cu_op.m[OP_M_MORPH] - (ofs >> 1));
        } else {
            cu_op_apply_val(OP_M_TONE, (int32_t)cu_op.m[OP_M_TONE] + ofs);
            cu_op_apply_val(OP_M_MORPH, (int32_t)cu_op.m[OP_M_MORPH] + ((ofs * 3) >> 2));
            cu_op_apply_val(OP_M_DIRT, (int32_t)cu_op.m[OP_M_DIRT] + (ofs >> 2));
            cu_op_apply_val(OP_M_SPACE, (int32_t)cu_op.m[OP_M_SPACE] - (ofs >> 2));
        }
    }
}

static void cu_op_tick(uint32_t now)
{
    const cr_snap_t *sn = &cr_snap;
    uint32_t dt, i, w = scope_w, csig, tspd = 255u;
    int32_t peak = 0;
    cu_op_init();
    dt = cu_op.last_ms ? now - cu_op.last_ms : 16u;
    if (dt > 80u)
        dt = 80u;
    cu_op.last_ms = now;
#if CR_OP_DSP
    op_dsp.bpm_hi = (uint8_t)(cs.bpm > 255u ? 255u : cs.bpm ? cs.bpm : 120u);
    tspd = op_dsp.tape_spd;
#endif

    /* Smooth 300ms Scene Crossfade Morph */
    if (cu_op.morph_rem) {
        uint32_t k;
        cu_op.morph_rem--;
        for (k = 0; k < OP_M_N; k++) {
            int32_t cur = cu_op.m[k], tgt = cu_op.morph_tgt[k];
            if (!cu_op.morph_rem)
                cu_op.m[k] = (uint8_t)tgt;
            else
                cu_op.m[k] = (uint8_t)(cur + (tgt - cur) / (int32_t)(cu_op.morph_rem + 1u));
            cu_op_apply(k);
        }
    }

    cu_op_lfo_tick(dt);

    /* Expressive Poly-Aftertouch bloom in Playground */
    if (cs.touch && cs.view == V_PLAY) {
        uint32_t target_at = sn->ci.sounding ? cu.last_at : 0u;
        uint32_t prev_at = cu_op.at_smooth;
        cu_op.at_smooth = (uint8_t)((prev_at * 3u + target_at) >> 2);
        if (cu_op.at_smooth != prev_at && !cu_op.lfo[OP_L_RATE]) {
            cu_op_apply_val(OP_M_TONE, (int32_t)cu_op.m[OP_M_TONE] + (int32_t)(cu_op.at_smooth * 24u / 127u));
            cu_op_apply_val(OP_M_MORPH, (int32_t)cu_op.m[OP_M_MORPH] + (int32_t)(cu_op.at_smooth * 18u / 127u));
        }
    } else if (cu_op.at_smooth) {
        cu_op.at_smooth = 0;
    }

    for (i = 0; i < 64u; i++) {
        int32_t v = scope_buf[(w - 1u - i * 4u) & (SCOPE_N - 1u)];
        if (v < 0) v = -v;
        if (v > peak) peak = v;
    }
    peak = (peak * 255) / 14000;
    if (peak > 255) peak = 255;
    if (cu_op.at_smooth > 16u) {
        peak += (int32_t)(cu_op.at_smooth >> 1);
        if (peak > 255) peak = 255;
    }
    if (peak > (int32_t)cu_op.level)
        cu_op.level = (uint8_t)((cu_op.level + (uint32_t)peak * 3u) >> 2);
    else
        cu_op.level = (uint8_t)((cu_op.level * 5u + (uint32_t)peak) / 6u);

    csig = (uint32_t)sn->ci.sounding | ((uint32_t)sn->ci.root_pc << 4) |
           ((uint32_t)sn->ci.quality << 9) | ((uint32_t)sn->ci.nnotes << 14);
    if (sn->ci.sounding && csig != cu_op.last_chord_sig) {
        cu_op.hit = 255;
        cu_op.seed = (uint8_t)(cu_op.seed + 37u);
    }
    cu_op.last_chord_sig = csig;
    if (sn->perform_on && sn->perf_step && sn->perf_pos != cu_op.last_perf_pos && sn->perf_pos >= 0)
        cu_op.hit = 190;
    cu_op.last_perf_pos = (int8_t)sn->perf_pos;

    /* Automatic Beat-Bounce synced to ChoralRoot Looper & Drum Machine! */
    {
        uint8_t bt = (uint8_t)(sn->lbeat & 15u);
        int run = (sn->lstate == CRL_PLAYING || sn->lcap == CRL_CAP_REC || sn->lcap == CRL_CAP_OD);
#if CR_DRUMS
        if (crl.drum_run) {
            run = 1;
            if (crd_now) bt = (uint8_t)((crd_now - 1u) >> 3);
        }
#endif
        if (run && bt != cu_op.last_beat && cu_op.hit < 150u)
            cu_op.hit = 150u;
        cu_op.last_beat = bt;
    }

    if (cu_op.hit) {
        uint32_t dec = dt / 2u;
        cu_op.hit = cu_op.hit > dec ? (uint8_t)(cu_op.hit - dec) : 0u;
    }
    if (cu_op.spark) {
        uint32_t dec = dt / 3u;
        cu_op.spark = cu_op.spark > dec ? (uint8_t)(cu_op.spark - dec) : 0u;
    }

    /* Phase speed reacts to BPM, Audio Energy, Tape-Brake, HALF, REV & OCT+! */
    if (cr_motion != CR_MOTION_OFF) {
        int32_t spd = (int32_t)((cs.bpm ? cs.bpm : 120u) * 3u + (uint32_t)cu_op.level * 2u + (uint32_t)cu_op.eff[OP_M_MORPH] * 2u);
        spd = (spd * (int32_t)tspd) >> 8;
        if (cu_op.p[OP_P_STUT] == 7u) spd >>= 1;        /* HALF: 0.5x reel speed */
        else if (cu_op.p[OP_P_STUT] == 8u) spd = -spd;  /* REV: backwards spinning tape reels! */
        else if (cu_op.p[OP_P_STUT] == 9u) spd <<= 1;   /* OCT+: 2x double-speed shimmer! */
        if (cr_motion == CR_MOTION_CALM) spd >>= 1;
        cu_op.phase = (uint16_t)(cu_op.phase + (int32_t)(spd * (int32_t)dt) / 16);
        cu_op.blink = (uint8_t)(cu_op.blink + (dt / 16u ? dt / 16u : 1u));
    }

    /* Animated Live ADSR Tracer Cursor (0=idle, 1..63 Atk, 64..127 Dec, 160 Sus, 192..255 Rel) */
    {
        uint8_t snd_now = (uint8_t)(sn->ci.sounding != 0);
        if (snd_now && !cu_op.env_was_snd) {
            cu_op.env_ph = 4u;
        } else if (snd_now) {
            if (cu_op.env_ph < 64u) {
                uint32_t sp = 24u - ((uint32_t)cu_op_env_get(0u) * 21u / 100u);
                uint32_t nx = (uint32_t)cu_op.env_ph + (sp * dt) / 16u;
                cu_op.env_ph = (uint8_t)(nx >= 64u ? 64u : nx);
            } else if (cu_op.env_ph < 128u) {
                uint32_t sp = 20u - ((uint32_t)cu_op_env_get(1u) * 18u / 100u);
                uint32_t nx = (uint32_t)cu_op.env_ph + (sp * dt) / 16u;
                cu_op.env_ph = (uint8_t)(nx >= 128u ? 160u : nx);
            } else if (cu_op.env_ph != 160u) {
                cu_op.env_ph = 160u;
            }
        } else if (cu_op.env_was_snd) {
            cu_op.env_ph = 192u;
        } else if (cu_op.env_ph >= 192u) {
            uint32_t sp = 22u - ((uint32_t)cu_op_env_get(3u) * 20u / 100u);
            uint32_t nx = (uint32_t)cu_op.env_ph + (sp * dt) / 16u;
            cu_op.env_ph = (uint8_t)(nx >= 255u ? 0u : nx);
        }
        cu_op.env_was_snd = snd_now;
    }
}

static void cu_op_pct_text(char *dst, uint32_t n, uint32_t v)
{
    cu_int(dst, (int32_t)v, 0, n);
    cu_cat(dst, "%", n);
}

static void cu_op_anim_pack(cr_screen_t *s, uint32_t now)
{
    cu_op_tick(now);
    cu_scope(s);
    s->wv[1] = (uint8_t)(cu_op.phase & 255u);
    s->wv[2] = (uint8_t)(cu_op.phase >> 8);
    s->wv[3] = cu_op.level;
    s->wv[4] = cu_op.hit;
    s->wv[11] = cu_op.blink;
}

static void cu_op_screen(cr_screen_t *s, uint32_t now)
{
    const cr_snap_t *sn = &cr_snap;
    const cr_chord_info_t *ci = &sn->ci;
    uint32_t k, tspd = 255u, pkl = 0, pkr = 0;
    cu_op_tick(now);
#if CR_OP_DSP
    tspd = op_dsp.tape_spd;
    pkl = op_dsp.peak_l;
    pkr = op_dsp.peak_r;
#endif

    s->kind = CR_K_PLAYGROUND;
    cu_name(&s->name, ci);
    cu_notes(s, ci);
    s->pos = (int8_t)(sn->perform_on && sn->perf_step && sn->perf_pos >= 0 && sn->perf_pos < (int)s->n_notes
                          ? sn->perf_pos
                          : -1);
    cu_scope(s);

    /* Crisp OP-1 Header: Active Engine + Toy on left, Preset Name on right */
    {
        const char *en = ENGINES[trk[CR_PART_CHORD].eng_req % NENGINES]->name;
        cu_cpy(s->title, en, sizeof s->title);
        cu_cpy(s->mid, en, sizeof s->mid);
        cu_cat(s->mid, " \267 ", sizeof s->mid);
        cu_cat(s->mid, OP_TOY_NAME[cu_op.toy % OP_TOY_N], sizeof s->mid);
        s->mid_col = OP_TOY_COL[cu_op.toy % OP_TOY_N];
    }
    cu_cpy(s->right, psnd[0].name, sizeof s->right);
    s->right_col = CR_COL_MID;
    if (!CR_RES2_GONE(OP_VIBES))
        cu_cpy(s->sub, OP_VIBES[cu_op.vibe % OP_NVIBES].name, sizeof s->sub);
    if (cs.prog_on) {
        char pnm[CRPG_NAME + 1];
        crp_name(cs.prog_sel, pnm);
        cu_cpy(s->label, pnm[0] ? pnm : "PROG", sizeof s->label);
    } else if (cs.key_on) {
        cu_cpy(s->label, CU_NOTE[cs.tonic % 12u], sizeof s->label);
        cu_cat(s->label, " ", sizeof s->label);
        cu_cat(s->label, cr_scale_name(cs.scale), sizeof s->label);
    } else {
        cu_cpy(s->label, "FREE KEY", sizeof s->label);
    }
    /* Pack live ChoralRoot Looper 4-Track Tape telemetry (0 extra struct bytes!) */
    s->lm_ed = sn->lstate;
    s->lm_bar = sn->lcap;
    s->lm_nlane = sn->lnlayers;
    s->lm_steps = (uint8_t)(sn->lring > 255u ? 255u : sn->lring);
    s->lm_bars = (uint8_t)(sn->lbar > 99u ? 99u : sn->lbar);
    s->lm_beats = (uint8_t)(sn->lbeat > 9u ? 9u : sn->lbeat);

    /* Pack visualizer, 5-World Mode, Tape-Head FX, LFO & Stereo VU telemetry (0 extra struct bytes!) */
    s->wv[0] = cu_op.toy;
    s->wv[1] = (uint8_t)(cu_op.phase & 255u);
    s->wv[2] = (uint8_t)(cu_op.phase >> 8);
    s->wv[3] = cu_op.level;
    s->wv[4] = cu_op.hit;
    s->wv[5] = (uint8_t)((uint32_t)cu_op.eff[OP_M_TONE] * 255u / 100u);
    s->wv[6] = (uint8_t)((uint32_t)cu_op.eff[OP_M_MORPH] * 255u / 100u);
    s->wv[7] = (uint8_t)((uint32_t)cu_op.eff[OP_M_DIRT] * 255u / 100u);
    s->wv[8] = (uint8_t)((uint32_t)cu_op.eff[OP_M_SPACE] * 255u / 100u);
    s->wv[9] = cu_op.spark;
    s->wv[10] = cu_op.focus;
    s->wv[11] = cu_op.blink;
    s->wv[12] = (uint8_t)((ci->sounding ? 1u : 0u) | (cu_op.undo_ok ? 0x10u : 0u) | (cu.clock ? 0x20u : 0u) |
                          ((cs.sticky || sn->latching) ? 0x40u : 0u) | (sn->perform_on ? 0x80u : 0u));
    s->wv[13] = (uint8_t)(cu_op.lfo[OP_L_RATE] ? (uint8_t)(cu_op.lfo_cur + 128) : 0u);
    s->wv[14] = cu_op.seed;
    s->wv[15] = cu_op.kmode;
    s->wv[16] = (uint8_t)tspd;
    s->wv[17] = cu_op.p[OP_P_STUT];
    s->wv[18] = (uint8_t)((uint32_t)cu_op.p[OP_P_CRUSH] * 255u / 100u);
    s->wv[19] = (uint8_t)((uint32_t)cu_op.p[OP_P_FREEZE] * 255u / 100u);
    s->rt_order[0] = (uint8_t)pkl;
    s->rt_order[1] = (uint8_t)pkr;
    s->rt_order[2] = cu_op.scene;
    s->rt_order[3] = cu_op.morph_rem;
    if (cu_op.kmode == OP_KMODE_ENV) {
        s->rt_from[0] = cu_op.env_shape;
        s->rt_from[1] = cu_op_glide_get();
        s->rt_from[2] = cu_op.env_ph;
        s->rt_from[3] = cu_op.focus;
    } else {
        s->rt_from[0] = cu_op.lfo[OP_L_SHAPE];
        s->rt_from[1] = cu_op.lfo[OP_L_DEPTH];
        s->rt_from[2] = cu_op.lfo[OP_L_DEST];
        s->rt_from[3] = cu_op.vibe;
    }
    s->lm_pos = cu_op.lfo_ph;

    /* Bottom 4 color-coded OP-1 knob cells */
    s->n_rows = 1;
    if (cu_op.kmode == OP_KMODE_SCULPT) {
        static const uint8_t GLYPHS[4] = {CR_G_KNOB, CR_G_MORPH, CR_G_CLIP, CR_G_ROOM};
        for (k = 0; k < 4u; k++) {
            cr_cell_t *c = &s->cell[0][k];
            c->flags = CR_CF_ON | CR_CF_PCT;
            c->glyph = GLYPHS[k];
            c->pct = s->wv[5u + k];
            cu_cpy(c->label, OP_MAC_NAME[k], sizeof c->label);
            cu_op_pct_text(c->value, sizeof c->value, cu_op.eff[k]);
        }
        cu_hot_row(s, CU_HOT_OP1);
    } else if (cu_op.kmode == OP_KMODE_ENV) {
        static const uint8_t EGLYPHS[4] = {CR_G_ARROW, CR_G_BAR, CR_G_BAR, CR_G_TAIL};
        for (k = 0; k < 4u; k++) {
            cr_cell_t *c = &s->cell[0][k];
            uint32_t ev = cu_op_env_get(k);
            c->flags = CR_CF_ON | CR_CF_PCT;
            c->glyph = EGLYPHS[k];
            c->pct = (uint8_t)(ev * 255u / 100u);
            cu_cpy(c->label, OP_ENV_NAME[k], sizeof c->label);
            cu_op_pct_text(c->value, sizeof c->value, ev);
        }
        cu_hot_row(s, CU_HOT_OP1);
    } else if (cu_op.kmode == OP_KMODE_PUNCH) {
        static const uint8_t PGLYPHS[4] = {CR_G_STEPS, CR_G_TAIL, CR_G_NOISE, CR_G_MOON};
        for (k = 0; k < 4u; k++) {
            cr_cell_t *c = &s->cell[0][k];
            c->flags = CR_CF_ON | CR_CF_PCT;
            c->glyph = PGLYPHS[k];
            cu_cpy(c->label, OP_PUNCH_NAME[k], sizeof c->label);
            if (k == OP_P_STUT) {
                c->pct = (uint8_t)((uint32_t)cu_op.p[0] * 23u);
                cu_cpy(c->value, OP_STUT_TXT[cu_op.p[0] >= OP_ST_N ? OP_ST_N - 1u : cu_op.p[0]], sizeof c->value);
            } else if (k == OP_P_BRAKE) {
                c->pct = (uint8_t)((uint32_t)cu_op.p[1] * 255u / 100u);
                if (cu_op.p[1] >= 95u) cu_cpy(c->value, "STOP", sizeof c->value);
                else if (!cu_op.p[1]) cu_cpy(c->value, "run", sizeof c->value);
                else cu_op_pct_text(c->value, sizeof c->value, cu_op.p[1]);
            } else if (k == OP_P_FREEZE) {
                c->pct = s->wv[19];
                if (cu_op.p[3] >= 75u) cu_cpy(c->value, "INF", sizeof c->value);
                else if (!cu_op.p[3]) cu_cpy(c->value, "off", sizeof c->value);
                else cu_op_pct_text(c->value, sizeof c->value, cu_op.p[3]);
            } else {
                c->pct = s->wv[18];
                cu_op_pct_text(c->value, sizeof c->value, cu_op.p[2]);
            }
        }
        cu_hot_row(s, CU_HOT_OP1);
    } else if (cu_op.kmode == OP_KMODE_MOTION) {
        static const uint8_t LGLYPHS[4] = {CR_G_SYNC, CR_G_LFO, CR_G_WAVE, CR_G_ARROW};
        for (k = 0; k < 4u; k++) {
            cr_cell_t *c = &s->cell[0][k];
            c->flags = CR_CF_ON | CR_CF_PCT;
            c->glyph = LGLYPHS[k];
            cu_cpy(c->label, OP_LFO_NAME[k], sizeof c->label);
            if (k == OP_L_RATE) {
                c->pct = (uint8_t)((uint32_t)cu_op.lfo[0] * 31u);
                cu_cpy(c->value, OP_LRATE_TXT[cu_op.lfo[0] > 8u ? 8u : cu_op.lfo[0]], sizeof c->value);
            } else if (k == OP_L_DEPTH) {
                c->pct = (uint8_t)((uint32_t)cu_op.lfo[1] * 255u / 100u);
                c->pct2 = c->pct;
                cu_op_pct_text(c->value, sizeof c->value, cu_op.lfo[1]);
            } else if (k == OP_L_SHAPE) {
                c->pct = (uint8_t)((uint32_t)cu_op.lfo[2] * 63u);
                cu_cpy(c->value, OP_LSHAPE_TXT[cu_op.lfo[2] > 4u ? 4u : cu_op.lfo[2]], sizeof c->value);
            } else {
                c->pct = (uint8_t)((uint32_t)cu_op.lfo[3] * 51u);
                cu_cpy(c->value, OP_LDEST_TXT[cu_op.lfo[3] > 5u ? 5u : cu_op.lfo[3]], sizeof c->value);
            }
        }
        cu_hot_row(s, CU_HOT_OP1);
    } else if (cu_op.kmode == OP_KMODE_LAB) {
        static const uint8_t BGLYPHS[4] = {CR_G_DOTS, CR_G_MORPH, CR_G_MOON, CR_G_ARROW};
        char sb[4] = {'A', 0, 0, 0};
        sb[0] = (char)('A' + (cu_op.scene & 3u));
        for (k = 0; k < 4u; k++) {
            cr_cell_t *c = &s->cell[0][k];
            c->flags = CR_CF_ON | CR_CF_PCT;
            c->glyph = BGLYPHS[k];
            cu_cpy(c->label, OP_LAB_NAME[k], sizeof c->label);
            if (k == 0u) {
                c->pct = (uint8_t)((cu_op.scene & 3u) * 85u);
                cu_cpy(c->value, sb, sizeof c->value);
            } else if (k == 1u) {
                c->pct = (uint8_t)((cu_op.toy % OP_TOY_N) * 36u);
                cu_cpy(c->value, OP_TOY_NAME[cu_op.toy % OP_TOY_N], sizeof c->value);
            } else if (k == 2u) {
                c->pct = (uint8_t)((cu_op.vibe % OP_NVIBES) * 23u);
                cu_int(c->value, (int32_t)(cu_op.vibe % OP_NVIBES) + 1, 0, sizeof c->value);
                cu_cat(c->value, "/12", sizeof c->value);
            } else {
                c->pct = cu_op.spark ? 255u : 128u;
                cu_cpy(c->value, cu_op.undo_ok ? "UNDO" : "ROLL", sizeof c->value);
            }
        }
        cu_hot_row(s, CU_HOT_OP1);
    } else {
        char b[12], pv[8], psub[12];
        uint32_t pm = cu_perf_mode(0);
        int32_t pp = CU_PERF_MAIN[pm];
        cr_cell_t *c0 = &s->cell[0][0], *c1 = &s->cell[0][1], *c2 = &s->cell[0][2], *c3 = &s->cell[0][3];
        c0->flags = c1->flags = c2->flags = c3->flags = CR_CF_ON | CR_CF_PCT;
        c0->glyph = CR_G_SHIFT;
        cu_cpy(c0->label, "VOIC", sizeof c0->label);
        cu_int(b, sn->voicing, 1, sizeof b);
        cu_cpy(c0->value, sn->voicing ? b : "0", sizeof c0->value);
        c0->pct = (uint8_t)((uint32_t)(sn->voicing + 12) * 255u / 24u);

        c1->glyph = CR_G_ARROW;
        cu_cpy(c1->label, "MODE", sizeof c1->label);
        cu_cpy(c1->value, cs.perform_on ? CU_PERF[cs.perf_sel % 7u].short_name : "off", sizeof c1->value);
        c1->pct = (uint8_t)(cs.perform_on ? ((cs.perf_sel % 7u) + 1u) * 36u : 0u);

        c2->glyph = CR_G_ECHOES;
        cu_cpy(c2->label, "RATE", sizeof c2->label);
        if (pp >= 0) {
            int32_t v = cu_pf_par(0)[pm][pp];
            int32_t span = CU_PAR[pp].max - CU_PAR[pp].min;
            cu_param_text((uint32_t)pp, v, pv, psub);
            cu_cpy(c2->value, (pp == CR_P_DIV || pp == CR_P_DIR) ? psub : pv, sizeof c2->value);
            c2->pct = span > 0 ? (uint8_t)((uint32_t)(v - CU_PAR[pp].min) * 255u / (uint32_t)span) : 128u;
        } else {
            cu_cpy(c2->value, "-", sizeof c2->value);
        }
        c2->pct2 = 200u;

        c3->glyph = CR_G_BAR;
        cu_cpy(c3->label, "BASS", sizeof c3->label);
        if (!cs.bass_on) {
            cu_cpy(c3->value, "off", sizeof c3->value);
            c3->pct = 0;
        } else {
            cu_int(b, sn->bass_voicing, 1, sizeof b);
            cu_cpy(c3->value, sn->bass_voicing ? b : "0", sizeof c3->value);
            c3->pct = (uint8_t)((uint32_t)(sn->bass_voicing + 2) * 255u / 6u);
        }
        cu_hot_row(s, CU_HOT_OP1);
    }
}
