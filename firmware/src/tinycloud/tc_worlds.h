/* SPDX-License-Identifier: GPL-3.0-only
 * TinyOS 5.0 — Sound-World Machine & Travel Studio (M-VAVE FM-1)
 * 24 Curated Boutique Instruments (6 Families) across 6 Fixed-Point Topologies. */
#pragma once

#define TC_FS           44118u
#define TC_CTL          32u
#define TC_HALF_FRAMES  128u
#define TC_ARP_COUNT    5u
#define TC_NWORLDS      24u
#define TC_NGROOVES     9u
#define TC_PROG_COUNT   8u
#define TC_NVOICE       8u
#define TC_NGRAINS      8u
#define TC_CLOUD_N      65536u
#define TC_CLOUD_MASK   65535u
#define TC_PREAP_N      512u
#define TC_PREAP_MASK   511u
#define TC_FDN_N        3072u

enum { TC_PLAY_SINGLE = 0, TC_PLAY_TRIAD = 1, TC_PLAY_OCT5 = 2, TC_PLAY_WIDE = 3, TC_PLAY_PROG = 4, TC_PLAY_COUNT = 5 };
enum { TC_VIEW_JAM = 0, TC_VIEW_EDIT = 1, TC_VIEW_SCENES = 2, TC_VIEW_GROOVE = 3, TC_VIEW_PERF = 4 };
enum { TC_SRC_LIVE = 0, TC_SRC_LOOP = 1, TC_SRC_ARP = 2, TC_SRC_MIDI = 3 };

/* 6 Fixed-Point DSP Topologies */
enum {
    TOPO_STRING_KS    = 0,
    TOPO_TINE_EP      = 1,
    TOPO_WAVETABLE    = 2,
    TOPO_ANALOG_BLEP  = 3,
    TOPO_MODAL_MALLET = 4,
    TOPO_VOCAL_CHOP   = 5
};

/* Studio Instrument Families (6 header badges) */
enum {
    TC_FAM_KEYS  = 0,
    TC_FAM_PLUCK = 1,
    TC_FAM_ATMOS = 2,
    TC_FAM_BASS  = 3,
    TC_FAM_LEAD  = 4,
    TC_FAM_VOX   = 5
};

/* Tempo-Synced Stereo Delay Modes (0 B extra .pool) */
enum { TC_DLY_OFF = 0, TC_DLY_DOT8 = 1, TC_DLY_QTR = 2, TC_DLY_PING = 3, TC_DLY_COUNT = 4 };
static const char *const TC_DLY_NAMES[TC_DLY_COUNT] = {"OFF", "DOT 1/8", "1/4", "PING"};

/* Expressive Aftertouch Role per Instrument */
enum {
    TC_AT_FILTER  = 0,
    TC_AT_BELLOWS = 1,
    TC_AT_VIBRATO = 2
};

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
    RGB(200, 75,  49),  /* verm  #C84B31 Signal Vermilion (REC/BUILD/STOP) */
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

/* Legacy alias macros (used in static descriptor tables; runtime UI reads pal->*) */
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

static const char *const TC_FAM_NAMES[6] = {"KEYS", "PLUCK", "ATMOS", "BASS", "LEAD", "VOX"};
static const uint16_t TC_FAM_COLORS[6] = {TC_COL_K1, TC_COL_K2, TC_COL_EMER, TC_COL_K4, TC_COL_GOLD, TC_COL_VERM};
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
static inline uint16_t tc_world_accent(const tc_pal_t *p, uint8_t fam)
{
    return tc_fam_col(p, fam);
}

