/* SPDX-License-Identifier: GPL-3.0-only
 * Copyright (C) 2026 ChoralRoot FM-1 contributors (OP-1 Studio OS v5) */
/* ChoralRoot FM-1 x OP-1 Studio OS v5.0:
 *   - 7 First-Class Studio Worlds accessible 1:1 from FM-1 Hardware Silkscreen:
 *       0 SYN   : TONE / MORPH / DIRT / SPACE (all 7 synths + CZ-1 DCW & Stereo Tape Flutter/Sat)
 *       1 ENV   : ATK / DEC / SUS / REL + 6 Instant Curated Shapes & Live ADSR Tracer
 *       2 FX    : 8 Stereo OP-1 FX Engines (CWO, NITRO, PHONE, PUNCH, SPRNG, PHASE, FRMNT, ENSMB)
 *       3 TAPE  : HEAD (off, 1/8..1/64, PUMP, CHOP, HALF, REV, OCT+, PHONE, SWIRL) / BRAKE / CRUSH / FREEZ
 *       4 LFO   : Living Element LFO (RATE / DEPTH / SHAPE / DEST incl. FX K1) + Oscilloscope
 *       5 LAB   : Sound Lab: SCENE (A-D smooth 300ms morph) / TOY (1-8) / PRST (1-20) / DICE
 *       6 PLAY  : ChoralRoot VOIC/MODE/RATE/BASS + Smart Chord-Dice & OP-1 Endless Chord-Sequencer
 *   - 8 Animated OP-1 Vector Toys + Talking Formant Mouth + 3-Band BBD Ensemble + Boot Logo
 *   - Bidirectional MPC Q-Link MIDI CC Bridge (CC 9 Scene, CC 12..15 Sculpt, CC 102..109 FX/Endless/ChordDice, CC 114..119 Punch/Spark/Dice)
 *
 * Included by cr_ui.c right before cu_view_screen(). */

#define CU_HOT_OP1 0xFEu
#define OP_SESS_MAGIC 0xA1u
#define OP_SESS_MAGIC_V5 0xA2u
#define CU_ENDLESS_TRIG 47u

enum { OP_TOY_MACRO = 0, OP_TOY_TAPE = 1, OP_TOY_N = 2 };
#define OP_TOY_ORBIT OP_TOY_MACRO
#define OP_TOY_WAVE  OP_TOY_MACRO
#define OP_TOY_COW   OP_TOY_MACRO
#define OP_TOY_PRISM OP_TOY_MACRO
#define OP_TOY_SKIER OP_TOY_MACRO
#define OP_TOY_DNA   OP_TOY_MACRO
#define OP_TOY_NITRO OP_TOY_MACRO
enum { OP_M_TONE, OP_M_MORPH, OP_M_DIRT, OP_M_SPACE, OP_M_N };
enum { OP_P_STUT, OP_P_BRAKE, OP_P_CRUSH, OP_P_FREEZE, OP_P_N };
enum { OP_L_RATE, OP_L_DEPTH, OP_L_SHAPE, OP_L_DEST, OP_L_N };
enum { OP_KMODE_SCULPT, OP_KMODE_ENV, OP_KMODE_FX, OP_KMODE_PUNCH, OP_KMODE_MOTION, OP_KMODE_LAB, OP_KMODE_PLAY, OP_KMODE_N };
#define OP_NPRESETS 20u
#define OP_NGENRES 8u
#define OP_SEQ_MAX 16u
#define OP_SEQ_TIE 0xFEu
#define OP_SEQ_REST 0xFFu
#define OP_SEQ_NGRV 6u

static const char OP_MAC_NAME[OP_M_N][6] AF_RES = {"TONE", "MORPH", "DIRT", "SPACE"};
static const char OP_ENV_NAME[4][4] AF_RES = {"ATK", "DEC", "SUS", "REL"};
static const char OP_PUNCH_NAME[OP_P_N][6] AF_RES = {"HEAD", "BRAKE", "CRUSH", "FREEZ"};
static const char OP_LFO_NAME[OP_L_N][6] AF_RES = {"RATE", "DEPTH", "SHAPE", "DEST"};
static const char OP_FEEL_NAME[4][5] AF_RES = {"VOIC", "STRM", "HUMN", "GRV"};
static const char OP_DICE_NAME[4][5] AF_RES = {"MODE", "KEY", "GENR", "ROLL"};
static const char OP_KBD_NAME[4][7] = {"CHORDS", "FULL", "KEY", "PROG"};
static const uint8_t OP_MAC_COL[OP_M_N] AF_RES = {CR_COL_BLUE, CR_COL_ORANGE, CR_COL_WHITE, CR_COL_GREEN};
static const char OP_STUT_TXT[12][6] AF_RES = {"off", "1/8", "1/16", "1/32", "1/64", "PUMP", "CHOP", "HALF", "REV", "OCT+", "PHONE", "SWIRL"};
static const char OP_LRATE_TXT[9][5] AF_RES = {"off", "8bar", "4bar", "2bar", "1bar", "1/2", "1/4", "1/8", "1/16"};
static const char OP_LSHAPE_TXT[5][6] AF_RES = {"SINE", "DRIFT", "STEP", "BRTH", "PULS"};
static const char OP_LDEST_TXT[7][6] AF_RES = {"TONE", "MORPH", "DIRT", "SPACE", "T+M", "ALL", "FX K1"};
static const char OP_FX_NAME[9][6] AF_RES = {"OFF", "CWO", "NITRO", "PHONE", "PUNCH", "SPRNG", "PHASE", "FRMNT", "ENSMB"};
static const char OP_SEQ_GRV[OP_SEQ_NGRV][6] AF_RES = {"WHOLE", "HALF", "B-BAP", "HOUSE", "BROKN", "FLOW"};
static const char OP_FX_KNOB[8][4][5] AF_RES = {
    {"FREQ", "DLY", "FDBK", "MIX"},
    {"CUT", "RES", "ENV", "TYPE"},
    {"TONE", "GLCH", "CRSH", "MIX"},
    {"PNCH", "SUB", "GLUE", "MIX"},
    {"TENS", "DCAY", "SHKE", "MIX"},
    {"RATE", "DPTH", "FDBK", "MIX"},
    {"VOWL", "SHFT", "RESO", "MIX"},
    {"RATE", "DPTH", "SPRD", "MIX"},
};
static const char OP_NITRO_TYPE[4][5] AF_RES = {"LP", "BP", "HP", "NTCH"};
static const uint8_t OP_FX_DEF[8][4] AF_RES = {
    {38, 46, 62, 58},
    {62, 64, 72, 15},
    {52, 24, 58, 72},
    {74, 48, 56, 82},
    {48, 68, 36, 54},
    {34, 78, 52, 62},
    {36, 52, 68, 86},
    {38, 66, 78, 62},
};
static __attribute__((noinline)) const char *op_rs(const char *s)
{
    return cr_res_ok ? s : "";
}
#define OP_STR(t, i) op_rs((t)[i])

typedef struct {
    char name[14];
    uint8_t eng, patch;
    uint8_t tone, morph, dirt, space;
    uint8_t atk, dec, sus, rel, glide;
    uint8_t fx_eng, fp0, fp1, fp2, fp3;
    uint8_t stut_toy, lfo_rs, lfo_d, ddiv;
} op_preset_t;

typedef struct {
    char name[8];
    uint8_t chords[8][6];
} op_genre_t;

#define OP_ST_TOY(st, ty) ((uint8_t)(((st) & 15u) | (((ty) & 15u) << 4)))
#define OP_LFO_RS(rt, sh) ((uint8_t)(((rt) & 15u) | (((sh) & 15u) << 4)))

/* 20 Curated Tiny-Desk x OP-1 Signature Presets (strictly in-place, verified 1-based polyphonic ROM indices) */
static const op_preset_t OP_PRESETS[OP_NPRESETS] AF_RES = {
    {"Tiny Felt EP", 16u, 16u, 48, 34, 46, 52,  2, 50, 56, 56,  0, OP_FX_PUNCH,  56, 40, 54, 78, OP_ST_TOY(0u, 0u), OP_LFO_RS(0u, 1u),  0,  7},
    {"Reed Rhodes",  16u, 12u, 54, 38, 38, 60,  3, 52, 60, 62,  0, OP_FX_PHASE,  24, 62, 42, 48, OP_ST_TOY(0u, 0u), OP_LFO_RS(2u, 1u), 24,  7},
    {"Tiny Marimba", 12u,  6u, 68, 42, 18, 54,  0, 34, 16, 38,  0, OP_FX_SPRING, 44, 60, 26, 46, OP_ST_TOY(0u, 0u), OP_LFO_RS(0u, 0u),  0,  6},
    {"DX Vibraphon", 12u, 13u, 64, 48, 16, 68,  1, 48, 34, 64,  0, OP_FX_ENSEMB, 30, 56, 72, 54, OP_ST_TOY(0u, 0u), OP_LFO_RS(3u, 0u), 22,  7},
    {"Fred Tine EP", 12u,  1u, 52, 36, 42, 56,  1, 48, 52, 58,  0, OP_FX_PUNCH,  52, 36, 58, 76, OP_ST_TOY(0u, 1u), OP_LFO_RS(0u, 1u),  0,  7},
    {"Toy Celesta",  16u, 25u, 74, 44, 22, 64,  0, 36, 20, 48,  0, OP_FX_SPRING, 48, 68, 28, 52, OP_ST_TOY(0u, 0u), OP_LFO_RS(0u, 0u),  0,  6},
    {"Kalimba Rain", 12u, 20u, 72, 46, 18, 72,  0, 32, 14, 52,  0, OP_FX_CWO,    26, 54, 48, 38, OP_ST_TOY(0u, 0u), OP_LFO_RS(4u, 1u), 18,  6},
    {"Perc Wurly",   16u, 24u, 60, 44, 48, 44,  0, 42, 46, 42,  0, OP_FX_PUNCH,  66, 42, 62, 82, OP_ST_TOY(0u, 1u), OP_LFO_RS(0u, 0u),  0,  6},
    {"Dusty Piano",  12u, 25u, 46, 38, 64, 54,  2, 48, 42, 56,  0, OP_FX_PHONE,  54, 14, 28, 36, OP_ST_TOY(0u, 1u), OP_LFO_RS(2u, 1u), 28,  8},
    {"Vinyl Keys",   13u, 22u, 40, 56, 74, 62,  8, 58, 72, 66, 10, OP_FX_PHONE,  58, 16, 32, 42, OP_ST_TOY(0u, 1u), OP_LFO_RS(2u, 1u), 38,  8},
    {"Forever Keys", 16u,  2u, 56, 52, 34, 66,  6, 56, 68, 64,  8, OP_FX_ENSEMB, 34, 62, 78, 58, OP_ST_TOY(0u, 0u), OP_LFO_RS(2u, 0u), 24,  8},
    {"Quad Marimba", 15u, 13u, 70, 50, 18, 58,  0, 36, 18, 40,  0, OP_FX_SPRING, 42, 64, 24, 48, OP_ST_TOY(0u, 0u), OP_LFO_RS(0u, 0u),  0,  6},
    {"Quad Felt EP", 15u,  1u, 50, 42, 36, 62,  2, 52, 56, 58,  0, OP_FX_PHASE,  22, 58, 44, 46, OP_ST_TOY(0u, 0u), OP_LFO_RS(2u, 1u), 22,  7},
    {"Tiny Harp",    12u, 19u, 66, 40, 14, 70,  0, 46, 22, 60,  0, OP_FX_SPRING, 38, 70, 22, 56, OP_ST_TOY(0u, 0u), OP_LFO_RS(0u, 0u),  0,  7},
    {"Elec Piano I", 16u, 26u, 54, 46, 32, 58,  2, 50, 58, 54,  0, OP_FX_PHASE,  26, 60, 40, 44, OP_ST_TOY(0u, 0u), OP_LFO_RS(3u, 0u), 24,  7},
    {"Drift Cloud",  13u, 24u, 48, 74, 34, 86, 34, 70, 86, 86, 16, OP_FX_ENSEMB, 28, 72, 86, 68, OP_ST_TOY(0u, 0u), OP_LFO_RS(1u, 3u), 38,  9},
    {"Soft Swell",   16u, 20u, 52, 66, 28, 84, 52, 72, 88, 84, 18, OP_FX_PHASE,  18, 78, 52, 56, OP_ST_TOY(0u, 0u), OP_LFO_RS(1u, 3u), 42,  9},
    {"Grain Shimmr",  8u,  2u, 78, 72, 18, 90, 24, 68, 82, 88, 10, OP_FX_SPRING, 36, 78, 20, 56, OP_ST_TOY(0u, 1u), OP_LFO_RS(2u, 3u), 36,  9},
    {"Glass Pad",    15u,  6u, 70, 68, 16, 86, 22, 64, 80, 82,  8, OP_FX_ENSEMB, 32, 68, 84, 66, OP_ST_TOY(0u, 0u), OP_LFO_RS(2u, 0u), 30,  8},
    {"Breath Choir",  8u,  3u, 58, 76, 22, 88, 42, 70, 86, 88, 14, OP_FX_CWO,    20, 66, 52, 42, OP_ST_TOY(0u, 0u), OP_LFO_RS(1u, 3u), 40,  9},
};

