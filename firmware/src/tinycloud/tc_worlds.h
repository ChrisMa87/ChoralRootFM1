/* SPDX-License-Identifier: GPL-3.0-only
 * TinyOS 3.1 — Sound-World Machine (M-VAVE FM-1)
 * 8 Curated Dual-Layer Sound Worlds, Daylight Ceramic Studio palette & shared state. */
#pragma once

#define TC_FS           44118u
#define TC_CTL          32u
#define TC_HALF_FRAMES  128u
#define TC_ARP_COUNT    5u
#define TC_NWORLDS      8u
#define TC_NVOICE       8u
#define TC_NGRAINS      8u
#define TC_CLOUD_N      65536u
#define TC_CLOUD_MASK   65535u
#define TC_PREAP_N      512u
#define TC_PREAP_MASK   511u
#define TC_FDN_N        3072u

enum { TC_PLAY_CHORD = 0, TC_PLAY_OCT5 = 1, TC_PLAY_SINGLE = 2, TC_PLAY_COUNT = 3 };
enum { TC_VIEW_JAM = 0, TC_VIEW_EDIT = 1, TC_VIEW_SCENES = 2 };
enum { TC_SRC_LIVE = 0, TC_SRC_LOOP = 1, TC_SRC_ARP = 2, TC_SRC_MIDI = 3 };

/* TinyOS Signature Palette: Daylight Ceramic Studio (RGB565) */
#define TC_COL_BG       RGB(244, 240, 232) /* #F4F0E8 Warm Studio Paper / Ceramic */
#define TC_COL_CARD     RGB(230, 223, 211) /* #E6DFD3 Soft Sand Card */
#define TC_COL_WELL     RGB(236, 230, 219) /* Subtle Aura Well */
#define TC_COL_BDR      RGB(209, 200, 184) /* #D1C8B8 Fine Hairline */
#define TC_COL_INK      RGB(28, 31, 36)    /* #1C1F24 Graphite Ink */
#define TC_COL_STONE    RGB(110, 105, 96)  /* #6E6960 Warm Stone Gray */
#define TC_COL_MUTED    RGB(156, 148, 136) /* Soft Track / Inactive */
#define TC_COL_K1       RGB(45, 106, 159)  /* #2D6A9F Steel Blue  (K1) */
#define TC_COL_K2       RGB(212, 101, 47)  /* #D4652F Terracotta  (K2) */
#define TC_COL_K3       RGB(59, 62, 69)    /* #3B3E45 Charcoal    (K3) */
#define TC_COL_K4       RGB(47, 133, 90)   /* #2F855A Sage Green  (K4) */
#define TC_COL_VERM     RGB(200, 75, 49)   /* #C84B31 Signal Vermilion (REC/BUILD/STOP) */
#define TC_COL_EMER     RGB(31, 122, 90)   /* #1F7A5A Deep Emerald ([EXT]) */
#define TC_COL_GOLD     RGB(198, 139, 44)  /* #C68B2C Soft Gold (FREEZE/SHIMMER) */
#define TC_COL_CREAM    RGB(250, 247, 240) /* Text on saturated chip */

/* Curated Sound-World descriptor (8 Dual-Layer Worlds) */
typedef struct {
    const char *name;
    uint8_t mosaic;           /* 1 = beat-synced micro-loop mosaic */
    uint8_t formant_choir;    /* 1 = 2-band vocal formant resonator in Layer B */
    uint8_t groove;           /* 1 = beat-synced filter pulse (DEEP PULSE) */
    uint8_t sub_lvl;          /* Layer B sub-octave level 0..127 */
    uint8_t keyoff_thump;     /* 1 = tactile felt/wood key-off damper thump */
    uint8_t def_color;        /* K1 COLOR 0..127 */
    uint8_t def_alive;        /* K2 ALIVE 0..127 */
    uint8_t def_cloud;        /* K3 CLOUD 0..127 */
    uint8_t def_pump;         /* K4 PUMP  0..127 */
    uint8_t def_layer;        /* EDIT K1 LAYER  0..127 (0=Modal A, 127=Bed B) */
    uint8_t def_mallet;       /* EDIT K2 MALLET 0..127 (0=felt, 127=glass) */
    uint8_t def_hall;         /* EDIT K3 HALL   0..127 (FDN Studio Hall) */
    uint8_t def_trem;         /* EDIT K4 TREM   0..127 (Vibraphone motor tremolo) */
    uint8_t def_frz;          /* default Freeze switch */
    uint8_t def_rev;          /* default Reverse switch */
    uint8_t def_shm;          /* default Shimmer switch */
    uint16_t mode_ratio[3];   /* Modal ratios in Q8 (256 = 1.0x) */
    uint16_t mode_decay[3];   /* Modal decay Q15 base (32500..32762) */
    uint16_t mode_gain[3];    /* Modal relative mix Q8 */
    uint16_t env_atk;         /* Attack rate Q15 per sample (larger = faster) */
    uint16_t env_rel;         /* Release coeff Q15 (closer to 32767 = longer) */
    uint8_t fb_base;          /* Cloud feedback base 0..127 */
    uint8_t grain_ms;         /* Base grain duration (x 4 ms) */
    uint16_t accent;          /* RGB565 world accent color */
} tc_world_t;

