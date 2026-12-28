/* SPDX-License-Identifier: GPL-3.0-only
 * TinyOS 6.5 — Sound-World Machine (M-VAVE FM-1)
 * 40 Curated Presets: 32 Authentic Factory Patches (FM6, P5, FMT, VA, WHL, CZ1)
 *                   + 8 Persistent Pre-Filled User DX7 Slots (33..40). */
#pragma once

#define TC_FS           44118u
#define TC_CTL          32u
#define TC_HALF_FRAMES  128u
#define TC_ARP_COUNT    5u
#define TC_NWORLDS      40u
#define TC_NGROOVES     9u
#define TC_PROG_COUNT   8u
#define TC_NVOICE       8u
#define TC_NGRAINS      8u
#define TC_CLOUD_N      65536u
#define TC_CLOUD_MASK   65535u
#define TC_PREAP_N      512u
#define TC_PREAP_MASK   511u
#define TC_FDN_N        2848u
#define TC_DX7_NSLOTS   8u
#define TC_DX7_SLOT0    32u

enum { TC_PLAY_SINGLE = 0, TC_PLAY_TRIAD = 1, TC_PLAY_OCT5 = 2, TC_PLAY_WIDE = 3, TC_PLAY_PROG = 4, TC_PLAY_COUNT = 5 };
enum { TC_VIEW_JAM = 0, TC_VIEW_EDIT = 1, TC_VIEW_SCENES = 2, TC_VIEW_GROOVE = 3, TC_VIEW_PERF = 4 };
enum { TC_SRC_LIVE = 0, TC_SRC_LOOP = 1, TC_SRC_ARP = 2, TC_SRC_MIDI = 3 };

/* Studio Preset Families (5 curated categories) */
enum {
    TC_FAM_KEYS  = 0,
    TC_FAM_PLUCK = 1,
    TC_FAM_ATMOS = 2,
    TC_FAM_BASS  = 3,
    TC_FAM_LEAD  = 4,
    TC_FAM_VOX   = 5
};

/* Real Engine Badges shown in Header & Studio Sound Wall */
enum {
    TC_ENG_FM6 = 0,
    TC_ENG_P5  = 1,
    TC_ENG_FMT = 2,
    TC_ENG_VA  = 3,
    TC_ENG_WHL = 4,
    TC_ENG_CZ1 = 5,
    TC_ENG_DX7 = 6,
    TC_ENG_COUNT = 7
};

static const char *const TC_ENG_BADGES[TC_ENG_COUNT] = {
    "FM6", "P5", "FMT", "VA", "WHL", "CZ1", "DX7"
};

/* Tempo-Synced Stereo Delay Modes (0 B extra .pool) */
enum { TC_DLY_OFF = 0, TC_DLY_DOT8 = 1, TC_DLY_QTR = 2, TC_DLY_PING = 3, TC_DLY_COUNT = 4 };
static const char *const TC_DLY_NAMES[TC_DLY_COUNT] = {"OFF", "DOT 1/8", "1/4", "PING"};

/* TinyOS Dual Studio Palette: Daylight Ceramic (Default) & Warm Dusk (Night) */
typedef struct {
    uint16_t bg, card, well, bdr, ink, stone, muted;
    uint16_t k1, k2, k3, k4;
    uint16_t verm, emer, gold, cream;
} tc_pal_t;

static const tc_pal_t TC_PAL_DAY = {
    RGB(244, 240, 232), /* bg    #F4F0E8 Warm Studio Paper / Ceramic */
    RGB(230, 223, 211), /* card  #E6DFD3 Soft Sand Card */
    RGB(236, 230, 219), /* well  Subtle Aura Well */
    RGB(209, 200, 184), /* bdr   #D1C8B8 Fine Hairline */
    RGB(28,  31,  36),  /* ink   #1C1F24 Graphite Ink */
    RGB(110, 105, 96),  /* stone #6E6960 Warm Stone Gray */
    RGB(156, 148, 136), /* muted Soft Track / Inactive */
    RGB(45,  106, 159), /* k1    #2D6A9F Steel Blue  (K1) */
    RGB(212, 101, 47),  /* k2    #D4652F Terracotta  (K2) */
    RGB(59,  62,  69),  /* k3    #3B3E45 Charcoal    (K3) */
    RGB(47,  133, 90),  /* k4    #2F855A Sage Green  (K4) */
    RGB(200, 75,  49),  /* verm  #C84B31 Signal Vermilion */
    RGB(31,  122, 90),  /* emer  #1F7A5A Deep Emerald ([EXT]) */
    RGB(198, 139, 44),  /* gold  #C68B2C Soft Gold (FREEZE/SHIMMER) */
    RGB(250, 247, 240)  /* cream Text on saturated chip */
};