/* 8 Smart Chord-Dice Genre Templates (C3 base, 8 voice-led chords each, stored in .res) */
static const op_genre_t OP_GENRES[OP_NGENRES] AF_RES = {
    {"NEO-SL", {{5,39,55,58,62,65},{5,41,56,60,63,67},{5,43,53,58,62,67},{5,44,55,60,63,68},{5,46,56,60,62,67},{5,36,55,58,63,65},{5,44,60,63,67,70},{5,46,56,58,63,65}}},
    {"DILLA",  {{5,45,52,57,60,64},{5,38,53,57,60,64},{5,43,53,57,59,64},{5,40,55,59,62,66},{5,41,53,57,60,64},{5,47,55,59,62,65},{5,40,55,58,62,67},{5,45,55,59,62,64}}},
    {"HOUSE",  {{5,45,52,55,60,64},{5,41,53,57,60,64},{5,38,53,57,60,65},{5,43,53,57,62,67},{5,40,55,59,62,67},{5,41,55,57,60,64},{5,36,52,55,59,62},{5,43,55,59,60,67}}},
    {"JAZZ",   {{5,38,53,57,60,64},{5,43,53,59,64,69},{5,36,52,55,59,62},{5,45,55,58,61,64},{5,38,53,60,64,69},{5,43,53,56,59,62},{5,36,52,55,59,64},{5,36,52,57,62,67}}},
    {"GOSPEL", {{5,36,52,55,60,64},{5,40,55,58,60,64},{5,41,53,57,60,65},{5,42,57,60,63,66},{5,43,55,60,64,67},{5,45,55,61,64,69},{5,38,53,57,60,65},{5,43,53,59,62,67}}},
    {"LO-FI",  {{5,41,52,55,57,60},{5,38,52,53,57,60},{5,43,50,55,57,62},{5,36,50,52,55,59},{5,45,52,55,59,60},{5,38,53,55,57,60},{5,43,53,55,57,62},{5,36,52,55,59,64}}},
    {"TINY-D", {{5,36,52,55,59,62},{5,40,55,57,59,62},{5,41,52,55,57,64},{5,45,55,57,60,62},{5,41,53,55,57,60},{5,36,50,55,60,62},{5,38,53,57,60,64},{5,43,55,57,59,62}}},
    {"UKG",    {{5,36,55,58,62,67},{5,39,55,58,63,67},{5,41,56,60,63,68},{5,43,55,58,62,65},{5,44,56,60,63,67},{5,46,56,60,62,67},{5,38,53,58,62,65},{5,43,53,58,62,67}}},
};

typedef struct {
    uint8_t m[OP_M_N];
    uint8_t p[OP_P_N];
    uint8_t lfo[OP_L_N];
    uint8_t fx_eng, fx_on;
    uint8_t fx_p[4];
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
    uint8_t fx_eng;          /* active OP-1 FX Engine (0..8) */
    uint8_t fx_on;           /* 1: OP-1 FX Engine engaged */
    uint8_t fx_p[4];         /* 0..100 active FX knobs */
    uint8_t lfo_saved_rate;  /* saved rate for 1-tap LFO toggle */
    uint8_t seq_steps[OP_SEQ_MAX]; /* OP-1 Endless Chord-Sequencer steps (0..15 / TIE / REST) */
    uint8_t seq_len;         /* 1..16 steps */
    uint8_t seq_pos;         /* current step 0..seq_len-1 */
    uint8_t seq_run;         /* 1: Endless Sequencer playing */
    uint8_t seq_was_prog;    /* 1: PROG was already active before PLAY started Endless */
    uint8_t seq_cap;         /* 1: Endless Step-Capture REC armed */
    uint8_t seq_groove;      /* 0..5 OP-1 Endless groove */
    uint8_t seq_genre;       /* 0..7 Smart Chord-Dice genre */
    uint8_t seq_sub;         /* sub-step rhythm phase */
    uint8_t seq_trig_on;     /* 1: virtual trigger CU_ENDLESS_TRIG active */
    uint8_t seq_pad;         /* last manually triggered pad 0..7 */
    uint16_t seq_aud_ms;     /* auto-audition countdown in ms */
    uint32_t seq_acc_ms;     /* step timing accumulator in ms */
    uint8_t undo_ok;         /* 1: K4- in LAB reverts last DICE / SPARK */
    uint8_t undo_eng;
    uint8_t undo_vibe;
    uint16_t undo_pos;
    uint8_t undo_m[OP_M_N];
    uint8_t undo_p[OP_P_N];
    uint8_t undo_fxe, undo_fxon;
    uint8_t undo_fxp[4];
    uint8_t humanize;        /* 0..127 from CC 8 / OPT+K3 */
    uint8_t voicing_style;   /* 0..3 from CC 78 / OPT+K1 (CLOSE/DROP2/OPEN/SHELL) */
    uint8_t punch_held, punch_sav_stut, punch_sav_brk, punch_sav_frz;
    int16_t punch_sav_rev, punch_sav_rdec;
    uint32_t last_lit;       /* 27-bit F3..G5 last/current voicing mask for JAM keyboard */
    uint32_t focus_until;    /* active knob border highlight deadline (600 ms) */
    cr_name_t last_name;     /* persists last chord name calmly on JAM screen */
    uint8_t last_root_k;     /* 0..11 true harmonic root_pc, 0xFF none */
    int8_t lfo_last_applied; /* last ISR LFO value pushed to UI synth macros */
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

static __attribute__((noinline)) void cu_op_tset(uint32_t id, int32_t v, int32_t lo, int32_t hi)
{
    track_t *t = &trk[CR_PART_CHORD];
    v = cu_op_clamp(v, lo, hi);
    fm1_irq_off();
    t->p[id] = (int16_t)v;
    fm1_irq_on();
}

static __attribute__((noinline)) void cu_op_init(void);
static __attribute__((noinline)) void cu_op_rt_sync_lfo(void)
{
    fm1_irq_off();
    op_rt.lfo_rate = cu_op.lfo[OP_L_RATE];
    op_rt.lfo_depth = cu_op.lfo[OP_L_DEPTH];
    op_rt.lfo_shape = cu_op.lfo[OP_L_SHAPE];
    op_rt.lfo_dest = cu_op.lfo[OP_L_DEST];
    fm1_irq_on();
}

static __attribute__((noinline)) void cu_op_rt_sync_seq(int reset_pos)
{
    uint32_t k;
    fm1_irq_off();
    op_rt.seq_len = cu_op.seq_len;
    op_rt.seq_groove = cu_op.seq_groove;
    op_rt.seq_prog = (uint8_t)(cs.prog_sel % CRPG_N);
    op_rt.seq_nk = (uint8_t)crp_nkeys(op_rt.seq_prog);
    op_rt.seq_win = cs.prog_win;
    for (k = 0; k < OP_SEQ_MAX; k++)
        op_rt.seq_steps[k] = cu_op.seq_steps[k];
    if (reset_pos) {
        op_rt.seq_pos = 0;
        op_rt.seq_sub = 0;
        op_rt.seq_rem96 = 0;
    }
    op_rt.seq_run = cu_op.seq_run;
    if (!cu_op.seq_run) {
        op_rt.seq_was_run = 0;
        op_rt_seq_trig(0, 0);
    }
    fm1_irq_on();
}

static __attribute__((noinline)) void cu_op_sync_dsp(void)
{
#if CR_OP_DSP
    uint32_t k;
    op_dsp.dirt = cu_op.eff[OP_M_DIRT];
    op_dsp.space = cu_op.eff[OP_M_SPACE];
    op_dsp.stutter = cu_op.p[OP_P_STUT];
    op_dsp.brake = cu_op.p[OP_P_BRAKE];
    op_dsp.crush = cu_op.p[OP_P_CRUSH];
    op_dsp.fx_eng = cu_op.fx_on ? cu_op.fx_eng : 0u;
    for (k = 0; k < 4u; k++)
        op_dsp.fx_p[k] = cu_op.fx_p[k];
#endif
    cu_op_rt_sync_lfo();
}

static void cu_op_fx_clear_if(uint32_t eng)
{
    (void)eng; /* Click-free fade-out -> clear -> fade-in handled inside op_dsp_block() */
}

static __attribute__((noinline)) void cu_op_msg2(const char *a, const char *b, uint8_t col)
{
    char msg[24];
    cu_cpy(msg, a, sizeof msg);
    cu_cat(msg, b, sizeof msg);
    cu_message(msg, col);
}

static void cu_op_fx_select(uint32_t eng, int load_def, int silent)
{
    uint32_t k;
    cu_op_init();
    eng %= OP_FX_N;
    cu_op_fx_clear_if(eng);
    cu_op.fx_eng = (uint8_t)eng;
    cu_op.fx_on = (uint8_t)(eng != 0u);
    if (load_def && eng > 0u) {
        for (k = 0; k < 4u; k++)
            cu_op.fx_p[k] = cr_res_ok ? OP_FX_DEF[eng - 1u][k] : 50u;
    }
    cu_op_sync_dsp();
    if (!silent) {
        cu_op.hit = 200;
        cu_op_msg2("FX \267 ", OP_STR(OP_FX_NAME, eng), eng ? CR_COL_ORANGE : CR_COL_MID);
    }
}

static void cu_op_fx_step(int32_t s)
{
    cu_op_init();
    cu_op_fx_select((uint32_t)(((int32_t)cu_op.fx_eng + (s > 0 ? 1 : -1) + (int32_t)OP_FX_N) % (int32_t)OP_FX_N), 1, 0);
}

static void cu_op_fx_toggle(void)
{
    cu_op_init();
    if (!cu_op.fx_eng) {
        cu_op_fx_select(OP_FX_CWO, 1, 0);
        return;
    }
    cu_op.fx_on ^= 1u;
    cu_op_sync_dsp();
    cu_op.hit = 180;
    cu_op_msg2("FX \267 ", cu_op.fx_on ? OP_STR(OP_FX_NAME, cu_op.fx_eng % OP_FX_N) : "BYPASS",
               cu_op.fx_on ? CR_COL_ORANGE : CR_COL_MID);
}

static const op_scene_t OP_DEF_SC[4] AF_RES = {
    {{58, 42, 44, 42}, {0, 0, 0, 0},  {0, 40, 1, 4}, OP_FX_PUNCH,  1, {74, 48, 56, 82}, OP_TOY_TAPE},
    {{84, 72, 22, 76}, {0, 0, 0, 0},  {3, 48, 0, 4}, OP_FX_PHASE,  1, {34, 78, 52, 62}, OP_TOY_ORBIT},
    {{68, 54, 52, 34}, {7, 0, 38, 0}, {0, 40, 2, 0}, OP_FX_NITRO,  1, {52, 72, 82, 15}, OP_TOY_NITRO},
    {{46, 82, 36, 92}, {0, 0, 0, 92}, {2, 64, 1, 5}, OP_FX_SPRING, 1, {48, 72, 34, 58}, OP_TOY_DNA},
};

static __attribute__((noinline)) void cu_op_init(void)
{
    uint32_t k;
    if (cu_op.init_done)
        return;
    cu_op.init_done = 1;
    cu_op.sculpt_on = 0;
    cu_op.kmode = OP_KMODE_SCULPT;
    cu_op.toy = OP_TOY_MACRO;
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
    cu_op.lfo_saved_rate = 4u;
    cu_op.seq_len = 8u;
    for (k = 0; k < OP_SEQ_MAX; k++)
        cu_op.seq_steps[k] = (uint8_t)(k & 7u);
    cu_op.seq_groove = 2u; /* B-BAP default groove */
    cu_op.lfo[OP_L_DEST] = 4;  /* T+M default */
    cu_op.fx_eng = OP_FX_OFF;
    cu_op.fx_on = 0;
    for (k = 0; k < 4u; k++)
        cu_op.fx_p[k] = cr_res_ok ? OP_FX_DEF[0][k] : 50u;
    cu_op.focus = 4;
    cu_op.last_root_k = 0xFFu;
    cu_op.last_perf_pos = -1;
    cu_op.rng = 0x51A7F00Du;
    /* 4 MPC-ready studio scenes: A Punch Soul, B Cosmic Phase, C Acid HalfTime, D Spring Cloud */
    if (cr_res_ok) {
        for (k = 0; k < 4u; k++)
            cu_op.sc[k] = OP_DEF_SC[k];
    }
    cu_op.scene = 0;
    cu_op_sync_dsp();
}

static int cu_op_active(void)
{
    cu_op_init();
    if (cs.view == V_PLAY)
        return 1;
    return cu_op.sculpt_on != 0u;
}

static __attribute__((noinline)) void cu_op_apply_space_val(int32_t v)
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

static void cu_op_apply_val_ex(uint32_t k, int32_t v, int live_mod)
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
            if (ENGINES[ENGI_QUAD]->deep && ENGINES[ENGI_QUAD]->deep->set)
                ENGINES[ENGI_QUAD]->deep->set(&trk[CR_PART_CHORD], 4u, 0u, 18 + (v * 109) / 100);
            cu_op_tset(P_E4, -12 + (v * 24) / 100, -26, 26);
        } else
