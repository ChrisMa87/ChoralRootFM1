/* SPDX-License-Identifier: GPL-3.0-only
 * Copyright (C) 2026 ChoralRoot FM-1 contributors (OP-1 Playground Ultimate Studio) */
/* ChoralRoot FM-1 OP-1 Playground Ultimate Studio:
 *   - 8 Animated OP-1 Vector Toys (TAPE, ORBIT, WAVE, COW, PRISM, SKIER, DNA, NITRO)
 *   - 3 Instant Playground Knob Banks (OPT + PLAY):
 *       SCULPT : TONE / MORPH / DIRT / SPACE (engine-aware across all 7 synths + real Tape Flutter/Sat/Stereo!)
 *       PUNCH  : STUT (1/8..1/64, PUMP, CHOP) / BRAKE (Tape Stop) / CRUSH (SP-1200+Vinyl) / FREEZ (Inf Cloud)
 *       MOTION : Living OP-1 Element LFO (RATE / DEPTH / SHAPE / DEST) that evolves held chords automatically!
 *   - 10 Curated OP-1 x MPC SPARK Vibes (OPT + ARP) & Engine+Preset+Vibe DICE Roulette (OPT + KEY)
 *   - Bidirectional MPC Q-Link MIDI CC Bridge (CC 12..15 Sculpt, CC 114..117 Punch-In, CC 118 Spark, CC 119 Dice)
 *   - 4 Bonus MPC Sample-Fodder Factory Chord Progressions in cr_prog.c (Lo-Fi Tape, Dilla Soul, Deep House, Ambient Cin)
 *
 * Included by cr_ui.c right before cu_view_screen(). */

#define CU_HOT_OP1 0xFEu

enum { OP_TOY_TAPE, OP_TOY_ORBIT, OP_TOY_WAVE, OP_TOY_COW, OP_TOY_PRISM, OP_TOY_SKIER, OP_TOY_DNA, OP_TOY_NITRO, OP_TOY_N };
enum { OP_M_TONE, OP_M_MORPH, OP_M_DIRT, OP_M_SPACE, OP_M_N };
enum { OP_P_STUT, OP_P_BRAKE, OP_P_CRUSH, OP_P_FREEZE, OP_P_N };
enum { OP_L_RATE, OP_L_DEPTH, OP_L_SHAPE, OP_L_DEST, OP_L_N };
enum { OP_KMODE_SCULPT, OP_KMODE_PUNCH, OP_KMODE_MOTION, OP_KMODE_PLAY };

static const char *const OP_TOY_NAME[OP_TOY_N] = {"TAPE", "ORBIT", "WAVE", "COW", "PRISM", "SKIER", "DNA", "NITRO"};
static const uint8_t OP_TOY_COL[OP_TOY_N] = {CR_COL_ORANGE, CR_COL_BLUE, CR_COL_GREEN, CR_COL_YELLOW,
                                             CR_COL_MAGENTA, CR_COL_WHITE, CR_COL_PURPLE, CR_COL_RED};
static const char *const OP_MAC_NAME[OP_M_N] = {"TONE", "MORPH", "DIRT", "SPACE"};
static const char *const OP_PUNCH_NAME[OP_P_N] = {"STUT", "BRAKE", "CRUSH", "FREEZ"};
static const char *const OP_LFO_NAME[OP_L_N] = {"RATE", "DEPTH", "SHAPE", "DEST"};
static const uint8_t OP_MAC_COL[OP_M_N] = {CR_COL_BLUE, CR_COL_ORANGE, CR_COL_WHITE, CR_COL_GREEN};
static const char *const OP_STUT_TXT[7] = {"off", "1/8", "1/16", "1/32", "1/64", "PUMP", "CHOP"};
static const char *const OP_LRATE_TXT[9] = {"off", "8bar", "4bar", "2bar", "1bar", "1/2", "1/4", "1/8", "1/16"};
static const char *const OP_LSHAPE_TXT[5] = {"SINE", "DRIFT", "STEP", "BRTH", "PULS"};
static const char *const OP_LDEST_TXT[6] = {"TONE", "MORPH", "DIRT", "SPACE", "T+M", "ALL"};