static const tc_pal_t TC_PAL_DUSK = {
    RGB(24,  26,  31),  /* bg    #181A1F Calm Warm Dark Studio */
    RGB(36,  39,  46),  /* card  #24272E Soft Slate Card */
    RGB(30,  33,  39),  /* well  Subtle Aura Well */
    RGB(62,  66,  74),  /* bdr   #3E424A Fine Hairline */
    RGB(234, 228, 216), /* ink   #EAE4D8 Warm Sand/Cream Ink */
    RGB(152, 146, 136), /* stone #989288 Muted Stone */
    RGB(96,  94,  90),  /* muted Inactive Track */
    RGB(92,  148, 194), /* k1    Muted Steel Blue */
    RGB(218, 132, 86),  /* k2    Warm Terracotta */
    RGB(198, 192, 180), /* k3    Warm Parchment */
    RGB(86,  166, 124), /* k4    Muted Sage Green */
    RGB(214, 96,  72),  /* verm  Warm Vermilion */
    RGB(64,  158, 122), /* emer  Muted Emerald */
    RGB(212, 162, 74),  /* gold  Warm Amber Gold */
    RGB(24,  26,  31)   /* cream Dark text on light/saturated chip */
};

#define TC_COL_BG       RGB(244, 240, 232)
#define TC_COL_CARD     RGB(230, 223, 211)
#define TC_COL_WELL     RGB(236, 230, 219)
#define TC_COL_BDR      RGB(209, 200, 184)
#define TC_COL_INK      RGB(28, 31, 36)
#define TC_COL_STONE    RGB(110, 105, 96)
#define TC_COL_MUTED    RGB(156, 148, 136)
#define TC_COL_K1       RGB(45, 106, 159)
#define TC_COL_K2       RGB(212, 101, 47)
#define TC_COL_K3       RGB(59, 62, 69)
#define TC_COL_K4       RGB(47, 133, 90)
#define TC_COL_VERM     RGB(200, 75, 49)
#define TC_COL_EMER     RGB(31, 122, 90)
#define TC_COL_GOLD     RGB(198, 139, 44)
#define TC_COL_CREAM    RGB(250, 247, 240)

static const char *const TC_FAM_NAMES[6] = {"KEYS", "PLUCK", "PAD", "BASS", "LEAD", "DX7"};
static inline uint16_t tc_fam_col(const tc_pal_t *p, uint8_t fam)
{
    switch (fam) {
    case TC_FAM_KEYS:  return p->k1;
    case TC_FAM_PLUCK: return p->k2;
    case TC_FAM_ATMOS: return p->emer;
    case TC_FAM_BASS:  return p->k4;
    case TC_FAM_LEAD:  return p->gold;
    default:           return p->verm;
    }
}
static inline uint16_t tc_eng_col(const tc_pal_t *p, uint8_t badge)
{
    switch (badge) {
    case TC_ENG_FM6: return p->k1;
    case TC_ENG_P5:  return p->k2;
    case TC_ENG_FMT: return p->gold;
    case TC_ENG_VA:  return p->emer;
    case TC_ENG_WHL: return p->k4;
    case TC_ENG_CZ1: return p->k3;
    default:         return p->verm; /* DX7 */
    }
}
static inline uint16_t tc_world_accent(const tc_pal_t *p, uint8_t fam)
{
    return tc_fam_col(p, fam);
}