/* Curated Studio Instrument Descriptor (20 Boutique Instruments) */
typedef struct {
    const char *name;
    uint8_t family;           /* TC_FAM_* */
    uint8_t topo;             /* TOPO_* */
    uint8_t wt_a;             /* Primary wavetable (0..15) */
    uint8_t wt_b;             /* Morph target wavetable (0..15) */
    uint8_t at_role;          /* TC_AT_* */
    uint8_t glide;            /* 0..127 SINGLE-mode portamento */
    uint8_t chorus;           /* 0..127 Core 1 stereo ensemble spread */
    uint8_t mosaic;           /* 1 = beat-synced micro-loop mosaic */
    uint8_t groove;           /* 1 = beat-synced filter pulse */
    uint8_t sub_lvl;          /* Sub-octave level 0..127 */
    uint8_t keyoff_thump;     /* 1 = tactile felt/wood key-off damper thump */
    uint8_t def_color;        /* K1 COLOR 0..127 */
    uint8_t def_alive;        /* K2 ALIVE 0..127 */
    uint8_t def_cloud;        /* K3 CLOUD 0..127 */
    uint8_t def_pump;         /* K4 PUMP  0..127 */
    uint8_t def_layer;        /* EDIT K1 LAYER  0..127 */
    uint8_t def_mallet;       /* EDIT K2 CHAR   0..127 */
    uint8_t def_hall;         /* EDIT K3 HALL   0..127 */
    uint8_t def_trem;         /* EDIT K4 MOTION 0..127 */
    uint8_t def_frz;          /* default Freeze switch */
    uint8_t def_rev;          /* default Reverse switch */
    uint8_t def_shm;          /* default Shimmer switch */
    uint8_t def_delay;        /* default Stereo Delay mode (TC_DLY_*) */
    uint16_t mode_ratio[4];   /* 4 Modal ratios in Q8 (256 = 1.0x) */
    uint16_t mode_decay[4];   /* 4 Modal decays Q15 (32500..32762) */
    uint16_t mode_gain[4];    /* 4 Modal relative mix Q8 */
    uint16_t env_atk;         /* Attack rate Q15 per sample */
    uint16_t env_rel;         /* Release coeff Q15 */
    uint16_t trim_q8;         /* Auto-gain calibration (256 = 1.0x) */
    uint8_t fb_base;          /* Cloud feedback base 0..127 */
    uint8_t grain_ms;         /* Base grain duration (x 4 ms) */
    uint16_t accent;          /* RGB565 accent color */
} tc_world_t;