typedef struct {
    const char *name;
    uint8_t tone, morph, dirt, space;
    int8_t atk, rel;
    uint8_t ddiv;
} op_vibe_t;

static const op_vibe_t OP_VIBES[10] RES2_PRESET = {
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
};

typedef struct {
    uint8_t m[OP_M_N];
    uint8_t p[OP_P_N];
    uint8_t lfo[OP_L_N];
    uint8_t toy;
} op_scene_t;

static struct {
    uint8_t sculpt_on;       /* 1: KNOB 1..4 are OP-1 Sculpt macros on non-Playground home views */
    uint8_t kmode;           /* OP_KMODE_SCULPT / PUNCH / MOTION / PLAY */
    uint8_t toy;             /* OP_TOY_* (0..7) */
    uint8_t prev_view;       /* view to return to on OPT + EDIT toggle */
    uint8_t scene;           /* active OP-1 Scene slot 0..3 (A..D) */
    op_scene_t sc[4];        /* 4 instant Scene Snapshots (A/B/C/D) */
    uint8_t m[OP_M_N];       /* base Sculpt macros 0..100 */
    uint8_t eff[OP_M_N];     /* live modulated Sculpt macros 0..100 (base + MOTION LFO) */
    uint8_t p[OP_P_N];       /* Punch-In FX: stut 0..6, brake 0..100, crush 0..100, freeze 0..100 */
    uint8_t lfo[OP_L_N];     /* MOTION LFO: rate 0..8, depth 0..100, shape 0..4, dest 0..5 */
    uint16_t lfo_ph;         /* MOTION LFO phase 0..65535 */
    int16_t lfo_drift;       /* smooth random walk target (-127..+127) */
    int16_t lfo_step_v;      /* held sample-and-hold value (-127..+127) */
    int8_t lfo_cur;          /* current bipolar LFO output (-127..+127) */
    uint8_t focus;           /* last turned knob 0..3, 4 = center/none */
    uint8_t vibe;            /* last SPARK vibe index */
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

static void cu_op_trk_set(uint32_t id, int32_t v)
{
    track_t *t = &trk[CR_PART_CHORD];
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
    cu_op.lfo[OP_L_SHAPE] = 1; /* DRIFT default (Boards of Canada vibe!) */
    cu_op.lfo[OP_L_DEST] = 4;  /* T+M default */
    cu_op.focus = 4;
    cu_op.last_perf_pos = -1;
    cu_op.rng = 0x51A7F00Du;
    /* Pre-seed 4 MPC-ready studio scenes (A Warm Verse, B Wide Chorus, C Glitch Chop, D Frozen Cloud) */
    {
        static const op_scene_t DEF_SC[4] = {
            {{58, 42, 44, 42}, {0, 0, 0, 0},  {0, 40, 1, 4}, OP_TOY_TAPE},
            {{84, 72, 22, 76}, {0, 0, 0, 0},  {3, 48, 0, 4}, OP_TOY_ORBIT},
            {{78, 66, 56, 30}, {2, 0, 44, 0}, {0, 40, 2, 0}, OP_TOY_NITRO},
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
        return cu_op.kmode != OP_KMODE_PLAY;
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
            int32_t cut = 18 + (v * 109) / 100;
            int32_t res = v < 50 ? (50 - v) * 2 / 3 : (v - 50) / 2;
            cu_op_trk_set(P_E0, cu_op_clamp(cut, 0, 127));
            cu_op_trk_set(P_E1, cu_op_clamp(res, 0, 96));
        } else
#endif
#if FELUCCA_PROPHET
        if (e == ENGI_PROPHET) {
            cu_op_trk_set(P_E0, cu_op_clamp(-56 + (v * 119) / 100, -63, 63));
        } else
#endif
#if FELUCCA_QUAD
        if (e == ENGI_QUAD) {
            cu_op_trk_set(P_E4, cu_op_clamp(-24 + (v * 48) / 100, -26, 26));
        } else
#endif
#if FELUCCA_GRAIN
        if (e == ENGI_GRAIN) {
            cu_op_trk_set(P_E1, cu_op_clamp(v127, 0, 127));
        } else
#endif
        if (e == ENGI_FM6) {
            cu_op_trk_set(P_E2, cu_op_clamp(-48 + (v * 96) / 100, -64, 63));
        } else if (e == 7u) {
            cu_op_trk_set(P_E3, cu_op_clamp(-8 + (v * 16) / 100, -8, 8));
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
            cu_op_trk_set(P_E5, cu_op_clamp((v * 96) / 100, 0, 127));
            cu_op_trk_set(P_E2, cu_op_clamp(-16 + (v * 64) / 100, -64, 63));
            cu_op_trk_set(P_E4, cu_op_clamp(v127, 0, 127));
        } else
#endif
#if FELUCCA_GRAIN
        if (e == ENGI_GRAIN) {
            cu_op_trk_set(P_E4, cu_op_clamp(v127, 0, 127));
            cu_op_trk_set(P_E2, cu_op_clamp(24 + (v * 96) / 100, 0, 127));
        } else
#endif
#if FELUCCA_QUAD
        if (e == ENGI_QUAD) {
            cu_op_trk_set(P_E6, cu_op_clamp((v * 108) / 100, 0, 127));
            cu_op_trk_set(P_E5, cu_op_clamp((v * 72) / 100, 0, 127));
            cu_op_trk_set(P_E7, cu_op_clamp(-64 + (v * 127) / 100, -64, 63));
        } else
#endif
#if FELUCCA_PROPHET
        if (e == ENGI_PROPHET) {
            int32_t pw = -48 + (v * 96) / 100;
            cu_op_trk_set(P_E4, cu_op_clamp(pw, -63, 63));
            cu_op_trk_set(P_E5, cu_op_clamp(-pw / 2, -63, 63));
            cu_op_trk_set(P_E1, cu_op_clamp(-24 + (v * 68) / 100, -63, 63));
        } else
#endif
        if (e == ENGI_FM6) {
            cu_op_trk_set(P_E1, cu_op_clamp(-4 + (v * 11) / 100, -7, 7));
            cu_op_trk_set(P_E6, cu_op_clamp((v * 88) / 100, 0, 127));
        } else if (e == 7u) {
            cu_op_trk_set(P_E4, cu_op_clamp((v * 6) / 100, 0, 6));
            cu_op_trk_set(P_E7, v < 30 ? 0 : v < 72 ? 1 : 2);
        } else {
            song.g[G_CDEPTH] = (int16_t)cu_op_clamp(16 + (v * 100) / 100, 0, 127);
            cu_op_trk_set(P_REL, cu_op_clamp(24 + (v * 76) / 100, 0, 127));
        }
        break;
    }

    case OP_M_DIRT: {
        int32_t drv = (v * 114) / 100;
        int32_t wow = 8 + (v * 116) / 100;
        int32_t dtone = 96 - (v * 72) / 100;
        int32_t lo = v > 45 ? ((v - 45) * 46) / 55 : 0;
        cu_send_set(0, P_DIST, drv);
        xfp[XP_DWOW] = (int16_t)cu_op_clamp(wow, 0, 127);
        xfp[XP_DTONE] = (int16_t)cu_op_clamp(dtone, 0, 127);
        xfp[XP_FLOW] = (int16_t)cu_op_clamp(lo, 0, 127);
        if (lo > 0 && !xfp[XP_FON])
            xfp[XP_FON] = 2;
#if FELUCCA_VA
        if (e == ENGI_VA)
            cu_op_trk_set(P_E3, cu_op_clamp((v * 92) / 100, 0, 127));
#endif
        if (e == 7u)
            cu_op_trk_set(P_E6, cu_op_clamp((v * 110) / 100, 0, 127));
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

/* Transmit OP-1 CC to MPC when Options > MIDI CC Out is enabled (cu_cc_send handles echo-guard & channel) */
static void cu_op_cc_out(uint32_t cc, uint32_t v127)
{
    cu_cc_send(0, cc, v127);
}

static void cu_op_knob(uint32_t knob, int32_t s)
{
    int32_t step, nv;
    cu_op_init();
    knob &= 3u;
    cu_op.focus = (uint8_t)knob;

    if (cs.view == V_PLAY && cu_op.kmode == OP_KMODE_PUNCH) {
        if (knob == OP_P_STUT) {
            nv = cu_op_clamp((int32_t)cu_op.p[OP_P_STUT] + (s > 0 ? 1 : -1), 0, 6);
            cu_op.p[OP_P_STUT] = (uint8_t)nv;
            cu_op_cc_out(114u, (uint32_t)(nv * 21));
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
        cu_trace("op1: punch %s %d\n", OP_PUNCH_NAME[knob], (int)nv);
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
                cu_op_apply(k); /* cleanly restore base sound when LFO turned off */
        }
        cu_hot_set(CU_HOT_OP1, knob);
        cu_trace("op1: motion %s %d\n", OP_LFO_NAME[knob], (int)nv);
        return;
    }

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
    cu_trace("op1: %s %u%%\n", OP_MAC_NAME[knob], (unsigned)nv);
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
    cu_trace("op1: sculpt %s\n", cu_op_active() ? "on" : "play");
}

/* OPT + PLAY: cycle SCULPT -> PUNCH-IN FX -> LIVING MOTION LFO -> SCULPT */
static void cu_op_toggle_punch(void)
{
    cu_op_init();
    if (cs.view != V_PLAY) {
        cu_op.prev_view = cs.view;
        cs.view = V_PLAY;
        cu_op.kmode = OP_KMODE_PUNCH;
    } else {
        cu_op.kmode = cu_op.kmode == OP_KMODE_SCULPT ? OP_KMODE_PUNCH
                    : cu_op.kmode == OP_KMODE_PUNCH ? OP_KMODE_MOTION : OP_KMODE_SCULPT;
    }
    cu_op.hit = 180;
    cu_message(cu_op.kmode == OP_KMODE_PUNCH ? "PUNCH-IN FX!"
             : cu_op.kmode == OP_KMODE_MOTION ? "MOTION LFO!" : "Knobs: Sculpt",
               cu_op.kmode == OP_KMODE_PUNCH ? CR_COL_RED
             : cu_op.kmode == OP_KMODE_MOTION ? CR_COL_PURPLE : CR_COL_GREEN);
    cu_trace("op1: kmode %u\n", (unsigned)cu_op.kmode);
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
        cu_message("OP-1 Playground", CR_COL_ORANGE);
    }
    cu_trace("op1: view -> %s\n", CU_VIEW[cs.view % V_N]);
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
    cu_trace("op1: toy %s\n", OP_TOY_NAME[cu_op.toy]);
}

static void cu_op_spark(void)
{
    uint32_t r = cu_op_rand(), idx, k;
    const op_vibe_t *vb;
    cu_op_init();
    idx = (cu_op.vibe + 1u + (r % 9u)) % 10u;
    cu_op.vibe = (uint8_t)idx;
    if (CR_RES2_GONE(OP_VIBES))
        return;
    vb = &OP_VIBES[idx];
    {
        int32_t base[4] = {vb->tone, vb->morph, vb->dirt, vb->space};
        for (k = 0; k < OP_M_N; k++) {
            int32_t jit = (int32_t)((cu_op_rand() % 19u)) - 9;
            cu_op.m[k] = (uint8_t)cu_op_clamp(base[k] + jit, 4, 98);
            cu_op_apply(k);
        }
    }
    xfp[XP_DSYNC] = 1;
    xfp[XP_DDIV] = (int16_t)vb->ddiv;
    cu_op_trk_set(P_ATK, cu_op_clamp(vb->atk + (int32_t)(cu_op_rand() % 7u) - 3, 0, 96));
    cu_op_trk_set(P_REL, cu_op_clamp(vb->rel + (int32_t)(cu_op_rand() % 13u) - 6, 12, 114));
    cu_op.spark = 255;
    cu_op.hit = 255;
    cu_op.seed = (uint8_t)(cu_op_rand() & 255u);
    cu_message(vb->name, CR_COL_YELLOW);
    cu_trace("op1: spark %s (%u %u %u %u)\n", vb->name,
             (unsigned)cu_op.m[0], (unsigned)cu_op.m[1], (unsigned)cu_op.m[2], (unsigned)cu_op.m[3]);
}

static void cu_op_dice(void)
{
    uint32_t neng = 0, cur, r, e, np, pos;
    char msg[24];
    cu_op_init();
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
    cu_op_spark();
    cu_cpy(msg, "DICE \267 ", sizeof msg);
    cu_cat(msg, ENGINES[e % NENGINES]->name, sizeof msg);
    cu_message(msg, CR_COL_MAGENTA);
    cu_trace("op1: dice -> %s pos %u (%s)\n", ENGINES[e % NENGINES]->name, (unsigned)pos, psnd[0].name);
}

static void cu_op_reset(void)
{
    uint32_t k;
    cu_op_init();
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
    cu_trace("op1: reset\n");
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
        cu_op.m[k] = sc->m[k];
        cu_op.p[k] = sc->p[k];
        cu_op.lfo[k] = sc->lfo[k];
    }
    cu_op.lfo_cur = 0;
    for (k = 0; k < OP_M_N; k++)
        cu_op_apply(k);
    cu_op_sync_dsp();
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
            cu_op.m[k] = (uint8_t)((v * 100u + 63u) / 127u);
            cu_op.focus = (uint8_t)k;
            cu_op_apply(k);
            if (cs.view == V_PLAY) cu_hot_set(CU_HOT_OP1, k);
        } else if (cc == 114u) {
            cu_op.p[OP_P_STUT] = (uint8_t)((v * 7u) / 128u);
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

    /* On cycle wrap, update random targets for DRIFT / STEP */
    if (next < prev) {
        cu_op.lfo_step_v = (int16_t)((int32_t)(cu_op_rand() & 255u) - 128);
        cu_op.lfo_drift = (int16_t)((int32_t)(cu_op_rand() & 255u) - 128);
    }

    switch (shp) {
    case 0u: /* SINE */
        w = cr_sin(next) >> 7;
        break;
    case 1u: /* DRIFT (smooth organic random walk) */
        cu_op.lfo_step_v = (int16_t)(cu_op.lfo_step_v + ((cu_op.lfo_drift - cu_op.lfo_step_v) >> 4));
        w = cu_op.lfo_step_v;
        break;
    case 2u: /* STEP (sample & hold) */
        w = cu_op.lfo_step_v;
        break;
    case 3u: /* BREATHE (slow swelling curve) */
        w = (cr_sin(next) >> 7);
        w = (w * w * (w < 0 ? -1 : 1)) >> 7;
        break;
    default: /* PULSE (rhythmic gate burst) */
        w = next < 16384u ? 120 : -80;
        break;
    }
    cu_op.lfo_cur = (int8_t)cu_op_clamp(w, -127, 127);

    /* Apply modulated macro offsets smoothly around base cu_op.m[] */
    {
        int32_t ofs = (w * (int32_t)dep * 44) >> 14; /* up to +-44% swing */
        if (dst < 4u) {
            cu_op_apply_val(dst, (int32_t)cu_op.m[dst] + ofs);
        } else if (dst == 4u) { /* T+M */
            cu_op_apply_val(OP_M_TONE, (int32_t)cu_op.m[OP_M_TONE] + ofs);
            cu_op_apply_val(OP_M_MORPH, (int32_t)cu_op.m[OP_M_MORPH] - (ofs >> 1));
        } else { /* ALL */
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

    cu_op_lfo_tick(dt);

    /* Expressive Poly-Aftertouch bloom in Playground: leaning into keys gently opens TONE + MORPH! */
    if (cs.touch && cs.view == V_PLAY) {
        uint32_t target_at = sn->ci.sounding ? cu.last_at : 0u;
        uint32_t prev_at = cu_op.at_smooth;
        cu_op.at_smooth = (uint8_t)((prev_at * 3u + target_at) >> 2);
        if (cu_op.at_smooth != prev_at && !cu_op.lfo[OP_L_RATE]) {
            int32_t bt = (int32_t)(cu_op.at_smooth * 24u / 127u);
            int32_t bm = (int32_t)(cu_op.at_smooth * 18u / 127u);
            cu_op_apply_val(OP_M_TONE, (int32_t)cu_op.m[OP_M_TONE] + bt);
            cu_op_apply_val(OP_M_MORPH, (int32_t)cu_op.m[OP_M_MORPH] + bm);
        }
    } else if (cu_op.at_smooth) {
        cu_op.at_smooth = 0;
    }

    for (i = 0; i < SCOPE_N; i += 4u) {
        int32_t v = scope_buf[(w + i) & (SCOPE_N - 1u)];
        if (v < 0)
            v = -v;
        if (v > peak)
            peak = v;
    }
    {
        uint32_t target = (uint32_t)cu_op_clamp((peak * 255) / 14000 + (int32_t)cu_op.at_smooth, 0, 255);
        if (target > cu_op.level)
            cu_op.level = (uint8_t)((cu_op.level + target * 3u) >> 2);
        else
            cu_op.level = (uint8_t)((cu_op.level * 7u + target) >> 3);
    }

    csig = (uint32_t)sn->ci.sounding | ((uint32_t)sn->ci.root_pc << 4) |
           ((uint32_t)sn->ci.quality << 9) | ((uint32_t)sn->ci.nnotes << 14);
    if (sn->ci.sounding && csig != cu_op.last_chord_sig) {
        cu_op.hit = 255;
        cu_op.seed = (uint8_t)(cu_op.seed + 37u);
    }
    cu_op.last_chord_sig = csig;
    if (sn->perform_on && sn->perf_step && sn->perf_pos != cu_op.last_perf_pos && sn->perf_pos >= 0)
        cu_op.hit = 220;
    cu_op.last_perf_pos = (int8_t)sn->perf_pos;

    if (cu_op.hit > 0) {
        uint32_t dec = dt * 2u;
        cu_op.hit = cu_op.hit > dec ? (uint8_t)(cu_op.hit - dec) : 0u;
    }
    if (cu_op.spark > 0) {
        uint32_t dec = dt;
        cu_op.spark = cu_op.spark > dec ? (uint8_t)(cu_op.spark - dec) : 0u;
    }

    if (cr_motion != CR_MOTION_OFF) {
        uint32_t spd = (uint32_t)(cs.bpm ? cs.bpm : 120u) * 3u + (uint32_t)cu_op.level * 2u +
                       (uint32_t)cu_op.eff[OP_M_MORPH] * 2u;
        spd = (spd * tspd) >> 8;
        if (cr_motion == CR_MOTION_CALM)
            spd >>= 1;
        cu_op.phase = (uint16_t)(cu_op.phase + (spd * dt) / 16u);
        cu_op.blink = (uint8_t)(cu_op.blink + (dt / 16u ? dt / 16u : 1u));
    }
}

static void cu_op_pct_text(char *dst, uint32_t n, uint32_t v)
{
    cu_int(dst, (int32_t)v, 0, n);
    cu_cat(dst, "%", n);
}

static void cu_op_screen(cr_screen_t *s, uint32_t now)
{
    const cr_snap_t *sn = &cr_snap;
    const cr_chord_info_t *ci = &sn->ci;
    uint32_t k, tspd = 255u;
    cu_op_tick(now);
#if CR_OP_DSP
    tspd = op_dsp.tape_spd;
#endif

    s->kind = CR_K_PLAYGROUND;
    cu_name(&s->name, ci);
    cu_notes(s, ci);
    s->pos = (int8_t)(sn->perform_on && sn->perf_step && sn->perf_pos >= 0 && sn->perf_pos < (int)s->n_notes
                          ? sn->perf_pos
                          : -1);
    cu_scope(s);

    /* Header: Scene [A..D] + Toy badge + mode tag + current preset on right */
    {
        char scb[4] = {(char)('A' + (cu_op.scene & 3u)), '\267', 0, 0};
        cu_cpy(s->mid, scb, sizeof s->mid);
    }
    cu_cat(s->mid, OP_TOY_NAME[cu_op.toy % OP_TOY_N], sizeof s->mid);
    cu_cat(s->mid, cu_op.kmode == OP_KMODE_PUNCH ? " \267 PUNCH"
                 : cu_op.kmode == OP_KMODE_MOTION ? " \267 LFO"
                 : cu_op.kmode == OP_KMODE_PLAY ? " \267 PLAY" : " \267 OP1", sizeof s->mid);
    s->mid_col = cu_op.kmode == OP_KMODE_PUNCH ? CR_COL_RED
               : cu_op.kmode == OP_KMODE_MOTION ? CR_COL_PURPLE : OP_TOY_COL[cu_op.toy % OP_TOY_N];
    cu_cpy(s->right, psnd[0].name, sizeof s->right);
    s->right_col = CR_COL_MID;

    /* Pack visualizer, Motion LFO & Punch-In FX telemetry into wv[0..19] */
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
    s->wv[12] = (uint8_t)(ci->sounding != 0);
    s->wv[13] = (uint8_t)(cu_op.lfo[OP_L_RATE] ? (uint8_t)(cu_op.lfo_cur + 128) : 0u);
    s->wv[14] = cu_op.seed;
    s->wv[15] = (uint8_t)(sn->perform_on != 0);
    s->wv[16] = (uint8_t)tspd;
    s->wv[17] = cu_op.p[OP_P_STUT];
    s->wv[18] = (uint8_t)((uint32_t)cu_op.p[OP_P_CRUSH] * 255u / 100u);
    s->wv[19] = (uint8_t)((uint32_t)cu_op.p[OP_P_FREEZE] * 255u / 100u);

    /* Bottom 4 color-coded knob cells */
    s->n_rows = 1;
    if (cu_op.kmode == OP_KMODE_SCULPT) {
        static const uint8_t GLYPHS[4] = {CR_G_KNOB, CR_G_MORPH, CR_G_CLIP, CR_G_ROOM};
        for (k = 0; k < 4u; k++) {
            cr_cell_t *c = &s->cell[0][k];
            c->flags = CR_CF_ON | CR_CF_PCT;
            c->glyph = GLYPHS[k];
            c->pct = s->wv[5u + k]; /* live animated dial follows MOTION LFO! */
            cu_cpy(c->label, OP_MAC_NAME[k], sizeof c->label);
            cu_op_pct_text(c->value, sizeof c->value, cu_op.eff[k]);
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
                c->pct = (uint8_t)((uint32_t)cu_op.p[0] * 42u);
                cu_cpy(c->value, OP_STUT_TXT[cu_op.p[0] > 6u ? 6u : cu_op.p[0]], sizeof c->value);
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
    } else {
        char b[12];
        cr_cell_t *c0 = &s->cell[0][0], *c1 = &s->cell[0][1], *c2 = &s->cell[0][2], *c3 = &s->cell[0][3];
        c0->flags = c1->flags = c2->flags = c3->flags = CR_CF_ON | CR_CF_PCT;
        c0->glyph = CR_G_SHIFT;
        cu_cpy(c0->label, "VOIC", sizeof c0->label);
        cu_int(b, sn->voicing, 1, sizeof b);
        cu_cpy(c0->value, sn->voicing ? b : "0", sizeof c0->value);
        c0->pct = (uint8_t)((uint32_t)(sn->voicing + 12) * 255u / 24u);

        c1->glyph = CR_G_BAR;
        cu_cpy(c1->label, "BASS", sizeof c1->label);
        cu_int(b, sn->bass_voicing, 1, sizeof b);
        cu_cpy(c1->value, sn->bass_voicing ? b : "0", sizeof c1->value);
        c1->pct = (uint8_t)((uint32_t)(sn->bass_voicing + 2) * 255u / 6u);

        c2->glyph = CR_G_ARROW;
        cu_cpy(c2->label, "PERF", sizeof c2->label);
        cu_cpy(c2->value, sn->perform_on ? CU_PERF[cu_pf_sel(0)].short_name : "off", sizeof c2->value);
        c2->pct = (uint8_t)(sn->perform_on ? 192u : 0u);

        c3->glyph = CR_G_MIX;
        cu_cpy(c3->label, CU_FX[cs.fx_sel].name, sizeof c3->label);
        cu_op_pct_text(c3->value, sizeof c3->value, cu_send_pct(cu_send(0, CU_FX[cs.fx_sel].send)));
        c3->pct = (uint8_t)((uint32_t)cu_send(0, CU_FX[cs.fx_sel].send) * 255u / 127u);
    }
}