/* Engine numeric IDs from core.h (already included before tc_worlds.h) */
typedef struct {
    const char *name;
    uint8_t family;           /* TC_FAM_* */
    uint8_t eng_badge;        /* TC_ENG_* */
    uint8_t eng_id;           /* ENGI_* (engine index in ENGINES[]) */
    uint8_t eng_preset;       /* index into engine's factory preset list, or 0..7 for DX7 slot */
    uint8_t chorus;           /* 0..127 Core 1 stereo ensemble spread */
    uint8_t mosaic;           /* 1 = beat-synced micro-loop mosaic */
    uint8_t def_color;        /* K1 COLOR 0..127 */
    uint8_t def_alive;        /* K2 ALIVE 0..127 */
    uint8_t def_cloud;        /* K3 CLOUD 0..127 */
    uint8_t def_pump;         /* K4 PUMP  0..127 */
    uint8_t def_layer;        /* EDIT K1 ENV  0..127 */
    uint8_t def_mallet;       /* EDIT K2 RES  0..127 */
    uint8_t def_hall;         /* EDIT K3 HALL 0..127 */
    uint8_t def_trem;         /* EDIT K4 MOTN 0..127 */
    uint8_t def_frz;          /* default Freeze switch */
    uint8_t def_rev;          /* default Reverse switch */
    uint8_t def_shm;          /* default Shimmer switch */
    uint8_t def_delay;        /* default Stereo Delay mode (TC_DLY_*) */
    uint16_t trim_q8;         /* Auto-gain calibration (256 = 1.0x) */
    uint8_t fb_base;          /* Cloud feedback base 0..127 */
    uint8_t grain_ms;         /* Base grain duration (x 4 ms) */
} tc_world_t;