static const tc_world_t TC_WORLDS[TC_NWORLDS] = {
    /* ===== KEYS (01..05) ===== */
    /* 01 FELT PIANO — Karplus-Strong felt string, grounded dry studio default */
    {
        "FELT PIANO", TC_FAM_KEYS, TOPO_STRING_KS, WT_TAPE_STRINGS, WT_CHOIR_OOH,
        TC_AT_FILTER, 0, 28, 0, 0, 28, 1,
        58, 19, 19, 0,   20, 28, 32, 6,    0, 0, 0, 0,
        {256, 512, 768, 1024}, {32752, 32724, 32670, 32610}, {240, 120, 48, 24},
        2400, 32746, 362, 82, 86, TC_COL_K1
    },
    /* 02 REED RHODES — Boutique tine EP with velocity tube bark & stereo autopan */
    {
        "REED RHODES", TC_FAM_KEYS, TOPO_TINE_EP, WT_TINE_BELL, WT_WARM_SAW,
        TC_AT_FILTER, 0, 64, 0, 0, 24, 0,
        66, 48, 42, 0,   20, 48, 52, 56,   0, 0, 0, 0,
        {256, 706, 1802, 512}, {32754, 32710, 32620, 32730}, {240, 110, 60, 40},
        3200, 32744, 157, 72, 74, TC_COL_K1
    },
    /* 03 WARM WURLI — Wurlitzer 200A reed EP with pronounced warm bark */
    {
        "WARM WURLI", TC_FAM_KEYS, TOPO_TINE_EP, WT_WURLI_REED, WT_WARM_SAW,
        TC_AT_FILTER, 0, 44, 0, 0, 20, 0,
        68, 44, 34, 0,   18, 66, 46, 62,   0, 0, 0, 0,
        {256, 768, 1536, 512}, {32750, 32700, 32610, 32720}, {240, 120, 60, 40},
        3600, 32740, 174, 68, 70, TC_COL_K1
    },
    /* 04 MELLO FLUTE — Breath-morphing tape flute wavetable + aftertouch vibrato */
    {
        "MELLO FLUTE", TC_FAM_KEYS, TOPO_WAVETABLE, WT_MELLO_FLUTE, WT_HOLLOW_WOOD,
        TC_AT_VIBRATO, 0, 34, 0, 0, 16, 0,
        54, 52, 60, 0,   18, 44, 62, 30,   0, 0, 0, 0,
        {256, 512, 768, 1024}, {32752, 32720, 32680, 32620}, {240, 90, 40, 20},
        340, 32748, 225, 78, 88, TC_COL_K1
    },
    /* 05 PUMP ORGAN — Harmonium reed wavetable + bellows aftertouch swell */
    {
        "PUMP ORGAN", TC_FAM_KEYS, TOPO_WAVETABLE, WT_PUMP_ORGAN, WT_SOFT_BRASS,
        TC_AT_BELLOWS, 0, 40, 0, 0, 36, 0,
        60, 46, 54, 12,  26, 38, 62, 24,   0, 0, 0, 0,
        {256, 512, 768, 1024}, {32752, 32730, 32690, 32640}, {230, 120, 70, 40},
        480, 32742, 263, 74, 82, TC_COL_K1
    },

    /* ===== PLUCK (06..10) ===== */
    /* 06 NYLON HARP — Bright plucked Karplus-Strong string + reverse shimmer echo */
    {
        "NYLON HARP", TC_FAM_PLUCK, TOPO_STRING_KS, WT_GLASS_BOW, WT_TINE_BELL,
        TC_AT_FILTER, 0, 36, 0, 0, 0, 1,
        78, 46, 72, 0,   20, 84, 68, 10,   0, 1, 1, 0,
        {256, 512, 1019, 1280}, {32748, 32720, 32674, 32620}, {220, 140, 90, 45},
        3900, 32738, 392, 86, 76, TC_COL_K2
    },
    /* 07 KALIMBA BOX — Intimate thumb-piano wooden box resonance */
    {
        "KALIMBA BOX", TC_FAM_PLUCK, TOPO_MODAL_MALLET, WT_HOLLOW_WOOD, WT_KALIMBA_TINE,
        TC_AT_FILTER, 0, 26, 0, 0, 12, 1,
        72, 36, 56, 0,   16, 58, 64, 8,    0, 0, 0, 0,
        {256, 512, 1480, 2120}, {32748, 32690, 32590, 32500}, {245, 118, 64, 36},
        4400, 32730, 408, 74, 64, TC_COL_K2
    },
    /* 08 MICRO MOSAIC — Wood mallet 4-mode + beat-synced 1/8 & 1/16 micro-loops */
    {
        "MICRO MOSAIC", TC_FAM_PLUCK, TOPO_MODAL_MALLET, WT_HOLLOW_WOOD, WT_TINE_BELL,
        TC_AT_FILTER, 0, 22, 1, 0, 18, 0,
        74, 62, 68, 18,  22, 64, 58, 12,   0, 0, 0, 0,
        {256, 706, 1029, 1480}, {32712, 32620, 32520, 32420}, {220, 140, 74, 46},
        4200, 32708, 433, 76, 42, TC_COL_K2
    },
    /* 09 VIBRA TREM — Warm vibraphone bar + motor tremolo + shimmer halo */
    {
        "VIBRA TREM", TC_FAM_PLUCK, TOPO_MODAL_MALLET, WT_TINE_BELL, WT_GLASS_BOW,
        TC_AT_FILTER, 0, 32, 0, 0, 20, 1,
        68, 52, 58, 0,   24, 48, 66, 82,   0, 0, 1, 0,
        {256, 1024, 768, 1536}, {32755, 32714, 32682, 32620}, {235, 96, 62, 38},
        2600, 32748, 439, 72, 74, TC_COL_K2
    },
    /* 10 HANG DRUM — Authentic 4-mode handpan ratios (1 : 2 : 3 : 4.2) */
    {
        "HANG DRUM", TC_FAM_PLUCK, TOPO_MODAL_MALLET, WT_GLASS_BOW, WT_CHOIR_OOH,
        TC_AT_FILTER, 0, 42, 0, 0, 22, 1,
        64, 44, 64, 0,   16, 42, 76, 18,   0, 0, 0, 0,
        {256, 512, 768, 1075}, {32758, 32732, 32702, 32645}, {245, 132, 82, 54},
        2900, 32752, 433, 80, 84, TC_COL_K2
    },

    /* ===== ATMOS (11..15) ===== */
    /* 11 TAPE SWARM — PolyBLEP detuned analog tape pad + chorus + MPC pump */
    {
        "TAPE SWARM", TC_FAM_ATMOS, TOPO_ANALOG_BLEP, WT_WARM_SAW, WT_TAPE_STRINGS,
        TC_AT_FILTER, 0, 78, 0, 0, 44, 0,
        54, 76, 62, 54,  48, 28, 64, 22,   0, 0, 0, 0,
        {256, 256, 512, 768}, {32750, 32750, 32750, 32750}, {200, 170, 90, 45},
        210, 32752, 342, 76, 94, TC_COL_EMER
    },
    /* 12 CHOIR MIST — Morphing OOH <-> AAH vocal wavetable + lush chorus & hall */
    {
        "CHOIR MIST", TC_FAM_ATMOS, TOPO_WAVETABLE, WT_CHOIR_OOH, WT_CHOIR_AAH,
        TC_AT_BELLOWS, 0, 76, 0, 0, 28, 0,
        52, 58, 72, 12,  36, 22, 84, 24,   0, 0, 0, 0,
        {256, 384, 512, 768}, {32756, 32740, 32710, 32680}, {190, 120, 70, 40},
        130, 32756, 364, 82, 106, TC_COL_EMER
    },
    /* 13 TAPE STRINGS — Warm analog-tape string ensemble + heavy stereo chorus */
    {
        "TAPE STRINGS", TC_FAM_ATMOS, TOPO_WAVETABLE, WT_TAPE_STRINGS, WT_BOWED_CELLO,
        TC_AT_BELLOWS, 0, 88, 0, 0, 32, 0,
        58, 68, 66, 18,  28, 36, 76, 32,   0, 0, 0, 0,
        {256, 512, 768, 1024}, {32756, 32742, 32718, 32686}, {200, 130, 80, 40},
        165, 32754, 531, 80, 100, TC_COL_EMER
    },
    /* 14 VINYL ORGAN — Dusty slightly wobbly lo-fi combo organ pad */
    {
        "VINYL ORGAN", TC_FAM_ATMOS, TOPO_WAVETABLE, WT_VINYL_ORGAN, WT_PUMP_ORGAN,
        TC_AT_VIBRATO, 0, 72, 0, 0, 24, 0,
        50, 82, 64, 16,  30, 34, 72, 46,   0, 0, 0, 0,
        {256, 512, 768, 1024}, {32754, 32734, 32702, 32660}, {215, 118, 70, 40},
        260, 32748, 291, 76, 96, TC_COL_EMER
    },
    /* 15 DRONE GLASS — Slow-blooming glass bow <-> tine bell endless cloud */
    {
        "DRONE GLASS", TC_FAM_ATMOS, TOPO_WAVETABLE, WT_GLASS_BOW, WT_TINE_BELL,
        TC_AT_FILTER, 0, 60, 0, 0, 48, 0,
        48, 70, 86, 0,   38, 18, 88, 28,   0, 0, 1, 0,
        {256, 384, 512, 1024}, {32760, 32760, 32756, 32740}, {220, 160, 120, 60},
        76, 32761, 212, 94, 118, TC_COL_EMER
    },

    /* ===== BASS / LEAD (16..20) ===== */
    /* 16 DEEP PULSE — Saturated PolyBLEP sub/pulse bass + beat-synced filter groove */
    {
        "DEEP PULSE", TC_FAM_BASS, TOPO_ANALOG_BLEP, WT_WARM_SAW, WT_REESE_GRIT,
        TC_AT_FILTER, 44, 0, 0, 1, 120, 0,
        52, 38, 18, 46,  42, 62, 26, 8,    0, 0, 0, 0,
        {256, 128, 256, 512}, {32730, 32730, 32730, 32730}, {240, 220, 90, 30},
        1500, 32724, 201, 44, 50, TC_COL_K4
    },
    /* 17 REESE WARM — 3-osc detuned PolyBLEP Reese bass + silky glide & chorus */
    {
        "REESE WARM", TC_FAM_BASS, TOPO_ANALOG_BLEP, WT_REESE_GRIT, WT_WARM_SAW,
        TC_AT_FILTER, 56, 62, 0, 0, 90, 0,
        46, 74, 28, 36,  52, 32, 32, 16,   0, 0, 0, 0,
        {256, 128, 384, 512}, {32738, 32738, 32730, 32720}, {240, 200, 100, 40},
        1100, 32728, 346, 48, 56, TC_COL_K4
    },
    /* 18 LOFI LEAD — Warm PolyBLEP lead with glide & aftertouch vibrato */
    {
        "LOFI LEAD", TC_FAM_LEAD, TOPO_ANALOG_BLEP, WT_WARM_SAW, WT_SOFT_BRASS,
        TC_AT_VIBRATO, 68, 38, 0, 0, 22, 0,
        66, 60, 48, 0,   30, 54, 56, 40,   0, 0, 0, 0,
        {256, 512, 768, 1024}, {32744, 32720, 32690, 32640}, {240, 120, 60, 30},
        1350, 32736, 385, 70, 68, TC_COL_GOLD
    },
    /* 19 FLUTE LEAD — Airy solo flute lead with glide & aftertouch vibrato */
    {
        "FLUTE LEAD", TC_FAM_LEAD, TOPO_WAVETABLE, WT_AIR_FLUTE, WT_MELLO_FLUTE,
        TC_AT_VIBRATO, 62, 40, 0, 0, 12, 0,
        64, 52, 54, 0,   16, 48, 64, 48,   0, 0, 0, 0,
        {256, 512, 768, 1024}, {32750, 32726, 32690, 32640}, {235, 110, 56, 28},
        420, 32742, 234, 74, 82, TC_COL_GOLD
    },
    /* 20 BOWED CELLO — Expressive bowed cello wavetable + bellows pressure & glide */
    {
        "BOWED CELLO", TC_FAM_LEAD, TOPO_WAVETABLE, WT_BOWED_CELLO, WT_WARM_SAW,
        TC_AT_BELLOWS, 52, 48, 0, 0, 34, 0,
        56, 56, 60, 0,   24, 38, 72, 36,   0, 0, 0, 0,
        {256, 512, 768, 1024}, {32756, 32740, 32710, 32670}, {235, 130, 72, 40},
        180, 32752, 271, 78, 92, TC_COL_GOLD
    },

    /* ===== VOX (21..24) — Dual-Formant Vocal Chop Engine ===== */
    /* 21 ACTUAL VOX — Rhythmic airy vocal chops + DOT 1/8 delay & shimmer */
    {
        "ACTUAL VOX", TC_FAM_VOX, TOPO_VOCAL_CHOP, WT_CHOIR_AAH, WT_CHOIR_OOH,
        TC_AT_FILTER, 42, 54, 0, 1, 20, 0,
        64, 56, 52, 28,  22, 58, 62, 24,   0, 0, 1, TC_DLY_DOT8,
        {256, 512, 768, 1024}, {32750, 32724, 32686, 32630}, {240, 120, 60, 30},
        1800, 32732, 253, 74, 72, TC_COL_VERM
    },
    /* 22 BREATH CHOP — Intimate whispered vocal syllables + warm formant glide */
    {
        "BREATH CHOP", TC_FAM_VOX, TOPO_VOCAL_CHOP, WT_CHOIR_OOH, WT_AIR_FLUTE,
        TC_AT_FILTER, 68, 42, 0, 0, 12, 0,
        48, 46, 48, 0,   18, 86, 64, 28,   0, 0, 0, TC_DLY_QTR,
        {256, 512, 768, 1024}, {32752, 32720, 32670, 32620}, {235, 110, 56, 28},
        900, 32740, 212, 70, 78, TC_COL_VERM
    },
    /* 23 BURIAL HUM — Dark nocturnal vocal bed for DUSK & UK Garage */
    {
        "BURIAL HUM", TC_FAM_VOX, TOPO_VOCAL_CHOP, WT_CHOIR_OOH, WT_TAPE_STRINGS,
        TC_AT_BELLOWS, 56, 78, 0, 0, 68, 0,
        26, 64, 72, 24,  34, 44, 82, 20,   0, 0, 0, TC_DLY_OFF,
        {256, 384, 512, 768}, {32756, 32740, 32710, 32680}, {220, 140, 80, 40},
        160, 32756, 291, 84, 104, TC_COL_VERM
    },
    /* 24 SKY FORMANT — Bright floating vocal harmony + ping-pong shimmer */
    {
        "SKY FORMANT", TC_FAM_VOX, TOPO_VOCAL_CHOP, WT_CHOIR_AAH, WT_GLASS_BOW,
        TC_AT_BELLOWS, 38, 70, 0, 0, 16, 0,
        88, 54, 68, 0,   26, 42, 78, 32,   0, 0, 1, TC_DLY_PING,
        {256, 512, 768, 1024}, {32756, 32736, 32702, 32660}, {230, 130, 74, 38},
        420, 32752, 213, 82, 92, TC_COL_VERM
    },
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
    volatile uint8_t world;        /* 0..19 */
    volatile uint8_t view;         /* TC_VIEW_JAM / EDIT / SCENES */
    volatile uint8_t play_mode;    /* 0=SINGLE, 1=TRIAD, 2=OCT+5, 3=WIDE */
    volatile uint8_t key_root;     /* 0..11 */
    volatile uint8_t key_minor;    /* 0=MAJ, 1=MIN */
    volatile int8_t  octave;       /* -2..+2 */
    volatile uint8_t color;        /* K1 0..127 */
    volatile uint8_t alive;        /* K2 0..127 */
    volatile uint8_t cloud;        /* K3 0..127 */
    volatile uint8_t pump;         /* K4 0..127 */
    volatile uint8_t layer;        /* EDIT K1 0..127 (Layer/Bed) */
    volatile uint8_t mallet;       /* EDIT K2 0..127 (Char/Mallet/PWM) */
    volatile uint8_t hall;         /* EDIT K3 0..127 (FDN Studio Hall) */
    volatile uint8_t trem;         /* EDIT K4 0..127 (Motion/Tremolo) */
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
    volatile uint8_t loop_multi;   /* 1=MULTI (per-event timbre), 0=FOLLOW */
    volatile uint8_t groove_pat;   /* 0=OFF, 1..8 Pocket Groove Companion */
    volatile uint8_t groove_lvl;   /* 0..127 drum mix level */
    volatile uint8_t groove_fill;  /* 0=OFF, 1=4 BAR, 2=8 BAR auto turnaround fill */
    volatile uint8_t groove_playing; /* 0/1 active groove transport */
    volatile uint8_t swing;        /* 50..68% MPC-style swing (Groove + Arp) */
    volatile uint8_t scale_lock;   /* 0=OFF, 1=WHITE (white keys -> scale degrees I..vii) */
    volatile uint8_t theme_dusk;   /* 0=DAYLIGHT, 1=DUSK */
    volatile uint8_t master_tone;  /* 0=WARM, 1=STUDIO, 2=AIR */
    volatile uint8_t delay_mode;   /* 0=OFF, 1=DOT 1/8, 2=1/4, 3=PING */
    volatile uint8_t auto_sub;     /* 0=OFF, 1=-1 OCT mono sub in TRIAD/WIDE */
    volatile uint8_t stem_mute;    /* bit0=BASE, bit1=DUBS, bit2=DRUMS, bit3=ARP */
    volatile uint8_t perf_pad;     /* 0=OFF, 1..7 SP-404 master punch-in FX pad */
    volatile uint8_t space_mode;   /* 0=CLOUD, 1=TAPE (Blooper stereo tape looper) */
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
    volatile uint8_t hold_on;      /* 0/1 Smart Chord-Hold (OCT- + OCT+) */
    volatile uint32_t hold_key_mask; /* 27-bit mask of keys latched by HOLD */
    volatile uint8_t led_guide;    /* 0/1 27-LED live scale & loop guide */
    volatile uint8_t dust;         /* 0..127 smoothed breathing DUST intensity */
    volatile uint8_t dust_tgt;     /* 0..127 CC 34 / default target */
    volatile uint16_t dust_q8;     /* Q8 smoother state */
    volatile uint8_t cc_mutate_req;/* 0/1 request from CC 35 */
    volatile uint8_t build_held;   /* 1 while SEQ button held */
    volatile uint8_t last_knob;    /* 0..3 */
    volatile uint32_t last_knob_ms;/* active highlight timer */
    volatile uint8_t ui_dirty_cc;
    volatile uint8_t cc_world_req; /* 0 = none, 1..20 */
    volatile uint8_t cc_scene_req; /* 0 = none, 1..4 */
    volatile uint8_t scene_idx;    /* active scene 0..3 (A..D) */
    volatile uint8_t morph_active; /* 1 while 1-bar smooth morph runs */
    volatile uint32_t morph_pos;   /* samples elapsed */
    volatile uint32_t morph_len;   /* samples total (1 MPC bar, fallback 2s) */
    uint8_t morph_start[8];        /* color, alive, cloud, pump, layer, mallet, hall, trem */
    uint8_t morph_tgt[8];
    volatile int16_t at_q15;       /* combined smoothed aftertouch 0..32767 */
    volatile int16_t key_at_q15;
    volatile int16_t midi_at_q15;
    volatile int16_t build_q15;    /* effective 0..32767 (max of SEQ & CC25) */
    volatile int16_t build_cc_q15; /* CC 25 riser target */
    volatile int16_t save_fade_q15;/* 32767 normal, 0 during flash erase */
    volatile uint32_t master_q12;  /* MASTER pot level 0..4096 */
    char last_chord_str[16];
} tc_state_t;