#endif
#if FELUCCA_GRAIN
        if (e == ENGI_GRAIN) {
            if (ENGINES[ENGI_GRAIN]->deep && ENGINES[ENGI_GRAIN]->deep->set)
                ENGINES[ENGI_GRAIN]->deep->set(&trk[CR_PART_CHORD], 4u, 0u, 8 + (v * 119) / 100);
        } else
#endif
#if FELUCCA_CZ
        if (e == ENGI_CZ) {
            int32_t dcw = 12 + (v * 87) / 100;
            cz_dset(&trk[CR_PART_CHORD], 11u, 0u, dcw);
            cz_dset(&trk[CR_PART_CHORD], 11u, 1u, dcw);
            cz_dset(&trk[CR_PART_CHORD], 26u, 0u, dcw);
            cz_dset(&trk[CR_PART_CHORD], 26u, 1u, dcw);
        } else
#endif
        if (e == ENGI_FM6) {
            if (!live_mod)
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
        } else if (xfp[XP_FON] == 2) {
            xfp[XP_FON] = 0;
        }
        break;
    }

    case OP_M_MORPH: {
#if CR_OP_DSP
        if (e != ENGI_FM6)
            op_dsp.morph_mod = 0;
#endif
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
            cu_op_tset(P_E5, 24 + (v * 96) / 100, 0, 127);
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
            if (!live_mod) {
                cu_op_tset(P_E1, -4 + (v * 11) / 100, -7, 7);
                cu_op_tset(P_E6, (v * 88) / 100, 0, 127);
#if CR_OP_DSP
                op_dsp.morph_mod = 0;
#endif
            } else {
#if CR_OP_DSP
                op_dsp.morph_mod = (int8_t)cu_op_clamp(((v - (int32_t)cu_op.m[OP_M_MORPH]) * 3) >> 2, -40, 40);
#endif
            }
        } else if (e == 7u) {
            cu_op_tset(P_E2, -4 + (v * 10) / 100, -8, 8);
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

static void cu_op_apply_val(uint32_t k, int32_t v)
{
    cu_op_apply_val_ex(k, v, 0);
}

static void cu_op_apply(uint32_t k)
{
    cu_op_apply_val_ex(k, (int32_t)cu_op.m[k & 3u], 0);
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
    const eng_deep_t *dp = ENGINES[e]->deep;
    int32_t v, pg = e == ENGI_VA ? 10 : e == ENGI_PROPHET ? 7 : e == ENGI_QUAD ? 12 : -1;
    k &= 3u;
    if (pg >= 0 && dp && dp->get) {
        v = dp->get(t, (uint32_t)pg, k);
        return (uint8_t)cu_op_clamp((v * 100 + 63) / 127, 0, 100);
    }
    if (e == ENGI_FM6 && dp && dp->get) {
        v = dp->get(t, k == 2u ? 20u : 19u, k);
        if (k == 2u)
            return (uint8_t)cu_op_clamp(v <= 0 ? 0 : v <= 55 ? 1 : ((v - 55) * 100 + 22) / 44, 0, 100);
        if (k == 1u)
            return (uint8_t)cu_op_clamp(((82 - v) * 100 + 28) / 56, 0, 100);
        return (uint8_t)cu_op_clamp(((99 - v) * 100) / (k == 3u ? 82 : 79), 0, 100);
    }
#if FELUCCA_CZ
    if (e == ENGI_CZ && dp && dp->get) {
        v = dp->get(t, k == 2u ? 16u : 15u, k == 2u ? 1u : k);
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
    const eng_deep_t *dp = ENGINES[e]->deep;
    int32_t v127, pg = e == ENGI_VA ? 10 : e == ENGI_PROPHET ? 7 : e == ENGI_QUAD ? 12 : -1;
    k &= 3u;
    pct = cu_op_clamp(pct, 0, 100);
    v127 = (pct * 127 + 50) / 100;
    if (pg >= 0 && dp && dp->set) {
        if (e == ENGI_QUAD && (k == 1u || k == 3u) && v127 > 126)
            v127 = 126;
        dp->set(t, (uint32_t)pg, k, v127);
        if (e == ENGI_PROPHET && k == 3u && v127 > 0)
            dp->set(t, 8u, 1u, 1);
        return;
    }
    if (e == ENGI_FM6) {
        uint8_t v[FP_SIZE + 1u];
        uint32_t alg, op;
        memcpy(v, fm6_patch[CR_PART_CHORD], FP_SIZE);
        alg = v[FP_ALG] & 31u;
        for (op = 0; op < 6u; op++) {
            uint32_t b = (5u - op) * FP_OP;
            if (!fm6_carrier(alg, op + 1u))
                continue;
            if (k == 2u) {
                uint8_t lv = pct <= 0 ? 0u : (uint8_t)(55 + (pct * 44) / 100);
                v[b + FP_L1 + 1u] = lv;
                v[b + FP_L1 + 2u] = lv;
            } else if (k == 1u) {
                v[b + FP_R1 + 1u] = (uint8_t)(82 - (pct * 56) / 100);
            } else {
                v[b + FP_R1 + k] = (uint8_t)(99 - (pct * (k == 3u ? 82 : 79)) / 100);
            }
        }
        fm6_put_patch(CR_PART_CHORD, v, 0);
        return;
    }
#if FELUCCA_CZ
    if (e == ENGI_CZ && dp && dp->set) {
        uint32_t ln;
        for (ln = 0; ln < 2u; ln++) {
            uint32_t cpg = ln ? 30u : 15u;
            if (k == 2u) {
                dp->set(t, cpg + 1u, 1u, (pct * 99) / 100);
            } else if (k == 3u) {
                int32_t r = 99 - (pct * 78) / 100;
                dp->set(t, cpg, 2u, r);
                dp->set(t, cpg, 3u, r);
            } else {
                dp->set(t, cpg, k, 99 - (pct * 74) / 100);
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
    static const char ENM[6][14] AF_RES = {"ENV \267 PLUCK", "ENV \267 STAB", "ENV \267 KEYS",
                                           "ENV \267 PAD", "ENV \267 SWELL", "ENV \267 DRONE"};
    static const uint8_t ESHP[6][4] AF_RES = {
        {0, 26, 0, 24}, {0, 36, 48, 22}, {4, 58, 66, 46},
        {42, 68, 86, 72}, {74, 72, 92, 86}, {56, 80, 100, 96}
    };
    uint32_t k, sh = cu_op.env_shape % 6u;
    cu_op_init();
    if (!cr_res_ok)
        return;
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
    cu_op.undo_fxe = cu_op.fx_eng;
    cu_op.undo_fxon = cu_op.fx_on;
    for (k = 0; k < 4u; k++) {
        cu_op.undo_m[k] = cu_op.m[k];
        cu_op.undo_p[k] = cu_op.p[k];
        cu_op.undo_fxp[k] = cu_op.fx_p[k];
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
    cu_op_fx_select(cu_op.undo_fxe, 0, 0);
    cu_op.fx_on = cu_op.undo_fxon;
    for (k = 0; k < 4u; k++) {
        cu_op.m[k] = cu_op.undo_m[k];
        cu_op.p[k] = cu_op.undo_p[k];
        cu_op.fx_p[k] = cu_op.undo_fxp[k];
        cu_op_apply(k);
    }
    cu_op_sync_dsp();
    cu_op_apply_space_val((int32_t)cu_op.eff[OP_M_SPACE]);
    cu_op.undo_ok = 0;
    cu_op.hit = 210;
    cu_message("Undo Dice!", CR_COL_BLUE);
}

static void cu_op_preset_load(uint32_t idx, int full_load, int jitter)
{
    uint32_t k;
    const op_preset_t *pr;
    cu_op_init();
    if (!cr_res_ok)
        return;
    idx %= OP_NPRESETS;
    cu_op.vibe = (uint8_t)idx;
    pr = &OP_PRESETS[idx];
    if (full_load) {
        if (eng_ok(pr->eng)) {
            uint32_t np = pool_count(pr->eng);
            uint32_t pos = np > 1u ? (pr->patch < np ? pr->patch : 1u) : 0u;
            cu_pos_sync();
            cu_pool_load(0, pr->eng, pos);
            cu_sends_to_fx();
        }
        cu_op.toy = (uint8_t)((pr->stut_toy >> 4) % OP_TOY_N);
        cu_op.p[OP_P_STUT] = (uint8_t)((pr->stut_toy & 15u) % OP_ST_N);
        cu_op.p[OP_P_BRAKE] = 0;
        cu_op.p[OP_P_CRUSH] = 0;
        cu_op.p[OP_P_FREEZE] = 0;
        cu_op.lfo[OP_L_RATE] = (uint8_t)((pr->lfo_rs & 15u) % 9u);
        if (cu_op.lfo[OP_L_RATE])
            cu_op.lfo_saved_rate = cu_op.lfo[OP_L_RATE];
        cu_op.lfo[OP_L_SHAPE] = (uint8_t)((pr->lfo_rs >> 4) % 5u);
        cu_op.lfo[OP_L_DEPTH] = pr->lfo_d;
        cu_op_glide_set(pr->glide);
        cu_op_env_set(1u, pr->dec);
        cu_op_env_set(2u, pr->sus);
    }
    {
        uint32_t fxe = pr->fx_eng % OP_FX_N;
        cu_op_fx_clear_if(fxe);
        cu_op.fx_eng = (uint8_t)fxe;
        cu_op.fx_on = (uint8_t)(fxe != 0u);
        cu_op.fx_p[0] = pr->fp0;
        cu_op.fx_p[1] = pr->fp1;
        cu_op.fx_p[2] = pr->fp2;
        cu_op.fx_p[3] = pr->fp3;
    }
    {
        int32_t base[4] = {pr->tone, pr->morph, pr->dirt, pr->space};
        cu_op.morph_rem = 0;
#if CR_OP_DSP
        op_dsp.morph_mod = 0;
#endif
        for (k = 0; k < OP_M_N; k++) {
            int32_t jit = jitter ? ((int32_t)(cu_op_rand() % 19u) - 9) : 0;
            cu_op.m[k] = (uint8_t)cu_op_clamp(base[k] + jit, 4, 98);
            cu_op_apply(k);
        }
    }
    xfp[XP_DSYNC] = 1;
    xfp[XP_DDIV] = (int16_t)pr->ddiv;
    cu_op_env_set(0u, (int32_t)pr->atk + (jitter ? ((int32_t)(cu_op_rand() % 7u) - 3) : 0));
    cu_op_env_set(3u, (int32_t)pr->rel + (jitter ? ((int32_t)(cu_op_rand() % 13u) - 6) : 0));
    cu_op_sync_dsp();
    cu_op.env_shape = 0;
    cu_op.spark = 255;
    cu_op.hit = 255;
    cu_op.seed = (uint8_t)(cu_op_rand() & 255u);
    cu_message(pr->name, CR_COL_YELLOW);
}

static void cu_op_preset_step(int32_t s)
{
    cu_op_init();
    cu_op_preset_load((uint32_t)(((int32_t)cu_op.vibe + (s > 0 ? 1 : -1) + (int32_t)OP_NPRESETS) % (int32_t)OP_NPRESETS), 1, 0);
}

static void cu_op_spark_ex(int save_undo)
{
    uint32_t r = cu_op_rand();
    cu_op_init();
    if (save_undo)
        cu_op_undo_snap();
    cu_op_preset_load((cu_op.vibe + 1u + (r % (OP_NPRESETS - 1u))) % OP_NPRESETS, 0, 1);
}

static void cu_op_spark(void)
{
    cu_op_spark_ex(1);
}

static void cu_op_dice(void)
{
    uint32_t neng = 0, cur, r, e, np, pos;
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
    cu_op_msg2("DICE \267 ", ENGINES[e % NENGINES]->name, CR_COL_MAGENTA);
}

static void cu_op_reset(void)
{
    uint32_t k;
    cu_op_init();
    cu_op.morph_rem = 0;
    cu_op.p[0] = cu_op.p[1] = cu_op.p[2] = cu_op.p[3] = 0;
    cu_op.lfo[OP_L_RATE] = 0;
    cu_op.lfo_cur = 0;
    cu_op_fx_select(OP_FX_OFF, 0, 0);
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
    cu_op_fx_clear_if(sc->fx_eng);
    cu_op.fx_eng = (uint8_t)(sc->fx_eng % OP_FX_N);
    cu_op.fx_on = sc->fx_on;
    for (k = 0; k < 4u; k++) {
        cu_op.morph_tgt[k] = sc->m[k];
        cu_op.p[k] = sc->p[k];
        cu_op.lfo[k] = sc->lfo[k];
        cu_op.fx_p[k] = sc->fx_p[k];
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
    sc->fx_eng = cu_op.fx_eng;
    sc->fx_on = cu_op.fx_on;
    for (k = 0; k < 4u; k++) {
        sc->m[k] = cu_op.m[k];
        sc->p[k] = cu_op.p[k];
        sc->lfo[k] = cu_op.lfo[k];
        sc->fx_p[k] = cu_op.fx_p[k];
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

/* Direct SELECT encoder step inside OP-1 Studio: glide seamlessly across all 7 OP-1 Worlds! */
static void cu_op_world_step(int32_t s)
{
    cu_op_init();
    cu_op.kmode = (uint8_t)(((int32_t)cu_op.kmode + (s > 0 ? 1 : -1) + (int32_t)OP_KMODE_N) % (int32_t)OP_KMODE_N);
    cu_op.hit = 160;
    cu_hot.until = 0;
}

static void cu_op_jump_world(uint32_t w)
{
    cu_op_init();
    cu_op.kmode = (uint8_t)(w % OP_KMODE_N);
    cu_op.hit = 160;
    cu_hot.until = 0;
}

static int cu_op_in(uint32_t m)
{
    cu_op_init();
    return cu_op.kmode == m;
}

static uint32_t cu_op_seq_state(void)
{
    cu_op_init();
    cu_op.seq_run = op_rt.seq_run;
    return (cu_op.seq_run ? 1u : 0u) | (cu_op.seq_cap ? 2u : 0u);
}

static void cu_op_tape_panic(void)
{
    uint32_t k;
    cu_op_init();
    for (k = 0; k < OP_P_N; k++)
        cu_op.p[k] = 0;
    cu_op_sync_dsp();
    cu_op_apply_space_val((int32_t)cu_op.eff[OP_M_SPACE]);
    cu_op.hit = 180;
    cu_message("Tape \267 CLEAR", CR_COL_GREEN);
}

static void cu_op_lfo_toggle(void)
{
    uint32_t k;
    cu_op_init();
    if (cu_op.lfo[OP_L_RATE]) {
        cu_op.lfo_saved_rate = cu_op.lfo[OP_L_RATE];
        cu_op.lfo[OP_L_RATE] = 0;
        cu_op.lfo_cur = 0;
        for (k = 0; k < OP_M_N; k++)
            cu_op_apply(k);
#if CR_OP_DSP
        op_dsp.fx_p[0] = cu_op.fx_p[0];
#endif
        cu_message("LFO \267 OFF", CR_COL_MID);
    } else {
        cu_op.lfo[OP_L_RATE] = cu_op.lfo_saved_rate ? cu_op.lfo_saved_rate : 4u;
        if (!cu_op.lfo[OP_L_DEPTH])
            cu_op.lfo[OP_L_DEPTH] = 40u;
        cu_message("LFO \267 ON", CR_COL_GREEN);
    }
    cu_op.hit = 180;
}

/* Smart Chord-Dice: writes a curated, voice-led 8-chord progression into RAM slot 15 */
static void cu_op_chord_dice(int step_genre)
{
    uint8_t ch[8][6];
    char nm[CRPG_NAME + 1];
    const op_genre_t *g;
    uint32_t k, i, rot;
    cu_op_init();
    if (!cr_res_ok)
        return;
    if (step_genre)
        cu_op.seq_genre = (uint8_t)((cu_op.seq_genre + (step_genre > 0 ? 1u : OP_NGENRES - 1u)) % OP_NGENRES);
    g = &OP_GENRES[cu_op.seq_genre % OP_NGENRES];
    rot = cu_op_rand() & 3u;
    for (k = 0; k < 8u; k++) {
        const uint8_t *src = g->chords[(k + rot) & 7u];
        uint32_t r = cu_op_rand();
        for (i = 0; i < 6u; i++)
            ch[k][i] = src[i];
        if ((r & 7u) == 1u && ch[k][5] <= 74u) ch[k][5] += 2u;
        else if ((r & 7u) == 2u && ch[k][2] >= 54u) ch[k][2] -= 2u;
        else if ((r & 7u) == 3u && ch[k][1] <= 38u) ch[k][1] += 12u;
    }
    cu_cpy(nm, "DICE ", sizeof nm);
    cu_cat(nm, g->name, sizeof nm);
    if (!crp_set_ram_slot(15u, nm, ch))
        return;
    cs.prog_sel = 15u;
    cs.prog_win = 0;
    cs.prog_off = 0;
    for (k = 0; k < 8u; k++)
        cu_op.seq_steps[k] = (uint8_t)k;
    cu_op.seq_len = 8u;
    cu_op.seq_pos = 0;
    cu_op.spark = 220;
    cu_op.hit = 220;
    cu_op_msg2("DICE \267 ", g->name, CR_COL_YELLOW);
}

static void cu_op_seq_trig(int down, uint32_t step_v)
{
    if (!down) {
        if (cu_op.seq_trig_on) {
            cr_post(CRE_PKEY, CU_ENDLESS_TRIG, 0, 0);
            cu_op.seq_trig_on = 0;
        }
        return;
    }
    {
        uint32_t p = cs.prog_sel % CRPG_N;
        uint32_t nk = crp_nkeys(p);
        uint32_t idx;
        if (!nk)
            return;
        idx = (step_v + 12u * (uint32_t)cs.prog_win) % nk;
        cr_post(CRE_PKEY, CU_ENDLESS_TRIG, 112u, (int32_t)(1u | (idx << 1) | (p << 7)));
        cu_op.seq_trig_on = 1;
    }
}

static void cu_op_prog_enter(void)
{
    if (cu.clock)
        cu_lock_tap();
    cu_prog_set(1);
    cu_post_kbd();
    cu_op_rt_sync_seq(0);
    if (!cu_op.seq_run) {
        cu_op.seq_pad = 0;
        cu_op_seq_trig(1, 0);
        cu_op.seq_aud_ms = 360u;
    }
}

static void cu_op_seq_stop(void)
{
    uint8_t restore;
    cu_op_init();
    restore = (uint8_t)((cu_op.seq_run || op_rt.seq_run) && !cu_op.seq_was_prog && cs.prog_on);
    if (cu_op.seq_trig_on) {
        cu_op_seq_trig(0, 0);
        if (cr_snap.latching || cs.sticky)
            cr_post(CRE_PANIC, 0, 0, 0);
    }
    cu_op.seq_run = 0;
    cu_op.seq_was_prog = 0;
    cu_op.seq_cap = 0;
    cu_op.seq_aud_ms = 0;
    cu_op.seq_acc_ms = 0;
    cu_op_rt_sync_seq(1);
    if (restore) {
        cu_prog_set(0);
        cs.prog_off = 0;
        cu_post_kbd();
    }
}

static void cu_op_seq_toggle(void)
{
    cu_op_init();
    cu_op.seq_run = op_rt.seq_run;
    if (cu_op.seq_run) {
        cu_op_seq_stop();
        cu_message("Endless \267 STOP", CR_COL_MID);
    } else {
        cu_op.seq_cap = 0;
        cu_op.seq_aud_ms = 0;
        if (!crp_nkeys(cs.prog_sel))
            cu_op_chord_dice(0);
        if (!cu_op.seq_len)
            cu_op.seq_len = 8u;
        cu_op.seq_was_prog = cs.prog_on ? 1u : 0u;
        cu_prog_set(1);
        cu_post_kbd();
        cu_op.seq_run = 1;
        cu_op.seq_pos = 0;
        cu_op.seq_sub = 0;
        cu_op.seq_acc_ms = 0;
        cu_op_rt_sync_seq(1);
        cu_message("Endless \267 PLAY", CR_COL_GREEN);
    }
    cu_op.hit = 180;
}

static void cu_op_seq_cap_toggle(void)
{
    cu_op_init();
    if (cu_op.seq_cap) {
        cu_op.seq_cap = 0;
        if (!cu_op.seq_len)
            cu_op.seq_len = 8u;
        cu_message("Endless \267 READY", CR_COL_ORANGE);
    } else {
        cu_op_seq_stop();
        if (!crp_nkeys(cs.prog_sel))
            cu_op_chord_dice(0);
        cu_prog_set(1);
        cu_post_kbd();
        cu_op.seq_cap = 1;
        cu_op.seq_len = 0;
        cu_op.seq_pos = 0;
        cu_message("Endless \267 REC", CR_COL_RED);
    }
    cu_op.hit = 180;
}

static void cu_op_pad_hit(uint32_t k)
{
    cu_op_init();
    cu_op.seq_aud_ms = 0;
    cu_op.seq_pad = (uint8_t)(k & 7u);
    if (!cu_op.seq_cap)
        return;
    if (cu_op.seq_len >= OP_SEQ_MAX)
        cu_op.seq_len = 0;
    cu_op.seq_steps[cu_op.seq_len++] = (uint8_t)(k & 15u);
    cu_op.seq_pos = (uint8_t)(cu_op.seq_len - 1u);
    cu_op.hit = 200;
}

static void cu_op_seq_cap_oct(int up)
{
    cu_op_init();
    if (!cu_op.seq_cap)
        return;
    if (up) {
        if (cu_op.seq_len >= OP_SEQ_MAX) cu_op.seq_len = 0;
        cu_op.seq_steps[cu_op.seq_len++] = OP_SEQ_REST;
        cu_op.seq_pos = (uint8_t)(cu_op.seq_len - 1u);
        cu_op.hit = 160;
        cu_message("Step \267 REST", CR_COL_MID);
    } else {
        if (cu_op.seq_len > 0u) {
            cu_op.seq_len--;
            cu_op.seq_pos = cu_op.seq_len ? (uint8_t)(cu_op.seq_len - 1u) : 0u;
        }
        cu_op.hit = 140;
        cu_message("Step \267 UNDO", CR_COL_ORANGE);
    }
}

static void cu_op_seq_tr_step(int32_t s)
{
    char b[8];
    int32_t tv;
    cu_op_init();
    if (cs.prog_on) {
        cs.prog_tr = (int8_t)cu_op_clamp((int32_t)cs.prog_tr + (s > 0 ? 1 : -1), -12, 12);
        cr_post(CRE_PROGTR, 0, 0, cs.prog_tr);
        tv = cs.prog_tr;
    } else {
        cs.transpose = (int8_t)cu_op_clamp((int32_t)cs.transpose + (s > 0 ? 1 : -1), -12, 12);
        cr_post(CRE_TRANSPOSE, 0, 0, cs.transpose);
        tv = cs.transpose;
    }
    cu_int(b, tv, 1, sizeof b);
    cu_op_msg2("Transpose \267 ", tv ? b : "0", CR_COL_YELLOW);
    cu_op.hit = 160;
}

static void cu_op_seq_tick(uint32_t dt)
{
    /* Audition countdown only; real 96-PPQN Endless sequencing now runs in audio ISR (cr_out.c op_rt_seq_step1)! */
    if (cu_op.seq_aud_ms) {
        if (dt >= cu_op.seq_aud_ms) {
            cu_op.seq_aud_ms = 0;
            if (!op_rt.seq_run) cu_op_seq_trig(0, 0);
        } else {
            cu_op.seq_aud_ms = (uint16_t)(cu_op.seq_aud_ms - dt);
        }
    }
    if (cu_op.seq_run && !op_rt.seq_run) {
        if (!cu_op.seq_was_prog && cs.prog_on) {
            cu_prog_set(0);
            cs.prog_off = 0;
            cu_post_kbd();
        }
        cu_op.seq_was_prog = 0;
    }
    cu_op.seq_run = op_rt.seq_run;
    if (cu_op.seq_run && op_rt.seq_pos != cu_op.seq_pos) {
        cu_op.seq_pos = op_rt.seq_pos;
        cu_op.hit = 210;
    }
}

static int cu_op_fx_live(void)
{
    cu_op_init();
    return cu_op.p[OP_P_STUT] != 0u || cu_op.p[OP_P_BRAKE] > 5u || cu_op.p[OP_P_CRUSH] > 5u ||
           cu_op.p[OP_P_FREEZE] > 5u || (cu_op.fx_eng != OP_FX_OFF && cu_op.fx_on);
}

/* Direct zero-combo 1-Finger Chord Progression & Smart Chord-Dice Dial on ALGORITHM inside PLAY World! */
static void cu_op_prog_step(int32_t s)
{
    char nm[CRPG_NAME + 1];
    int32_t cur, nxt, tot = (int32_t)(CRPG_N - 1u + OP_NGENRES);
    cu_op_init();
    if (!cs.prog_on)
        cur = 0;
    else if (cs.prog_sel == 15u)
        cur = (int32_t)(CRPG_N + (cu_op.seq_genre % OP_NGENRES));
    else
        cur = (int32_t)cs.prog_sel + 1;
    nxt = cur + (s > 0 ? 1 : -1);
    while (nxt > 0 && nxt < (int32_t)CRPG_N && !crp_nkeys((uint32_t)(nxt - 1)))
        nxt += (s > 0 ? 1 : -1);
    if (nxt < 0)
        nxt = tot;
    else if (nxt > tot)
        nxt = 0;
    if (nxt == 0) {
        cu_op_seq_stop();
        cu_prog_set(0);
        cs.prog_off = 0;
        cu_post_kbd();
        cu_message("Keys: Chords", CR_COL_GREEN);
    } else if (nxt >= (int32_t)CRPG_N) {
        cu_op.seq_genre = (uint8_t)(nxt - (int32_t)CRPG_N);
        cu_op_chord_dice(0);
        cu_op_prog_enter();
    } else {
        cs.prog_sel = (uint8_t)(nxt - 1);
        cs.prog_off = 0;
        cu_prog_fit();
        cu_op_prog_enter();
        crp_name(cs.prog_sel, nm);
        cu_op_msg2("PROG \267 ", nm, CR_COL_PURPLE);
    }
    cu_op.hit = 180;
}

static __attribute__((noinline)) void cu_op_vstyle_step(int32_t s)
{
    cu_op_init();
    cu_op.voicing_style = (uint8_t)((cu_op.voicing_style + (s > 0 ? 1u : 3u)) & 3u);
    cr_post(CRE_VSTYLE, 0, 0, (int32_t)cu_op.voicing_style);
    cu_op.hit = 160;
    cu_op_msg2("VOIC \267 ", OP_STR(OP_DRW_VST, cu_op.voicing_style), CR_COL_BLUE);
}
static __attribute__((noinline)) void cu_op_scene_step(int32_t s)
{
    cu_op_init();
    cu_op_scene_load((uint32_t)(((int32_t)cu_op.scene + (s > 0 ? 1 : 3)) & 3));
}
static uint32_t cu_op_kbd_mode(void)
{
    return cs.prog_on ? 3u : cs.kbd_full ? 1u : cs.key_on ? 2u : 0u;
}
static __attribute__((noinline)) void cu_op_kbd_set(uint32_t m)
{
    cu_op_init();
    m &= 3u;
    if (m != 3u && (cu_op.seq_run || op_rt.seq_run)) {
        cu_op.seq_was_prog = 1u;
        cu_op_seq_stop();
    }
    if (m == 0u) {
        cu_prog_set(0);
        cs.prog_off = 0;
        cs.kbd_full = 0;
        cs.key_on = 0;
        cu_fsc_enter();
        cu_post_key();
        cu_post_kbd();
    } else if (m == 1u) {
        cu_prog_set(0);
        cs.prog_off = 0;
        cs.kbd_full = 1;
        cs.key_on = 0;
        cu_fsc_enter();
        cu_post_key();
        cu_post_kbd();
    } else if (m == 2u) {
        cu_prog_set(0);
        cs.prog_off = 0;
        cs.kbd_full = 0;
        cs.key_on = 1;
        cs.key_notes = 0;
        cr_post(CRE_KEYPLAYS, 0, 0, 0);
        cu_fsc_enter();
        cu_post_key();
        cu_post_kbd();
    } else {
        if (!crp_nkeys(cs.prog_sel))
            cu_op_chord_dice(0);
        cs.prog_off = 0;
        cu_prog_set(1);
        cu_post_kbd();
    }
    cu_op.hit = 160;
    cu_op_msg2("KBD \267 ", OP_KBD_NAME[m],
               m == 3u ? CR_COL_ORANGE : m == 2u ? CR_COL_BLUE : m == 1u ? CR_COL_GREEN : CR_COL_WHITE);
}
static __attribute__((noinline)) void cu_op_tonic_step(int32_t s)
{
    cu_op_init();
    if (cs.prog_on || cs.kbd_full || !cs.key_on)
        cu_op_kbd_set(2u);
    else
        cs.tonic = (uint8_t)(((int32_t)cs.tonic + (s > 0 ? 1 : 11)) % 12);
    cu_post_key();
    cu_op.hit = 140;
}
static __attribute__((noinline)) void cu_op_scale_step(int32_t s)
{
    cu_op_init();
    if (cs.prog_on || cs.kbd_full || !cs.key_on)
        cu_op_kbd_set(2u);
    cs.scale = (uint8_t)(((int32_t)cs.scale + (s > 0 ? 1 : -1) + (int32_t)CR_SCALE_COUNT) % (int32_t)CR_SCALE_COUNT);
    cu_post_key();
    cu_op.hit = 140;
}
static void cu_op_scl_tap(void)
{
    cu_op_init();
    if (cu_op.kmode != OP_KMODE_LAB) {
        cu_op_jump_world(OP_KMODE_LAB);
        return;
    }
    if (cs.prog_on) {
        if (cu_op.seq_run || op_rt.seq_run) {
            cu_op.seq_was_prog = 1u;
            cu_op_seq_stop();
        }
        cu_prog_set(0);
        cs.prog_off = 0;
        cu_post_kbd();
        cu_op_msg2("KBD \267 ", OP_KBD_NAME[cs.kbd_full ? 1u : 0u], CR_COL_GREEN);
    } else if (cs.kbd_full) {
        cu_op_kbd_set(0u);
    } else {
        cu_op_kbd_set(cs.key_on ? 0u : 2u);
    }
}
static int cu_op_home_tap(void)
{
    cu_op_init();
    cu_op_punch_release_all();
    cu_op.kmode = OP_KMODE_SCULPT;
    cu_op.hit = 180;
    cu_hot.until = 0;
    return 1;
}

/* Direct zero-combo Synth Engine Switcher on PRESETS knob inside LAB World! */
static void cu_op_eng_step(int32_t s)
{
    uint32_t neng = 0, cur, nxt, e, pos, n;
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
    cu_op_msg2("ENG \267 ", ENGINES[e % NENGINES]->name, CR_COL_BLUE);
}

static void cu_op_knob(uint32_t knob, int32_t s)
{
    int32_t step, nv;
    cu_op_init();
    knob &= 3u;
    cu_op.focus = (uint8_t)knob;
    cu_op.focus_until = cu_now() + 600u;

    if (cs.view == V_PLAY && cu_op.kmode == OP_KMODE_ENV) {
        step = kn.snap ? (s > 0 ? 10 : -10) : s * 3;
        nv = cu_op_clamp((int32_t)cu_op_env_get(knob) + step, 0, 100);
        cu_op_env_set(knob, nv);
        cu_op.env_shape = 0;
        cu_op.hit = 140;
        cu_hot_set(CU_HOT_OP1, knob);
        return;
    }

    if (cs.view == V_PLAY && cu_op.kmode == OP_KMODE_FX) {
        if (!cu_op.fx_eng)
            cu_op_fx_select(OP_FX_CWO, 1, 0);
        cu_op.fx_on = 1;
        step = kn.snap ? (s > 0 ? 10 : -10) : s * 3;
        if (cu_op.fx_eng == OP_FX_NITRO && knob == 3u)
            step = s > 0 ? 34 : -34;
        nv = cu_op_clamp((int32_t)cu_op.fx_p[knob] + step, 0, 100);
        cu_op.fx_p[knob] = (uint8_t)nv;
        cu_op_sync_dsp();
        cu_op_cc_out(21u + knob, (uint32_t)((nv * 127 + 50) / 100));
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
        static const uint8_t LMAX[4] = {8, 100, 4, 6};
        if (knob == OP_L_DEPTH) {
            step = kn.snap ? (s > 0 ? 10 : -10) : s * 4;
            nv = cu_op_clamp((int32_t)cu_op.lfo[OP_L_DEPTH] + step, 0, 100);
        } else {
            nv = cu_op_clamp((int32_t)cu_op.lfo[knob] + (s > 0 ? 1 : -1), 0, (int32_t)LMAX[knob]);
        }
        cu_op.lfo[knob] = (uint8_t)nv;
        if (knob == OP_L_RATE && nv)
            cu_op.lfo_saved_rate = (uint8_t)nv;
        if (!cu_op.lfo[OP_L_RATE] || (knob == OP_L_DEST && nv != 6)) {
            uint32_t k;
            if (!cu_op.lfo[OP_L_RATE])
                cu_op.lfo_cur = 0;
            for (k = 0; k < OP_M_N; k++)
                cu_op_apply(k);
#if CR_OP_DSP
            op_dsp.fx_p[0] = cu_op.fx_p[0];
#endif
        }
        cu_hot_set(CU_HOT_OP1, knob);
        return;
    }

    if (cs.view == V_PLAY && cu_op.kmode == OP_KMODE_LAB) {
        if (knob == 0u) {
            if (cu_shift()) cu_op_vstyle_step(s);
            else cu_op_kbd_set((cu_op_kbd_mode() + (s > 0 ? 1u : 3u)) & 3u);
        } else if (knob == 1u) {
            if (cu_shift()) cu_op_scale_step(s);
            else cu_op_tonic_step(s);
        } else if (knob == 2u) {
            cu_op.seq_genre = (uint8_t)(((int32_t)cu_op.seq_genre + (s > 0 ? 1 : -1) + (int32_t)OP_NGENRES) % (int32_t)OP_NGENRES);
            cu_op_chord_dice(0);
            cu_op_kbd_set(3u);
        } else {
            if (s > 0) {
                if (cu_shift()) cu_op_dice();
                else {
                    cu_op_chord_dice(0);
                    cu_op_kbd_set(3u);
                }
            } else if (cu_op.undo_ok) {
                cu_op_dice_undo();
            } else {
                cu_op_spark();
            }
        }
        cu_hot_set(CU_HOT_OP1, knob);
        return;
    }

    if (cs.view == V_PLAY && cu_op.kmode == OP_KMODE_PLAY) {
        if (knob == 0u) {
            if (cu_shift()) cr_post(CRE_VOICING, 0, 0, s);
            else cu_op_vstyle_step(s);
        } else if (knob == 1u) {
            if (cu_shift()) {
                int32_t cur = cs.perform_on ? (int32_t)(cs.perf_sel % 7u) + 1 : 0;
                nv = cu_op_clamp(cur + (s > 0 ? 1 : -1), 0, 7);
                if (nv == 0) {
                    if (cs.perform_on) cu_perf_toggle();
                } else {
                    cu_perf_pick((uint32_t)(nv - 1));
                    if (!cs.perform_on) cu_perf_toggle();
                }
            } else {
                uint32_t pm = cu_perf_mode(0);
                int32_t pp = CU_PERF_MAIN[pm];
                if (!cs.perform_on) {
                    if (s > 0) {
                        cu_perf_pick(0);
                        cu_perf_toggle();
                    }
                } else if (s < 0 && pm == CR_PM_STRUM && cu_pf_par(0)[pm][pp] <= CU_PAR[pp].min) {
                    cu_perf_toggle();
                } else if (pp >= 0) {
                    cu_param_turn(0, pm, pp, s, 0);
                }
            }
        } else if (knob == 2u) {
            int32_t hv = cu_op_clamp((int32_t)cu_op.humanize + s * 6, 0, 127);
            int32_t pct = (hv * 100 + 63) / 127;
            cu_op.humanize = (uint8_t)hv;
            cr_post(CRE_HUMANIZE, 0, 0, pct);
            cu_op_cc_out(8u, (uint32_t)hv);
        } else {
            cu_op.seq_groove = (uint8_t)(((int32_t)cu_op.seq_groove + (s > 0 ? 1 : -1) + (int32_t)OP_SEQ_NGRV) % (int32_t)OP_SEQ_NGRV);
            cu_op_rt_sync_seq(0);
            cu_op_msg2("GRV \267 ", OP_STR(OP_SEQ_GRV, cu_op.seq_groove), CR_COL_GREEN);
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
        cu_popup_num(nv, 0, "%", OP_STR(OP_MAC_NAME, knob),
                     cr_res_ok ? OP_MAC_COL[knob] : CR_COL_WHITE, 0, 100, 10);
    }
}

static __attribute__((noinline)) void cu_op_punch_apply(void)
{
    uint32_t m = cu_op.punch_held;
    if (!m) {
        cu_op.p[OP_P_STUT] = cu_op.punch_sav_stut;
        cu_op.p[OP_P_BRAKE] = cu_op.punch_sav_brk;
        cu_op.p[OP_P_FREEZE] = cu_op.punch_sav_frz;
        xfp[XP_RDECAY] = cu_op.punch_sav_rdec;
        cu_send_set(0, P_REV, cu_op.punch_sav_rev);
        cu_op_sync_dsp();
        return;
    }
    cu_op.p[OP_P_STUT] = (m & 1u) ? OP_ST_8 : (m & 2u) ? OP_ST_16 : (m & 8u) ? OP_ST_HALF
                       : (m & 16u) ? OP_ST_REV : (m & 32u) ? OP_ST_OCT : cu_op.punch_sav_stut;
    cu_op.p[OP_P_BRAKE] = (m & 4u) ? 100u : cu_op.punch_sav_brk;
    if (m & 64u) {
        cu_op.p[OP_P_FREEZE] = 100u;
        xfp[XP_RDECAY] = 127;
        if (trk[0].p[P_REV] < 88) cu_send_set(0, P_REV, 88);
        if (!cs.fx_on) { cs.fx_on = 1; cu_fx_apply(); }
    } else {
        cu_op.p[OP_P_FREEZE] = cu_op.punch_sav_frz;
        xfp[XP_RDECAY] = cu_op.punch_sav_rdec;
        cu_send_set(0, P_REV, cu_op.punch_sav_rev);
    }
    cu_op_sync_dsp();
}

static __attribute__((noinline)) void cu_op_punch_release_all(void)
{
    if (!cu_op.punch_held) return;
    cu_op.punch_held = 0;
    cu_op_punch_apply();
}

static __attribute__((noinline)) int cu_op_punch_key(uint32_t k, int down)
{
    uint32_t bit = 1u << k;
    if (k >= 7u) return 0;
    if (!down) {
        if (!(cu_op.punch_held & bit)) return 0;
        cu_op.punch_held &= (uint8_t)~bit;
        cu_op_punch_apply();
        return 1;
    }
    if (cs.view != V_PLAY || cu_layer() || cu.page || cu.opt_open || cu_op.kmode != OP_KMODE_PUNCH)
        return 0;
    if (!cu_op.punch_held) {
        cu_op.punch_sav_stut = cu_op.p[OP_P_STUT];
        cu_op.punch_sav_brk = cu_op.p[OP_P_BRAKE];
        cu_op.punch_sav_frz = cu_op.p[OP_P_FREEZE];
        cu_op.punch_sav_rev = trk[0].p[P_REV];
        cu_op.punch_sav_rdec = xfp[XP_RDECAY];
    }
    cu_op.punch_held |= (uint8_t)bit;
    cu_op.hit = 180;
    cu_op_punch_apply();
    return 1;
}

static void cu_op_toggle_sculpt(void)
{
    cu_op_init();
    if (cs.view == V_PLAY) {
        cu_op_punch_release_all();
        cu_op.kmode = cu_op.kmode == OP_KMODE_LAB ? OP_KMODE_SCULPT : OP_KMODE_LAB;
        cu_message(cu_op.kmode == OP_KMODE_LAB ? "DICE" : "JAM",
                   cu_op.kmode == OP_KMODE_LAB ? CR_COL_ORANGE : CR_COL_BLUE);
    } else {
        cu_op.sculpt_on ^= 1u;
        cu_message(cu_op.sculpt_on ? "Sculpt: On" : "Sculpt: Play",
                   cu_op.sculpt_on ? CR_COL_GREEN : CR_COL_BLUE);
    }
}

/* OPT + PLAY: instant toggle into/out of 4 · TAPE (with Momentary Punch-In Pads F3..B3) */
static void cu_op_toggle_punch(void)
{
    cu_op_init();
    if (cs.view != V_PLAY) {
        cu_op.prev_view = cs.view;
        cs.view = V_PLAY;
        cu_op.kmode = OP_KMODE_PUNCH;
    } else {
        cu_op_punch_release_all();
        cu_op.kmode = cu_op.kmode == OP_KMODE_PUNCH ? OP_KMODE_SCULPT : OP_KMODE_PUNCH;
    }
    cu_op.hit = 180;
}

static void cu_op_toggle_view(void)
{
    cu_op_init();
    cu_op_punch_release_all();
    if (cs.view == V_PLAY) {
        cs.view = cu_op.prev_view < V_PLAY ? cu_op.prev_view : V_CHORD;
        cu_message(cu_vname(cs.view), CR_COL_WHITE);
    } else {
        cu_op.prev_view = cs.view;
        cs.view = V_PLAY;
        if (cu_op.kmode == OP_KMODE_PLAY)
            cu_op.kmode = OP_KMODE_SCULPT;
        cu_message("TinyOS Cockpit", CR_COL_ORANGE);
    }
}

static void cu_op_toy_next(void)
{
    cu_op_init();
    cu_op.toy ^= 1u;
    cu_op.hit = 180;
}
static int cu_op_is_play(void)
{
    cu_op_init();
    return cu_op.kmode == OP_KMODE_PLAY;
}
static int cu_op_punch_mask(void)
{
    cu_op_init();
    return (cs.view == V_PLAY && cu_op.kmode == OP_KMODE_PUNCH) ? (int)(cu_op.punch_held | 0x80u) : 0;
}

/* Session Flash Persistence inside cr_session_t.rsv_end[12] (v5 byte-packed, v4 0xA1 compat) */
static void cu_op_sess_save(uint8_t out[12])
{
    cu_op_init();
    out[0] = OP_SESS_MAGIC_V5;
    out[1] = (uint8_t)((cu_op.toy & 7u) | ((cu_op.kmode % OP_KMODE_N) << 3) | ((cu_op.scene & 3u) << 6));
    out[2] = (uint8_t)((cu_op.m[0] & 0x7Fu) | (cu_op.sculpt_on ? 0x80u : 0u));
    out[3] = (uint8_t)((cu_op.m[1] & 0x7Fu) | (cu_op.fx_on ? 0x80u : 0u));
    out[4] = (uint8_t)((cu_op.m[2] & 0x7Fu) | ((cu_op.fx_eng & 1u) << 7));
    out[5] = (uint8_t)((cu_op.m[3] & 0x7Fu) | (((cu_op.fx_eng >> 1) & 1u) << 7));
    out[6] = (uint8_t)((cu_op.lfo[0] & 0x0Fu) | ((cu_op.lfo[2] & 7u) << 4) | (((cu_op.fx_eng >> 2) & 1u) << 7));
    out[7] = (uint8_t)((cu_op.lfo[1] & 0x7Fu) | (((cu_op.fx_eng >> 3) & 1u) << 7));
    out[8] = (uint8_t)((((cu_op.fx_p[0] * 15u + 50u) / 100u) & 15u) |
                       ((((cu_op.fx_p[1] * 15u + 50u) / 100u) & 15u) << 4));
    out[9] = (uint8_t)((((cu_op.fx_p[2] * 15u + 50u) / 100u) & 15u) |
                       ((((cu_op.fx_p[3] * 15u + 50u) / 100u) & 15u) << 4));
    out[10] = (uint8_t)((cu_op.lfo[3] & 7u) | ((((cu_op.p[OP_P_CRUSH] * 31u + 50u) / 100u) & 31u) << 3));
    out[11] = cu_op.p[OP_P_FREEZE];
}

static void cu_op_sess_load(const uint8_t in[12])
{
    uint32_t k, fxe;
    cu_op_init();
    if (in[0] == OP_SESS_MAGIC_V5) {
        cu_op.toy = (uint8_t)(in[1] & 7u);
        cu_op.kmode = (uint8_t)((in[1] >> 3) & 7u);
        if (cu_op.kmode >= OP_KMODE_N) cu_op.kmode = 0u;
        cu_op.scene = (uint8_t)((in[1] >> 6) & 3u);
        cu_op.sculpt_on = (uint8_t)((in[2] >> 7) & 1u);
        for (k = 0; k < 4u; k++) {
            uint8_t mv = in[2u + k] & 0x7Fu;
            cu_op.m[k] = mv <= 100u ? mv : 50u;
        }
        cu_op.lfo[0] = (uint8_t)(in[6] & 0x0Fu);
        cu_op.lfo[1] = (uint8_t)(in[7] & 0x7Fu);
        cu_op.lfo[2] = (uint8_t)((in[6] >> 4) & 7u);
        cu_op.lfo[3] = (uint8_t)(in[10] & 7u);
        if (cu_op.lfo[0] > 8u) cu_op.lfo[0] = 0;
        if (cu_op.lfo[1] > 100u) cu_op.lfo[1] = 40;
        if (cu_op.lfo[2] > 4u) cu_op.lfo[2] = 1;
        if (cu_op.lfo[3] > 6u) cu_op.lfo[3] = 4;
        if (cu_op.lfo[0]) cu_op.lfo_saved_rate = cu_op.lfo[0];
        fxe = ((in[4] >> 7) & 1u) | (((in[5] >> 7) & 1u) << 1) |
              (((in[6] >> 7) & 1u) << 2) | (((in[7] >> 7) & 1u) << 3);
        cu_op_fx_select(fxe % OP_FX_N, 0, 1);
        cu_op.fx_on = (uint8_t)(cu_op.fx_eng ? ((in[3] >> 7) & 1u) : 0u);
        cu_op.fx_p[0] = (uint8_t)(((in[8] & 15u) * 100u + 7u) / 15u);
        cu_op.fx_p[1] = (uint8_t)(((in[8] >> 4) * 100u + 7u) / 15u);
        cu_op.fx_p[2] = (uint8_t)(((in[9] & 15u) * 100u + 7u) / 15u);
        cu_op.fx_p[3] = (uint8_t)(((in[9] >> 4) * 100u + 7u) / 15u);
        cu_op.p[OP_P_STUT] = 0;
        cu_op.p[OP_P_BRAKE] = 0;
        cu_op.p[OP_P_CRUSH] = (uint8_t)(((in[10] >> 3) * 100u + 15u) / 31u);
        cu_op.p[OP_P_FREEZE] = in[11] <= 100u ? in[11] : 0u;
    } else if (in[0] == OP_SESS_MAGIC) {
        cu_op.toy = (uint8_t)(in[1] & 7u);
        cu_op.kmode = (uint8_t)(((in[1] >> 3) & 3u) | ((in[10] & 0x80u) ? 4u : 0u));
        if (cu_op.kmode >= OP_KMODE_N) cu_op.kmode = 0u;
        cu_op.scene = (uint8_t)((in[1] >> 5) & 3u);
        cu_op.sculpt_on = (uint8_t)((in[1] >> 7) & 1u);
        for (k = 0; k < 4u; k++) {
            uint8_t mv = in[2u + k] & 0x7Fu;
            cu_op.m[k] = mv <= 100u ? mv : 50u;
            cu_op.lfo[k] = in[6u + k];
        }
        fxe = ((in[2] >> 7) & 1u) | (((in[3] >> 7) & 1u) << 1) | (((in[4] >> 7) & 1u) << 2);
        cu_op_fx_select(fxe % OP_FX_N, 1, 1);
        cu_op.fx_on = (uint8_t)((in[5] >> 7) & 1u);
        if (!cu_op.fx_eng) cu_op.fx_on = 0;
        if (cu_op.lfo[0] > 8u) cu_op.lfo[0] = 0;
        if (cu_op.lfo[1] > 100u) cu_op.lfo[1] = 40;
        if (cu_op.lfo[2] > 4u) cu_op.lfo[2] = 1;
        if (cu_op.lfo[3] > 6u) cu_op.lfo[3] = 4;
        cu_op.p[OP_P_STUT] = 0;
        cu_op.p[OP_P_BRAKE] = 0;
        cu_op.p[OP_P_CRUSH] = (in[10] & 0x7Fu) <= 100u ? (uint8_t)(in[10] & 0x7Fu) : 0u;
        cu_op.p[OP_P_FREEZE] = in[11] <= 100u ? in[11] : 0u;
    } else {
        cs.view = V_PLAY;
        return;
    }
    for (k = 0; k < OP_M_N; k++)
        cu_op_apply(k);
    cu_op_sync_dsp();
}

/* Poll incoming conflict-free MPC Q-Link MIDI CCs (3/8/9/12..15/20..24/78/95..97/114..119) */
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
        } else if (cc == 20u) {
            uint32_t ne = (v * (uint32_t)OP_FX_N) >> 7;
            if (ne != cu_op.fx_eng)
                cu_op_fx_select(ne, 1, 0);
        } else if (cc >= 21u && cc <= 24u) {
            uint32_t k = cc - 21u;
            if (!cu_op.fx_eng) cu_op_fx_select(OP_FX_CWO, 1, 0);
            cu_op.fx_on = 1;
            cu_op.fx_p[k] = (uint8_t)((v * 100u + 63u) / 127u);
            cu_op_sync_dsp();
            if (cs.view == V_PLAY) cu_hot_set(CU_HOT_OP1, k);
        } else if (cc == 3u) {
            uint32_t np = (v * (uint32_t)OP_NPRESETS) >> 7;
            if (np != cu_op.vibe)
                cu_op_preset_load(np, 1, 0);
        } else if (cc == 8u) {
            cu_op.humanize = v;
            cr_post(CRE_HUMANIZE, 0, 0, (int32_t)((v * 100u + 63u) / 127u));
        } else if (cc == 78u) {
            cu_op.voicing_style = (uint8_t)(v >> 5);
            cr_post(CRE_VSTYLE, 0, 0, (int32_t)cu_op.voicing_style);
        } else if (cc == 95u) {
            cu_op_seq_toggle();
        } else if (cc == 96u) {
            cu_op_chord_dice(1);
            cu_op_rt_sync_seq(0);
        } else if (cc == 97u) {
            cu_op_fx_toggle();
        } else if (cc == 114u) {
            cu_op.p[OP_P_STUT] = (uint8_t)((v * (uint32_t)OP_ST_N) >> 7);
            cu_op_sync_dsp();
        } else if (cc >= 115u && cc <= 117u) {
            uint32_t k = cc - 114u;
            cu_op.p[k] = (uint8_t)((v * 100u + 63u) / 127u);
            cu_op_sync_dsp();
            if (k == OP_P_FREEZE)
                cu_op_apply_space_val((int32_t)cu_op.eff[OP_M_SPACE]);
        } else if (cc == 9u) {
            uint32_t ns = v >> 5;
            if (ns != cu_op.scene)
                cu_op_scene_load(ns);
        } else if (cc == 118u) {
            cu_op_spark();
        } else if (cc == 119u) {
            cu_op_dice();
        }
    }
}

/* Apply ISR-clocked OP-1 Element LFO (runs every frame in cu_midi_poll, NEVER freezes off-screen!) */
static void cu_op_lfo_sync_ui(void)
{
    uint32_t r = cu_op.lfo[OP_L_RATE], dep = cu_op.lfo[OP_L_DEPTH], dst = cu_op.lfo[OP_L_DEST];
    int8_t w = op_rt.lfo_cur;
    int32_t ofs, d[4] = {0, 0, 0, 0};
    uint32_t k, mask = 0;
    cu_op.lfo_ph = (uint16_t)(op_rt.lfo_ph24 >> 8);
    cu_op.lfo_cur = w;
    if (!r || !dep || dst == 6u || w == cu_op.lfo_last_applied) {
#if CR_OP_DSP
        if ((!r || !dep || dst == 6u) && !cu_op.at_smooth && !cu_op.morph_rem)
            op_dsp.morph_mod = 0;
#endif
        return;
    }
    cu_op.lfo_last_applied = w;
    ofs = ((int32_t)w * (int32_t)dep * 44) >> 14;
    if (dst < 4u) {
        d[dst] = ofs;
        mask = 1u << dst;
    } else if (dst == 4u) {
        d[0] = ofs;
        d[1] = -(ofs >> 1);
        mask = 3u;
    } else {
        d[0] = ofs;
        d[1] = (ofs * 3) >> 2;
        d[2] = ofs >> 2;
        d[3] = -(ofs >> 2);
        mask = 15u;
    }
    for (k = 0; k < 4u; k++)
        if (mask & (1u << k))
            cu_op_apply_val_ex(k, (int32_t)cu_op.m[k] + d[k], 1);
}

/* Additive Aftertouch bloom only (LFO itself now runs deterministically in audio ISR!) */
static void cu_op_lfo_tick(uint32_t dt, int at_changed)
{
    (void)dt;
    if (!at_changed)
        return;
    {
        int32_t at_tone = (int32_t)(cu_op.at_smooth * 24u / 127u);
        int32_t at_morph = (int32_t)(cu_op.at_smooth * 18u / 127u);
        cu_op_apply_val_ex(0u, (int32_t)cu_op.m[0] + at_tone, 1);
        cu_op_apply_val_ex(1u, (int32_t)cu_op.m[1] + at_morph, 1);
    }
}

static void cu_op_tick(uint32_t now)
{
    const cr_snap_t *sn = &cr_snap;
    uint32_t dt, i, w = scope_w, csig, tspd = 255u;
    uint8_t prev_at;
    int32_t peak = 0;
    cu_op_init();
    dt = cu_op.last_ms ? now - cu_op.last_ms : 16u;
    if (dt > 80u)
        dt = 80u;
    cu_op.last_ms = now;
#if CR_OP_DSP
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
            cu_op_apply_val_ex(k, (int32_t)cu_op.m[k], cu_op.morph_rem > 0u);
        }
    }

    prev_at = cu_op.at_smooth;
    if (cs.touch && cs.view == V_PLAY) {
        uint32_t target_at = sn->ci.sounding ? cu.last_at : 0u;
        cu_op.at_smooth = (uint8_t)((prev_at * 3u + target_at) >> 2);
    } else {
        cu_op.at_smooth = 0;
    }

    cu_op_lfo_tick(dt, cu_op.at_smooth != prev_at);
    cu_op_seq_tick(dt);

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
    if (ci->sounding && (ci->nheld || ci->nnotes)) {
        uint32_t nn = ci->nheld ? ci->nheld : ci->nnotes;
        const uint8_t *nt = ci->nheld ? ci->held : ci->notes;
        uint32_t mask = 0, i;
        int32_t base = 53 + 12 * cu.octave;
        for (i = 0; i < nn && i < CR_NOTES_MAX; i++) {
            int32_t dk = (int32_t)nt[i] - base;
            while (dk >= 27) dk -= 12;
            while (dk < 0) dk += 12;
            mask |= 1u << (uint32_t)dk;
        }
        cu_op.last_lit = mask;
        cu_op.last_root_k = (uint8_t)(ci->root_pc % 12u);
        cu_name(&cu_op.last_name, ci);
    }
    if (ci->sounding) cu_name(&s->name, ci);
    else if (cu_op.last_name.root[0]) s->name = cu_op.last_name;
    s->lit = cu_op.last_lit;
    cu_notes(s, ci);
    s->pos = (int8_t)(sn->perform_on && sn->perf_step && sn->perf_pos >= 0 && sn->perf_pos < (int)s->n_notes
                          ? sn->perf_pos
                          : -1);
    cu_scope(s);

    /* Cockpit Header: Engine in s->title, Preset in s->sub, Clock/Alert in s->right */
    cu_cpy(s->title, ENGINES[trk[CR_PART_CHORD].eng_req % NENGINES]->name, sizeof s->title);
    {
        uint32_t beat_lit = (cr_mclk.beat96 < 20u) ? 1u : 0u;
        s->beat_pulse = (uint8_t)(beat_lit | (cr_mclk.ext_on ? 2u : 0u));
        s->beat_flash = 0;
        if (cr_safe) {
            cu_cpy(s->right, "SAFE", sizeof s->right);
            s->right_col = CR_COL_RED;
            s->beat_flash = 1;
        } else if (sn->lcap == CRL_CAP_REC || sn->lcap == CRL_CAP_OD) {
            cu_cpy(s->right, "REC", sizeof s->right);
            s->right_col = CR_COL_RED;
            s->beat_flash = 1;
        } else if (cu.octave) {
            cu_int(s->right, cu.octave, 1, sizeof s->right);
            cu_cat(s->right, "o", sizeof s->right);
            s->right_col = CR_COL_ORANGE;
            s->beat_flash = 1;
        } else {
            uint32_t dbpm = cr_mclk.disp_bpm ? cr_mclk.disp_bpm : (cs.bpm ? cs.bpm : 120u);
            cu_int(s->right, (int32_t)dbpm, 0, sizeof s->right);
            cu_cat(s->right, cr_mclk.ext_on ? " EXT" : " INT", sizeof s->right);
            s->right_col = cr_mclk.ext_on ? CR_COL_GREEN : CR_COL_MID;
        }
    }
    if (cr_res_ok)
        cu_cpy(s->sub, OP_PRESETS[cu_op.vibe % OP_NPRESETS].name, sizeof s->sub);
    if (cs.prog_on) {
        char pnm[CRPG_NAME + 1];
        crp_name(cs.prog_sel, pnm);
        cu_cpy(s->label, "P:", sizeof s->label);
        cu_cat(s->label, pnm[0] ? pnm : "PROG", sizeof s->label);
    } else if (cs.kbd_full) {
        cu_cpy(s->label, "FULL", sizeof s->label);
    } else if (cs.key_on) {
        cu_cpy(s->label, CU_NOTE[cs.tonic % 12u], sizeof s->label);
        cu_cat(s->label, " ", sizeof s->label);
        cu_cat(s->label, cr_scale_name(cs.scale), sizeof s->label);
    } else {
        cu_cpy(s->label, "CHORDS", sizeof s->label);
    }
    /* Pack live ChoralRoot Looper 4-Track Tape telemetry (0 extra struct bytes!) */
    s->lm_ed = sn->lstate;
    s->lm_bar = sn->lcap;
    s->lm_nlane = sn->lnlayers;
    s->lm_steps = (uint8_t)(sn->lring > 255u ? 255u : sn->lring);
    s->lm_bars = (uint8_t)(sn->lbar > 99u ? 99u : sn->lbar);
    s->lm_beats = (uint8_t)(sn->lbeat > 9u ? 9u : sn->lbeat);

    /* Pack visualizer, 5-World Mode, Tape-Head FX, LFO & Stereo VU telemetry (0 extra struct bytes!) */
    s->wv[0] = cu_op.last_root_k;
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
    s->wv[11] = (uint8_t)((cu_op.blink & 0xFEu) | (s->beat_pulse & 1u));
    s->wv[12] = (uint8_t)((ci->sounding ? 1u : 0u) | (cu_op.seq_run ? 0x02u : 0u) | (cu_op.seq_cap ? 0x04u : 0u) |
                          (cu_op.undo_ok ? 0x10u : 0u) | (cu.clock ? 0x20u : 0u) |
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
    if (cu_op.kmode == OP_KMODE_SCULPT) {
        uint32_t km_kbd = cu_op_kbd_mode();
        int32_t tot_tr = cs.prog_on ? ((int32_t)cs.transpose + (int32_t)cs.prog_tr) : (int32_t)cs.transpose;
        s->rt_from[0] = (uint8_t)((cu_op.voicing_style & 3u) | (km_kbd << 2));
        s->rt_from[1] = (uint8_t)(cu_op.fx_on ? cu_op.fx_eng : 0u);
        s->rt_from[2] = (uint8_t)cu_op_clamp(tot_tr + 64, 0, 127);
        s->rt_from[3] = ci->sounding ? 1u : 0u;
    } else if (cu_op.kmode == OP_KMODE_ENV) {
        s->rt_from[0] = cu_op.env_shape;
        s->rt_from[1] = cu_op_glide_get();
        s->rt_from[2] = cu_op.env_ph;
        s->rt_from[3] = cu_op.focus;
    } else if (cu_op.kmode == OP_KMODE_FX) {
        s->rt_from[0] = cu_op.fx_eng;
        s->rt_from[1] = cu_op.fx_on;
#if CR_OP_DSP
        s->rt_from[2] = op_dsp.fx_meter;
#else
        s->rt_from[2] = 0;
#endif
        s->rt_from[3] = cu_op.focus;
    } else if (cu_op.kmode == OP_KMODE_PUNCH) {
        s->rt_from[0] = cu_op.punch_held;
        s->rt_from[1] = cu_op.p[OP_P_STUT];
        s->rt_from[2] = cu_op.p[OP_P_BRAKE];
        s->rt_from[3] = cu_op.p[OP_P_FREEZE];
    } else if (cu_op.kmode == OP_KMODE_PLAY) {
        uint32_t pm = cu_perf_mode(0);
        int32_t pp = CU_PERF_MAIN[pm];
        uint32_t spct = 0u;
        if (cs.perform_on && pp >= 0) {
            int32_t v = cu_pf_par(0)[pm][pp];
            int32_t span = CU_PAR[pp].max - CU_PAR[pp].min;
            spct = span > 0 ? (uint32_t)(v - CU_PAR[pp].min) * 100u / (uint32_t)span : 50u;
        }
        s->rt_from[0] = cu_op.voicing_style;
        s->rt_from[1] = (uint8_t)spct;
        s->rt_from[2] = (uint8_t)(((uint32_t)cu_op.humanize * 100u + 63u) / 127u);
        s->rt_from[3] = (uint8_t)((cu_op.seq_groove & 7u) | (cu_op.seq_run ? 0x10u : 0u) | (cu_op.seq_cap ? 0x20u : 0u));
        s->lm_beats = cu_op.seq_pos & 7u;
    } else if (cu_op.kmode == OP_KMODE_LAB) {
        s->rt_from[0] = cu_op.seq_genre;
        s->rt_from[1] = cu_op.voicing_style;
        s->rt_from[2] = (uint8_t)cu_op_kbd_mode();
        s->rt_from[3] = cu_op.undo_ok;
    } else {
        s->rt_from[0] = cu_op.lfo[OP_L_SHAPE];
        s->rt_from[1] = cu_op.lfo[OP_L_DEPTH];
        s->rt_from[2] = cu_op.lfo[OP_L_DEST];
        s->rt_from[3] = cu_op.lfo[OP_L_RATE];
    }
    s->lm_pos = cu_op.lfo_ph;
    if ((int32_t)(cu_op.focus_until - now) > 0) {
        s->hot_r = 1;
        s->hot_c = cu_op.focus & 3u;
    }

    /* Bottom 4 color-coded OP-1 knob cells */
    s->n_rows = 1;
    if (cu_op.kmode == OP_KMODE_SCULPT) {
        static const uint8_t GLYPHS[4] = {CR_G_KNOB, CR_G_MORPH, CR_G_CLIP, CR_G_ROOM};
        for (k = 0; k < 4u; k++) {
            cr_cell_t *c = &s->cell[0][k];
            c->flags = CR_CF_ON | CR_CF_PCT;
            c->glyph = GLYPHS[k];
            c->pct = s->wv[5u + k];
            cu_cpy(c->label, OP_STR(OP_MAC_NAME, k), sizeof c->label);
            cu_op_pct_text(c->value, sizeof c->value, cu_op.eff[k]);
        }
    } else if (cu_op.kmode == OP_KMODE_ENV) {
        static const uint8_t EGLYPHS[4] = {CR_G_ARROW, CR_G_BAR, CR_G_BAR, CR_G_TAIL};
        for (k = 0; k < 4u; k++) {
            cr_cell_t *c = &s->cell[0][k];
            uint32_t ev = cu_op_env_get(k);
            c->flags = CR_CF_ON | CR_CF_PCT;
            c->glyph = EGLYPHS[k];
            c->pct = (uint8_t)(ev * 255u / 100u);
            cu_cpy(c->label, OP_STR(OP_ENV_NAME, k), sizeof c->label);
            cu_op_pct_text(c->value, sizeof c->value, ev);
        }
    } else if (cu_op.kmode == OP_KMODE_FX) {
        static const uint8_t FXGLYPHS[4] = {CR_G_KNOB, CR_G_WAVE, CR_G_LFO, CR_G_MIX};
        uint32_t fi = cu_op.fx_eng ? ((cu_op.fx_eng - 1u) % 8u) : 0u;
        for (k = 0; k < 4u; k++) {
            cr_cell_t *c = &s->cell[0][k];
            uint32_t fv = cu_op.fx_p[k];
            c->flags = CR_CF_ON | CR_CF_PCT;
            c->glyph = FXGLYPHS[k];
            c->pct = (uint8_t)(fv * 255u / 100u);
            cu_cpy(c->label, OP_STR(OP_FX_KNOB[fi], k), sizeof c->label);
            if (cu_op.fx_eng == OP_FX_NITRO && k == 3u) {
                uint32_t nt = fv < 34u ? 0u : fv < 67u ? 1u : fv < 86u ? 2u : 3u;
                c->pct = (uint8_t)(nt * 85u);
                cu_cpy(c->value, OP_STR(OP_NITRO_TYPE, nt), sizeof c->value);
            } else if (cu_op.fx_eng == OP_FX_NITRO && k == 2u) {
                cu_int(c->value, (int32_t)fv - 50, 1, sizeof c->value);
            } else {
                cu_op_pct_text(c->value, sizeof c->value, fv);
            }
        }
    } else if (cu_op.kmode == OP_KMODE_PUNCH) {
        static const uint8_t PGLYPHS[4] = {CR_G_STEPS, CR_G_TAIL, CR_G_NOISE, CR_G_MOON};
        for (k = 0; k < 4u; k++) {
            cr_cell_t *c = &s->cell[0][k];
            c->flags = CR_CF_ON | CR_CF_PCT;
            c->glyph = PGLYPHS[k];
            cu_cpy(c->label, OP_STR(OP_PUNCH_NAME, k), sizeof c->label);
            if (k == OP_P_STUT) {
                c->pct = (uint8_t)((uint32_t)cu_op.p[0] * 23u);
                cu_cpy(c->value, OP_STR(OP_STUT_TXT, cu_op.p[0] >= OP_ST_N ? OP_ST_N - 1u : cu_op.p[0]), sizeof c->value);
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
    } else if (cu_op.kmode == OP_KMODE_MOTION) {
        static const uint8_t LGLYPHS[4] = {CR_G_SYNC, CR_G_LFO, CR_G_WAVE, CR_G_ARROW};
        for (k = 0; k < 4u; k++) {
            cr_cell_t *c = &s->cell[0][k];
            c->flags = CR_CF_ON | CR_CF_PCT;
            c->glyph = LGLYPHS[k];
            cu_cpy(c->label, OP_STR(OP_LFO_NAME, k), sizeof c->label);
            if (k == OP_L_RATE) {
                c->pct = (uint8_t)((uint32_t)cu_op.lfo[0] * 31u);
                cu_cpy(c->value, OP_STR(OP_LRATE_TXT, cu_op.lfo[0] > 8u ? 8u : cu_op.lfo[0]), sizeof c->value);
            } else if (k == OP_L_DEPTH) {
                c->pct = (uint8_t)((uint32_t)cu_op.lfo[1] * 255u / 100u);
                c->pct2 = c->pct;
                cu_op_pct_text(c->value, sizeof c->value, cu_op.lfo[1]);
            } else if (k == OP_L_SHAPE) {
                c->pct = (uint8_t)((uint32_t)cu_op.lfo[2] * 63u);
                cu_cpy(c->value, OP_STR(OP_LSHAPE_TXT, cu_op.lfo[2] > 4u ? 4u : cu_op.lfo[2]), sizeof c->value);
            } else {
                c->pct = (uint8_t)((uint32_t)cu_op.lfo[3] * 42u);
                cu_cpy(c->value, OP_STR(OP_LDEST_TXT, cu_op.lfo[3] > 6u ? 6u : cu_op.lfo[3]), sizeof c->value);
            }
        }
    } else if (cu_op.kmode == OP_KMODE_LAB) {
        uint32_t km_kbd = cu_op_kbd_mode();
        for (k = 0; k < 4u; k++) {
            cr_cell_t *c = &s->cell[0][k];
            c->flags = CR_CF_ON | CR_CF_PCT;
            cu_cpy(c->label, OP_STR(OP_DICE_NAME, k), sizeof c->label);
            if (k == 0u) {
                c->pct = (uint8_t)(km_kbd * 85u);
                cu_cpy(c->value, OP_KBD_NAME[km_kbd], sizeof c->value);
            } else if (k == 1u) {
                c->pct = cs.key_on ? (uint8_t)((cs.tonic % 12u) * 23u) : 0u;
                cu_cpy(c->value, cs.key_on ? CU_NOTE[cs.tonic % 12u] : "FREE", sizeof c->value);
            } else if (k == 2u) {
                c->pct = (uint8_t)((cu_op.seq_genre % OP_NGENRES) * 36u);
                cu_cpy(c->value, cr_res_ok ? OP_GENRES[cu_op.seq_genre % OP_NGENRES].name : "", sizeof c->value);
            } else {
                c->pct = cu_op.spark ? 255u : 128u;
                cu_cpy(c->value, cu_op.undo_ok ? "UNDO" : "DICE", sizeof c->value);
            }
        }
    } else {
        uint32_t pm = cu_perf_mode(0), hpct = ((uint32_t)cu_op.humanize * 100u + 63u) / 127u;
        int32_t pp = CU_PERF_MAIN[pm];
        for (k = 0; k < 4u; k++) {
            cr_cell_t *c = &s->cell[0][k];
            c->flags = CR_CF_ON | CR_CF_PCT;
            cu_cpy(c->label, OP_STR(OP_FEEL_NAME, k), sizeof c->label);
            if (k == 0u) {
                c->pct = (uint8_t)((cu_op.voicing_style & 3u) * 85u);
                cu_cpy(c->value, OP_STR(OP_DRW_VST, cu_op.voicing_style & 3u), sizeof c->value);
            } else if (k == 1u) {
                if (!cs.perform_on || pp < 0) {
                    c->pct = 0;
                    cu_cpy(c->value, "off", sizeof c->value);
                } else {
                    char pv[8], psub[12];
                    int32_t v = cu_pf_par(0)[pm][pp], span = CU_PAR[pp].max - CU_PAR[pp].min;
                    cu_param_text((uint32_t)pp, v, pv, psub);
                    cu_cpy(c->value, (pp == CR_P_DIV || pp == CR_P_DIR) ? psub : pv, sizeof c->value);
                    c->pct = span > 0 ? (uint8_t)((uint32_t)(v - CU_PAR[pp].min) * 255u / (uint32_t)span) : 128u;
                }
            } else if (k == 2u) {
                c->pct = (uint8_t)(hpct * 255u / 100u);
                cu_op_pct_text(c->value, sizeof c->value, hpct);
            } else {
                c->pct = (uint8_t)((cu_op.seq_groove % OP_SEQ_NGRV) * 51u);
                cu_cpy(c->value, OP_STR(OP_SEQ_GRV, cu_op.seq_groove % OP_SEQ_NGRV), sizeof c->value);
            }
        }
    }
    cu_hot_row(s, CU_HOT_OP1);
}