static const tc_world_t TC_WORLDS[TC_NWORLDS] = {
    /* ===== KEYS & E-PIANO (01..08) ===== */
    /* 01 TINE EP — clean dry studio default */
    {"TINE EP",      TC_FAM_KEYS,  TC_ENG_FM6, ENGI_FM6,     0,   32, 0,  64, 16,  0,  0,  64, 64, 24,  0,  0,0,0,0,   90, 74, 80},
    {"PIANO",        TC_FAM_KEYS,  TC_ENG_FM6, ENGI_FM6,     24,  24, 0,  64, 12,  0,  0,  64, 64, 28,  0,  0,0,0,0,  102, 72, 78},
    {"REED EP",      TC_FAM_KEYS,  TC_ENG_P5,  ENGI_PROPHET, 12,  36, 0,  64, 20,  0,  0,  64, 64, 30, 18,  0,0,0,0,  179, 74, 80},
    {"VINT WURLI",   TC_FAM_KEYS,  TC_ENG_P5,  ENGI_PROPHET, 16,  32, 0,  64, 22,  0,  0,  64, 64, 26, 20,  0,0,0,0,  202, 72, 76},
    {"FMT EP",       TC_FAM_KEYS,  TC_ENG_FMT, ENGI_QUAD,    0,   28, 0,  64, 24,  0,  0,  64, 64, 28, 12,  0,0,0,0,  114, 74, 78},
    {"FOREVR KEYS",  TC_FAM_KEYS,  TC_ENG_P5,  ENGI_PROPHET, 2,   48, 0,  64, 26, 22,  0,  64, 64, 42, 16,  0,0,0,0,   94, 76, 84},
    {"JAZZ PERC",    TC_FAM_KEYS,  TC_ENG_WHL, 7u,           1,   20, 0,  64, 20,  0,  0,  64, 64, 24, 32,  0,0,0,0,   55, 68, 70},
    {"GOSPEL",       TC_FAM_KEYS,  TC_ENG_WHL, 7u,           2,   30, 0,  64, 30,  0,  0,  64, 64, 34, 48,  0,0,0,0,   54, 70, 74},

    /* ===== PLUCK & MALLET (09..14) ===== */
    {"MARIMBA",      TC_FAM_PLUCK, TC_ENG_FM6, ENGI_FM6,     5,   22, 1,  64, 18, 28,  0,  64, 64, 40,  0,  0,0,0,0,  433, 72, 54},
    {"HARP",         TC_FAM_PLUCK, TC_ENG_FM6, ENGI_FM6,     18,  34, 0,  64, 24, 44,  0,  64, 64, 52,  8,  0,1,1,0,  295, 80, 76},
    {"KALIMBA",      TC_FAM_PLUCK, TC_ENG_FM6, ENGI_FM6,     19,  24, 1,  64, 22, 36,  0,  64, 64, 46,  0,  0,0,0,0,  513, 74, 56},
    {"BELLS",        TC_FAM_PLUCK, TC_ENG_FM6, ENGI_FM6,     11,  30, 0,  64, 26, 48,  0,  64, 64, 60,  8,  0,0,1,0,  133, 82, 82},
    {"FMT PLUCK",    TC_FAM_PLUCK, TC_ENG_FMT, ENGI_QUAD,    3,   24, 1,  64, 28, 32,  0,  64, 64, 44,  0,  0,0,0,1,  373, 74, 52},
    {"STICKY PLK",   TC_FAM_PLUCK, TC_ENG_P5,  ENGI_PROPHET, 7,   28, 0,  64, 24, 28,  0,  64, 64, 40, 12,  0,0,0,1,  122, 74, 60},

    /* ===== PADS & STRINGS (15..22) ===== */
    {"ITS PROPHET",  TC_FAM_ATMOS, TC_ENG_P5,  ENGI_PROPHET, 1,   64, 0,  64, 34, 40,  0,  64, 64, 58, 22,  0,0,0,0,   91, 78, 92},
    {"REEDY STRPD",  TC_FAM_ATMOS, TC_ENG_P5,  ENGI_PROPHET, 5,   68, 0,  64, 32, 46,  0,  64, 64, 64, 24,  0,0,0,0,  127, 80, 96},
    {"VOCAL PAD",    TC_FAM_ATMOS, TC_ENG_P5,  ENGI_PROPHET, 17,  72, 0,  64, 30, 56,  0,  64, 64, 72, 20,  0,0,0,0,  142, 82, 100},
    {"SOFT SWELL",   TC_FAM_ATMOS, TC_ENG_P5,  ENGI_PROPHET, 20,  66, 0,  64, 28, 52,  0,  64, 64, 68, 18,  0,0,0,0,  123, 82, 102},
    {"REVRB STRGS",  TC_FAM_ATMOS, TC_ENG_P5,  ENGI_PROPHET, 21,  74, 0,  64, 34, 48,  0,  64, 64, 70, 20,  0,0,0,0,   89, 80, 98},
    {"CLOUD PAD",    TC_FAM_ATMOS, TC_ENG_VA,  ENGI_VA,      23,  76, 0,  64, 38, 66,  0,  64, 64, 78, 26,  0,0,1,0,  107, 86, 106},
    {"LUSH PAD",     TC_FAM_ATMOS, TC_ENG_VA,  ENGI_VA,      0,   70, 0,  64, 34, 54,  0,  64, 64, 68, 22,  0,0,0,0,   82, 82, 98},
    {"GLASS PAD",    TC_FAM_ATMOS, TC_ENG_FM6, ENGI_FM6,     16,  60, 0,  64, 32, 62,  0,  64, 64, 76, 20,  0,0,1,0,  140, 86, 104},

    /* ===== BASS (23..27) ===== */
    {"FAT POLYBS",   TC_FAM_BASS,  TC_ENG_P5,  ENGI_PROPHET, 13,  12, 0,  64, 18,  0, 24,  64, 64, 16,  0,  0,0,0,0,   71, 52, 54},
    {"BASS FACE",    TC_FAM_BASS,  TC_ENG_P5,  ENGI_PROPHET, 8,   10, 0,  64, 20,  0, 20,  64, 64, 14,  0,  0,0,0,0,   70, 50, 52},
    {"SOLID BASS",   TC_FAM_BASS,  TC_ENG_FM6, ENGI_FM6,     10,   0, 0,  64, 12,  0, 32,  64, 64, 12,  0,  0,0,0,0,  205, 48, 50},
    {"DEEP SUB",     TC_FAM_BASS,  TC_ENG_VA,  ENGI_VA,      16,   0, 0,  64,  8,  0, 40,  64, 64, 10,  0,  0,0,0,0,   47, 44, 48},
    {"PUNCH BASS",   TC_FAM_BASS,  TC_ENG_VA,  ENGI_VA,      17,   8, 0,  64, 16,  0, 28,  64, 64, 12,  0,  0,0,0,0,   57, 48, 50},

    /* ===== LEADS & TEXTURES (28..32) ===== */
    {"ICONC BRASS",  TC_FAM_LEAD,  TC_ENG_P5,  ENGI_PROPHET, 23,  42, 0,  64, 26, 20,  0,  64, 64, 42, 16,  0,0,0,0,   96, 74, 78},
    {"SOFT LEAD",    TC_FAM_LEAD,  TC_ENG_VA,  ENGI_VA,      10,  34, 0,  64, 28, 30,  0,  64, 64, 48, 22,  0,0,0,1,   71, 76, 76},
    {"FLUTE",        TC_FAM_LEAD,  TC_ENG_FM6, ENGI_FM6,     20,  30, 0,  64, 26, 38,  0,  64, 64, 54, 18,  0,0,0,1,   91, 78, 84},
    {"CZ VOICE 1",   TC_FAM_LEAD,  TC_ENG_CZ1, ENGI_CZ,      38,  52, 0,  64, 30, 50,  0,  64, 64, 64, 24,  0,0,0,0,  101, 80, 92},
    {"FMT DRONE",    TC_FAM_LEAD,  TC_ENG_FMT, ENGI_QUAD,    13,  56, 0,  64, 40, 68,  0,  64, 64, 78, 30,  0,0,1,0,   79, 86, 108},

    /* ===== USER DX7 SLOTS (33..40 — pre-populated from classic DX7 bank) ===== */
    {"DX7 SLOT 1",   TC_FAM_VOX,   TC_ENG_DX7, ENGI_FM6,     0,   32, 0,  64, 20, 12,  0,  64, 64, 30,  0,  0,0,0,0,  135, 76, 82},
    {"DX7 SLOT 2",   TC_FAM_VOX,   TC_ENG_DX7, ENGI_FM6,     1,   32, 0,  64, 20, 12,  0,  64, 64, 30,  0,  0,0,0,0,   92, 76, 82},
    {"DX7 SLOT 3",   TC_FAM_VOX,   TC_ENG_DX7, ENGI_FM6,     2,   12, 0,  64, 16,  0,  0,  64, 64, 18,  0,  0,0,0,0,  138, 56, 58},
    {"DX7 SLOT 4",   TC_FAM_VOX,   TC_ENG_DX7, ENGI_FM6,     3,   24, 0,  64, 18, 28,  0,  64, 64, 42,  0,  0,0,0,0,  587, 72, 64},
    {"DX7 SLOT 5",   TC_FAM_VOX,   TC_ENG_DX7, ENGI_FM6,     4,   56, 0,  64, 28, 44,  0,  64, 64, 64, 18,  0,0,0,0,  128, 82, 96},
    {"DX7 SLOT 6",   TC_FAM_VOX,   TC_ENG_DX7, ENGI_FM6,     5,   32, 0,  64, 22, 48,  0,  64, 64, 62,  0,  0,0,1,0,  128, 82, 86},
    {"DX7 SLOT 7",   TC_FAM_VOX,   TC_ENG_DX7, ENGI_FM6,     6,   30, 0,  64, 24, 36,  0,  64, 64, 52, 16,  0,0,0,0,   89, 78, 84},
    {"DX7 SLOT 8",   TC_FAM_VOX,   TC_ENG_DX7, ENGI_FM6,     7,   34, 0,  64, 22, 40,  0,  64, 64, 50,  0,  0,1,0,0,  291, 78, 76},
};