static tc_state_t tc;

/* Lock-free main -> audio event queue */
enum {
    TC_EV_NONE = 0, TC_EV_KEY_ON, TC_EV_KEY_OFF, TC_EV_PANIC, TC_EV_WORLD_RESET,
    TC_EV_LOOP_REC_TAP, TC_EV_LOOP_CLEAR, TC_EV_LOOP_PLAY_TAP, TC_EV_ARP_TOGGLE,
    TC_EV_HOLD_TOGGLE, TC_EV_HOLD_OFF, TC_EV_LOOP_SLOT_TOGGLE, TC_EV_GROOVE_PLAY_TOGGLE,
    TC_EV_LOOP_UNDO, TC_EV_STEM_SYNC,
    TC_EV_TAPE_MODE_TOGGLE, TC_EV_TAPE_REC_TAP, TC_EV_TAPE_CLEAR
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
    uint8_t tape_cmd;      /* 0=none, 1=rec_tap, 2=clear, 3=mode_switch */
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
static int16_t tc_stem_g[4] = {32767, 32767, 32767, 32767}; /* click-free 6 ms stem-mute ramps */
static uint8_t tc_next_take_id;

/* Tape looper visualizer snapshot (read by Living Sound Aura) */
typedef struct {
    uint8_t  state;    /* 0=EMPTY, 1=ARM, 2=REC, 3=PLAY, 4=DUB */
    uint8_t  speed;    /* 0=1x, 1=0.5x, 2=2x */
    uint8_t  rev;      /* 0/1 */
    uint8_t  mode;     /* 0=CLOUD, 1=TAPE */
    uint16_t head_q12; /* 0..4095 normalized playhead angle */
} tc_tape_vis_t;
static volatile tc_tape_vis_t tc_tape_vis;

/* Visualizer grain snapshot (read by Living Sound Aura) */
typedef struct {
    uint8_t x;       /* 0..220 */
    uint8_t y;       /* 0..96 */
    uint8_t amp;     /* 0..127 */
    uint8_t tag;     /* 0=norm, 1=rev, 2=shm, 3=frz */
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
    uint8_t groove_pat;   /* 0=OFF, 1..8 */
    uint8_t groove_bpm;   /* 0=keep, 60..145 */
} tc_scene_t;

static const tc_scene_t TC_FACTORY_SCENES[4] = {
    /* A · CLN TRIAD: 01 FELT PIANO, clean dry diatonic triads, Beat OFF */
    {"CLN TRIAD", 0,  60, 14, 0,  0,   18, 28, 28, 0,   0, 0, TC_PLAY_TRIAD,  0, 0, 0, 0, 0},
    /* B · TINY GRV: 09 VIBRA TREM + ARP ROLL + Beat 04 TINY BRUSH @ 92 BPM */
    {"TINY GRV",  8,  68, 52, 54, 14,  24, 48, 62, 80,  1, 0, TC_PLAY_SINGLE, 0, 0, 1, 4, 92},
    /* C · GRG DROP: 11 TAPE SWARM + PUMP 65% + Beat 02 UK GARAGE @ 128 BPM */
    {"GRG DROP",  10, 56, 72, 48, 83,  48, 30, 56, 22,  0, 0, TC_PLAY_WIDE,   0, 0, 0, 2, 128},
    /* D · NGHT MST: 12 CHOIR MIST + lush Cloud & Hall wash, Beat OFF */
    {"NGHT MST",  11, 50, 62, 88, 12,  36, 22, 88, 24,  0, 1, TC_PLAY_WIDE,   1, 0, 1, 0, 0},
};

static tc_scene_t tc_scenes[4];

/* Persistent default record (stored in OBJ_SETTINGS) */
#define TC_PERSIST_MAGIC 0x54433631u /* "TC61" */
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