static const tc_world_t TC_WORLDS[TC_NWORLDS] = {
    /* 1. FELT CLOUD — Felt hammer piano + warm pad bed + wide cloud & hall */
    {
        "FELT CLOUD", 0, 0, 0, 32, 1,
        56, 44, 78, 0,
        36, 22, 74, 14,   0, 0, 0,
        {256, 512, 770}, {32752, 32724, 32668}, {240, 120, 48},
        900, 32746, 84, 86, TC_COL_K1
    },
    /* 2. MICRO MOSAIC — Wood mallet + beat-synced 1/8 & 1/16 stereo loops */
    {
        "MICRO MOSAIC", 1, 0, 0, 18, 0,
        74, 62, 76, 18,
        24, 64, 58, 12,   0, 0, 0,
        {256, 706, 1029}, {32710, 32615, 32512}, {220, 140, 74},
        4200, 32708, 76, 42, TC_COL_K2
    },
    /* 3. VIBRA TREM — Warm vibraphone bar + motor tremolo + shimmer halo */
    {
        "VIBRA TREM", 0, 0, 0, 24, 1,
        68, 52, 62, 0,
        28, 48, 70, 78,   0, 0, 1,
        {256, 1024, 768}, {32755, 32712, 32682}, {235, 96, 62},
        2400, 32748, 72, 74, TC_COL_GOLD
    },
    /* 4. TAPE SWARM — Wide detuned analog tape pad + hiss + MPC pump */
    {
        "TAPE SWARM", 0, 0, 0, 48, 0,
        54, 76, 66, 58,
        112, 26, 66, 20,  0, 0, 0,
        {256, 256, 512}, {32750, 32750, 32750}, {200, 170, 90},
        220, 32752, 74, 92, TC_COL_K3
    },
    /* 5. CHOIR MIST — Soft warm 2-band vocal formant choir + silky FDN hall */
    {
        "CHOIR MIST", 0, 1, 0, 28, 0,
        52, 58, 72, 14,
        118, 18, 88, 22,  0, 0, 0,
        {256, 384, 512}, {32756, 32740, 32710}, {190, 120, 70},
        130, 32756, 80, 104, TC_COL_EMER
    },
    /* 6. GLASS PLUCK — Organic harp/glass resonance + wide reverse cloud */
    {
        "GLASS PLUCK", 0, 0, 0, 0, 1,
        84, 48, 82, 0,
        18, 108, 76, 10,  0, 1, 1,
        {256, 512, 1019}, {32748, 32720, 32674}, {210, 152, 114},
        3900, 32732, 86, 72, TC_COL_K1
    },
    /* 7. DRONE FREEZE — Slow-blooming harmonic bed for endless freeze */
    {
        "DRONE FREEZE", 0, 1, 0, 62, 0,
        46, 70, 90, 0,
        104, 16, 92, 28,  0, 0, 0,
        {256, 384, 512}, {32760, 32760, 32760}, {220, 160, 120},
        72, 32761, 96, 118, TC_COL_GOLD
    },
    /* 8. DEEP PULSE — Saturated tape sub/bass + beat-synced filter groove */
    {
        "DEEP PULSE", 0, 0, 1, 118, 0,
        52, 42, 26, 48,
        108, 40, 34, 8,   0, 0, 0,
        {256, 128, 256}, {32730, 32730, 32730}, {240, 220, 90},
        1500, 32724, 46, 52, TC_COL_K4
    },
};