/* Scale tables & note names */
static const uint8_t TC_SCALE_MAJ[7] = {0, 2, 4, 5, 7, 9, 11};
static const uint8_t TC_SCALE_MIN[7] = {0, 2, 3, 5, 7, 8, 10};
static const char *const TC_NOTE_NAMES[12] = {
    "C", "C#", "D", "Eb", "E", "F", "F#", "G", "Ab", "A", "Bb", "B"
};
static const char *const TC_PLAY_NAMES[TC_PLAY_COUNT] = {"SINGLE", "TRIAD", "OCT+5", "WIDE", "PROG"};

/* Shared live instrument state */
typedef struct {
    volatile uint8_t world;        /* 0..39 */
    volatile uint8_t dx7_live;     /* 1 = live DX7_AUDITION patch active */
    volatile uint8_t view;         /* TC_VIEW_* */
    volatile uint8_t play_mode;    /* 0=SINGLE, 1=TRIAD, 2=OCT+5, 3=WIDE, 4=PROG */
    volatile uint8_t key_root;     /* 0..11 */
    volatile uint8_t key_minor;    /* 0=MAJ, 1=MIN */
    volatile int8_t  octave;       /* -2..+2 */
    volatile uint8_t color;        /* K1 0..127 (64 = neutral preset value) */
    volatile uint8_t alive;        /* K2 0..127 */
    volatile uint8_t cloud;        /* K3 0..127 */
    volatile uint8_t pump;         /* K4 0..127 */
    volatile uint8_t layer;        /* EDIT K1 0..127 (ENV offset, 64 = neutral) */
    volatile uint8_t mallet;       /* EDIT K2 0..127 (RES/CHAR offset, 64 = neutral) */
    volatile uint8_t hall;         /* EDIT K3 0..127 (FDN Studio Hall) */
    volatile uint8_t trem;         /* EDIT K4 0..127 (MOTION/Tremolo) */
    volatile uint8_t freeze;       /* 0/1 */
    volatile uint8_t reverse;      /* 0/1 */
    volatile uint8_t shimmer;      /* 0/1 */
    volatile uint8_t tape_stop;    /* 0/1 momentary hold */
    volatile uint8_t midi_ch;      /* 0=OMNI, 1..16 */
    volatile uint8_t clk_force_int;/* 0=AUTO (EXT->INT), 1=INT */
    volatile uint8_t int_bpm;      /* 60..180 */
    volatile uint8_t at_curve;     /* 0=SOFT, 1=MED, 2=DEEP */
    volatile uint8_t build_bars;   /* 2 or 4 */
    volatile uint8_t loop_bars;    /* 0=AUTO, 2, 4, 8 */
    volatile uint8_t loop_multi;   /* reserved (kept for Song/UI compatibility) */
    volatile uint8_t groove_pat;   /* 0=OFF, 1..9 Pocket Groove Companion */
    volatile uint8_t groove_lvl;   /* 0..127 drum mix level */
    volatile uint8_t groove_fill;  /* 0=OFF, 1=4 BAR, 2=8 BAR auto turnaround fill */
    volatile uint8_t groove_playing; /* 0/1 active groove transport */
    volatile uint8_t swing;        /* 50..68% MPC-style swing (Groove + Arp) */
    volatile uint8_t scale_lock;   /* 0=OFF, 1=WHITE */
    volatile uint8_t theme_dusk;   /* 0=DAYLIGHT, 1=DUSK */
    volatile uint8_t master_tone;  /* 0=WARM, 1=STUDIO, 2=AIR */
    volatile uint8_t delay_mode;   /* 0=OFF, 1=DOT 1/8, 2=1/4, 3=PING */
    volatile uint8_t auto_sub;     /* 0=OFF, 1=-1 OCT mono sub in TRIAD/WIDE */
    volatile uint8_t stem_mute;    /* bit0=BASE, bit1=DUBS, bit2=DRUMS, bit3=ARP */
    volatile uint8_t perf_pad;     /* 0=OFF, 1..7 SP-404 master punch-in FX pad */
    volatile uint8_t space_mode;   /* 0=CLOUD, 1=TAPE */
    volatile uint8_t tape_rev;     /* 0/1 tape direction */
    volatile uint8_t tape_speed;   /* 0=1.0x, 1=0.5x, 2=2.0x */
    volatile uint8_t prog_idx;     /* 0..7 Song-Starter progression */
    volatile uint8_t prog_auto_step;/* 0=MANUAL, 1=1 BAR auto-advance when HOLD+PLAY */
    volatile uint8_t prog_step_cur;/* 0..3 currently sounding chord step */
    volatile uint8_t vel_curve;    /* 0=SOFT, 1=LINEAR, 2=HARD */
    volatile uint8_t cpu0_pct;     /* rolling 1s Core-0 audio % of 2902 us */
    volatile uint8_t cpu1_pct;     /* rolling 1s Core-1 DSP % of 2902 us */
    volatile uint8_t audio_drops;  /* clamped late half-buffer counter */
    volatile int16_t audio_rms_q15;/* live smoothed master RMS for Living Aura */
    volatile uint8_t song_slot;    /* 0..3 selected Flash song project */
    volatile uint8_t cc_song_req;  /* 0=none, 1..4 load song request from CC 43 */
    volatile int32_t batt_raw;     /* slow IIR battery ADC reading (0 = unknown) */
    volatile uint8_t arp_on;       /* 0/1 */
    volatile uint8_t arp_mode;     /* 0=ROLL, 1=BROKEN, 2=PULSE, 3=DRIFT, 4=EUCLID */
    volatile uint8_t hold_on;      /* 0/1 Smart Chord-Hold */
    volatile uint32_t hold_key_mask;
    volatile uint8_t led_guide;    /* 0/1 27-LED live scale & loop guide */
    volatile uint8_t dust;         /* 0..127 smoothed breathing DUST intensity */
    volatile uint8_t dust_tgt;
    volatile uint16_t dust_q8;
    volatile uint8_t cc_mutate_req;
    volatile uint8_t build_held;
    volatile uint8_t last_knob;    /* 0..3 */
    volatile uint32_t last_knob_ms;
    volatile uint8_t ui_dirty_cc;
    volatile uint8_t cc_world_req; /* 0 = none, 1..40 */
    volatile uint8_t cc_scene_req; /* 0 = none, 1..4 */
    volatile uint8_t scene_idx;    /* active scene 0..3 (A..D) */
    volatile uint8_t morph_active;
    volatile uint32_t morph_pos;
    volatile uint32_t morph_len;
    uint8_t morph_start[8];
    uint8_t morph_tgt[8];
    volatile int16_t at_q15;
    volatile int16_t key_at_q15;
    volatile int16_t midi_at_q15;
    volatile int16_t build_q15;
    volatile int16_t build_cc_q15;
    volatile int16_t save_fade_q15;
    volatile uint32_t master_q12;
    char last_chord_str[16];
} tc_state_t;

static tc_state_t tc;

/* Lock-free main -> audio event queue */
enum {
    TC_EV_NONE = 0, TC_EV_KEY_ON, TC_EV_KEY_OFF, TC_EV_PANIC, TC_EV_WORLD_RESET,
    TC_EV_LOOP_REC_TAP, TC_EV_LOOP_CLEAR, TC_EV_LOOP_PLAY_TAP, TC_EV_ARP_TOGGLE,
    TC_EV_HOLD_TOGGLE, TC_EV_HOLD_OFF, TC_EV_LOOP_SLOT_TOGGLE, TC_EV_GROOVE_PLAY_TOGGLE,
    TC_EV_LOOP_UNDO, TC_EV_STEM_SYNC,
    TC_EV_TAPE_MODE_TOGGLE, TC_EV_TAPE_REC_TAP, TC_EV_TAPE_CLEAR,
    TC_EV_PRESET_LOAD
};
#define TC_EV_Q 64u
typedef struct {
    uint8_t type;
    uint8_t key;
    uint8_t vel;
    uint8_t pad;
} tc_ev_t;
static tc_ev_t tc_ev_q[TC_EV_Q];
static volatile uint32_t tc_ev_w, tc_ev_r;

static inline void tc_ev_push(uint8_t type, uint8_t key, uint8_t vel)
{
    uint32_t next = tc_ev_w + 1u;
    if (next - tc_ev_r >= TC_EV_Q)
        return;
    tc_ev_q[tc_ev_w & (TC_EV_Q - 1u)].type = type;
    tc_ev_q[tc_ev_w & (TC_EV_Q - 1u)].key = key;
    tc_ev_q[tc_ev_w & (TC_EV_Q - 1u)].vel = vel;
    RING_PUBLISH();
    tc_ev_w = next;
}