/* Scale tables & note names */
static const uint8_t TC_SCALE_MAJ[7] = {0, 2, 4, 5, 7, 9, 11};
static const uint8_t TC_SCALE_MIN[7] = {0, 2, 3, 5, 7, 8, 10};
static const char *const TC_NOTE_NAMES[12] = {
    "C", "C#", "D", "Eb", "E", "F", "F#", "G", "Ab", "A", "Bb", "B"
};
static const char *const TC_PLAY_NAMES[TC_PLAY_COUNT] = {"CHORD", "OCT+5", "SINGLE"};

/* Shared live instrument state */
typedef struct {
    volatile uint8_t world;        /* 0..7 */
    volatile uint8_t view;         /* TC_VIEW_JAM / EDIT / SCENES */
    volatile uint8_t play_mode;    /* 0=CHORD, 1=OCT+5, 2=SINGLE */
    volatile uint8_t key_root;     /* 0..11 */
    volatile uint8_t key_minor;    /* 0=MAJ, 1=MIN */
    volatile int8_t  octave;       /* -2..+2 */
    volatile uint8_t color;        /* K1 0..127 */
    volatile uint8_t alive;        /* K2 0..127 */
    volatile uint8_t cloud;        /* K3 0..127 */
    volatile uint8_t pump;         /* K4 0..127 */
    volatile uint8_t layer;        /* EDIT K1 0..127 (Modal A <-> Bed B) */
    volatile uint8_t mallet;       /* EDIT K2 0..127 (Felt <-> Glass) */
    volatile uint8_t hall;         /* EDIT K3 0..127 (FDN Studio Hall) */
    volatile uint8_t trem;         /* EDIT K4 0..127 (Motor Tremolo) */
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
    volatile uint8_t cc_world_req; /* 0 = none, 1..8 */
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
    TC_EV_HOLD_TOGGLE, TC_EV_HOLD_OFF, TC_EV_LOOP_SLOT_TOGGLE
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
    uint8_t freeze;
    uint8_t reverse;
    uint8_t shimmer;
    uint8_t tape_stop;
    uint8_t subdiv_trig;
    uint8_t ext_playing;
    uint8_t dust;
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
    uint8_t rsv;
} tc_scene_t;

static const tc_scene_t TC_FACTORY_SCENES[4] = {
    /* A · INTIMATE: FELT CLOUD, soft mallet, lush hall, no pump */
    {"INTIMATE", 0, 56, 44, 78, 0,   36, 22, 74, 14,  0, 0, TC_PLAY_CHORD, 0, 0, 0, 0},
    /* B · ROLLING: VIBRA TREM + ARP ROLL ON + warm shimmer halo */
    {"ROLLING",  2, 68, 54, 64, 24,  28, 48, 70, 78,  1, 0, TC_PLAY_CHORD, 0, 0, 1, 0},
    /* C · DROP PUMP: TAPE SWARM + bold MPC quarter-note pump */
    {"DROP PUMP",3, 60, 76, 68, 86,  112,26, 72, 20,  0, 0, TC_PLAY_CHORD, 0, 0, 0, 0},
    /* D · MIST FREEZE: CHOIR MIST + cloud/shimmer/freeze wash */
    {"MIST FRZ", 4, 50, 62, 92, 12,  118,18, 92, 24,  0, 1, TC_PLAY_CHORD, 1, 0, 1, 0},
};

static tc_scene_t tc_scenes[4];

/* Persistent default record (stored in OBJ_SETTINGS) */
#define TC_PERSIST_MAGIC 0x54433334u /* "TC34" */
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
    uint8_t led_guide, dust;
    tc_scene_t scenes[4];
} tc_persist_t;

/* Forward declarations */
static void tc_synth_midi_note(uint8_t note, uint8_t vel);
static void tc_synth_all_off(void);
static void tc_synth_all_off_src(uint8_t src_mask);
static void tc_synth_note_on_src(uint8_t note, uint8_t vel, uint8_t src);
static void tc_synth_note_off_src(uint8_t note, uint8_t src);
static void tc_synth_key_down(uint8_t key, uint8_t vel);
static void tc_synth_key_up(uint8_t key);
static void tc_looper_rec_note(uint8_t note, uint8_t vel, int is_on);
static void tc_looper_rec_tap(void);
static void tc_looper_clear(void);
static void tc_looper_play_tap(void);
static void tc_looper_slot_toggle(void);
static void tc_synth_hold_toggle(void);
static void tc_synth_hold_off(void);
static void tc_arp_set_chord(const uint8_t *notes, uint8_t vel, uint8_t n);
static void tc_arp_clear(void);
static void tc_apply_world_defaults(uint8_t w);
static void tc_scene_trigger(uint8_t idx);