/* POD snapshot passed from Core 0 to Core 1 */
typedef struct {
    uint8_t world;
    uint8_t color;
    uint8_t alive;
    uint8_t cloud;
    uint8_t pump;
    uint8_t hall;
    uint8_t chorus;
    uint8_t freeze;
    uint8_t reverse;
    uint8_t shimmer;
    uint8_t tape_stop;
    uint8_t subdiv_trig;
    uint8_t ext_playing;
    uint8_t dust;
    uint8_t delay_mode;
    uint8_t space_mode;
    uint8_t tape_rev;
    uint8_t tape_speed;
    uint8_t tape_cmd;
    uint8_t bar_start;
    uint8_t groove_playing;
    int16_t at_q15;
    int16_t build_q15;
    uint32_t phase_q16;
    uint32_t beat_samples;
} tc_c1_job_t;

static tc_c1_job_t tc_c1_job;
static int16_t tc_dry_prev[2][TC_CTL];
static int16_t tc_dry_cur[2][TC_CTL];
static int16_t tc_wet_out[2][TC_CTL];
static volatile int16_t tc_pump_gain_q15 = 32767;
static volatile int16_t tc_tape_speed_q12 = 4096;
static volatile uint32_t tc_c1_last_us;
static volatile uint8_t tc_tape_cmd_pend;
static int16_t tc_stem_g[4] = {32767, 32767, 32767, 32767};
static uint8_t tc_next_take_id;

/* Tape looper visualizer snapshot */
typedef struct {
    uint8_t  state;
    uint8_t  speed;
    uint8_t  rev;
    uint8_t  mode;
    uint16_t head_q12;
} tc_tape_vis_t;
static volatile tc_tape_vis_t tc_tape_vis;

/* Visualizer grain snapshot */
typedef struct {
    uint8_t x;
    uint8_t y;
    uint8_t amp;
    uint8_t tag;
} tc_gvis_t;
static volatile tc_gvis_t tc_grain_vis[TC_NGRAINS];

/* Song-Scene (A-D) for 1-Bar MPC Smooth-Morph */
typedef struct {
    char name[10];
    uint8_t world;
    uint8_t color, alive, cloud, pump;
    uint8_t layer, mallet, hall, trem;
    uint8_t arp_on, arp_mode, play_mode;
    uint8_t freeze, reverse, shimmer;
    uint8_t groove_pat;
    uint8_t groove_bpm;
} tc_scene_t;

static const tc_scene_t TC_FACTORY_SCENES[4] = {
    /* A · CLEAN EP:    01 TINE EP (FM6), clean dry diatonic triads, Beat OFF */
    {"CLEAN EP",   0,   64, 16,  0,  0,  64, 64, 22,  0,  0, 0, TC_PLAY_TRIAD,  0, 0, 0, 0, 0},
    /* B · PROPHET PD:  15 ITS PROPHET (P5), wide lush pad, Beat 04 TINY BRUSH @ 92 BPM */
    {"PROPHET PD", 14,  64, 34, 44, 18,  64, 64, 64, 22,  0, 0, TC_PLAY_WIDE,   0, 0, 0, 4, 92},
    /* C · FM BASS GR:  25 SOLID BASS (FM6), punchy UK Garage @ 128 BPM */
    {"FM BASS GR", 24,  64, 16, 12, 55,  64, 64, 20,  0,  0, 0, TC_PLAY_SINGLE, 0, 0, 0, 2, 128},
    /* D · NIGHT CLD:   20 CLOUD PAD (VA), wide frozen shimmer cloud, Beat OFF */
    {"NIGHT CLD",  19,  64, 38, 86, 12,  64, 64, 84, 26,  0, 1, TC_PLAY_WIDE,   1, 0, 1, 0, 0},
};

static tc_scene_t tc_scenes[4];

/* Persistent default record (stored in OBJ_SETTINGS) */
#define TC_PERSIST_MAGIC 0x54433635u /* "TC65" */
typedef struct {
    uint32_t magic;
    uint8_t world;
    uint8_t play_mode;
    uint8_t key_root;
    uint8_t key_minor;
    int8_t  octave;
    uint8_t midi_ch;
    uint8_t clk_force_int;
    uint8_t int_bpm;
    uint8_t color, alive, cloud, pump;
    uint8_t layer, mallet, hall, trem;
    uint8_t at_curve, build_bars, loop_bars, scene_idx;
    uint8_t led_guide, dust, loop_multi;
    uint8_t groove_pat, groove_lvl, swing;
    uint8_t groove_fill, scale_lock;
    uint8_t theme_dusk, master_tone;
    uint8_t delay_mode, auto_sub;
    uint8_t prog_idx, prog_auto_step, vel_curve;
    uint8_t user_kick[16];
    uint8_t user_snare[16];
    uint8_t user_hat[16];
    tc_scene_t scenes[4];
} tc_persist_t;

/* Persistent 8-slot User DX7 cache (defined here for tc_synth.c & tc_ui.c) */
static uint8_t tc_dx7_slots[TC_DX7_NSLOTS][128];
static uint8_t tc_dx7_valid_mask;
static uint8_t tc_dx7_live_vmem[128];
static char    tc_dx7_live_name[11];

/* Forward declarations */
static void tc_synth_midi_note(uint8_t note, uint8_t vel);
static void tc_synth_all_off(void);
static void tc_synth_all_off_src(uint8_t src_mask);
static void tc_synth_note_on_src(uint8_t note, uint8_t vel, uint8_t src);
static void tc_synth_note_on_world(uint8_t note, uint8_t vel, uint8_t src, uint8_t world_id,
                                   uint8_t c, uint8_t al, uint8_t la, uint8_t ma, uint8_t tr);
static void tc_synth_note_off_src(uint8_t note, uint8_t src);
static void tc_synth_key_down(uint8_t key, uint8_t vel);
static void tc_synth_key_up(uint8_t key);
static void tc_synth_load_preset(uint8_t widx);
static void tc_looper_rec_note(uint8_t note, uint8_t vel, int is_on);
static void tc_looper_rec_tap(void);
static void tc_looper_clear(void);
static void tc_looper_undo_last_take(void);
static void tc_looper_play_tap(void);
static void tc_looper_slot_toggle(void);
static void tc_synth_hold_toggle(void);
static void tc_synth_hold_off(void);
static void tc_arp_set_chord(const uint8_t *notes, uint8_t vel, uint8_t n);
static void tc_arp_clear(void);
static void tc_groove_reset_bar(void);
static void tc_apply_world_defaults(uint8_t w);
static void tc_scene_trigger(uint8_t idx);
static void tc_dx7_slot_name(uint8_t slot, char *out11);
static int  tc_dx7_audition(const uint8_t *vmem128);
static int  tc_dx7_save_slot(uint8_t slot, const uint8_t *vmem128);
