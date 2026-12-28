/* SPDX-License-Identifier: GPL-3.0-only
 * TinyOS 3.0 — Sound-World Machine (M-VAVE FM-1)
 * Curated Sound Worlds, Warm-Studio palette, shared state & lock-free queues. */
#pragma once

#define TC_FS           44118u
#define TC_CTL          32u
#define TC_HALF_FRAMES  128u
#define TC_NWORLDS      6u
#define TC_NVOICE       6u
#define TC_NGRAINS      8u
#define TC_CLOUD_N      65536u
#define TC_CLOUD_MASK   65535u
#define TC_DIFF_N       1024u
#define TC_DIFF_MASK    1023u

enum { TC_ENG_MODAL = 0, TC_ENG_SWARM = 1 };
enum { TC_PLAY_CHORD = 0, TC_PLAY_OCT5 = 1, TC_PLAY_SINGLE = 2, TC_PLAY_COUNT = 3 };

/* Warm-Studio RGB565 Palette (Zero-Menu Cockpit) */
#define TC_COL_BG       RGB(15, 16, 19)    /* #0F1013 Anthracite */
#define TC_COL_CARD     RGB(25, 27, 33)    /* Elevated dark card */
#define TC_COL_BDR      RGB(43, 47, 58)    /* Subtle hairline */
#define TC_COL_STAGE    RGB(19, 21, 26)    /* Visualizer well */
#define TC_COL_CREAM    RGB(243, 237, 226) /* #F3EDE2 Warm cream */
#define TC_COL_MUTED    RGB(139, 136, 130) /* Secondary text */
#define TC_COL_DIM      RGB(72, 74, 82)    /* Inactive text/track */
#define TC_COL_K1       RGB(78, 168, 255)  /* K1 Blue  — COLOR */
#define TC_COL_K2       RGB(255, 148, 66)  /* K2 Orange — ALIVE */
#define TC_COL_K3       RGB(239, 234, 224) /* K3 White — CLOUD */
#define TC_COL_K4       RGB(76, 217, 123)  /* K4 Green — PUMP */
#define TC_COL_FRZ      RGB(110, 198, 255) /* Freeze ice-blue */
#define TC_COL_REV      RGB(255, 148, 66)  /* Reverse amber */
#define TC_COL_SHM      RGB(224, 170, 255) /* Shimmer violet */
#define TC_COL_STP      RGB(255, 90, 95)   /* Tape Stop red */
#define TC_COL_EXT      RGB(76, 217, 123)  /* EXT clock green */

/* Curated Sound-World descriptor */
typedef struct {
    const char *name;
    uint8_t engine;           /* TC_ENG_MODAL or TC_ENG_SWARM */
    uint8_t mosaic;           /* 1 = beat-synced micro-loop mosaic */
    uint8_t def_color;        /* K1 0..127 */
    uint8_t def_alive;        /* K2 0..127 */
    uint8_t def_cloud;        /* K3 0..127 */
    uint8_t def_pump;         /* K4 0..127 */
    uint8_t def_frz;          /* default Freeze switch */
    uint8_t def_rev;          /* default Reverse switch */
    uint8_t def_shm;          /* default Shimmer switch */
    uint16_t mode_ratio[3];   /* Modal ratios in Q8 (256 = 1.0x) */
    uint16_t mode_decay[3];   /* Modal decay Q15 base (32500..32762) */
    uint16_t mode_gain[3];    /* Modal relative mix Q8 */
    uint16_t env_atk;         /* Attack rate Q15 per sample (larger = faster) */
    uint16_t env_rel;         /* Release coeff Q15 (closer to 32767 = longer) */
    uint8_t sub_lvl;          /* Swarm sub-octave level 0..127 */
    uint8_t groove;           /* 1 = beat-synced filter pulse (DEEP PULSE) */
    uint8_t exc_noise;        /* Modal exciter noise blend 0..127 */
    uint8_t fb_base;          /* Cloud feedback base 0..127 */
    uint8_t grain_ms;         /* Base grain duration (x 4 ms) */
    uint16_t accent;          /* RGB565 world accent color */
} tc_world_t;

static const tc_world_t TC_WORLDS[TC_NWORLDS] = {
    /* 1. FELT CLOUD: soft modal felt resonator + lush stereo wash */
    {
        "FELT CLOUD", TC_ENG_MODAL, 0,
        58, 45, 82, 0,  0, 0, 0,
        {256, 512, 770}, {32752, 32722, 32660}, {240, 120, 48},
        800, 32746, 0, 0, 38, 86, 85, TC_COL_K1
    },
    /* 2. MICRO MOSAIC: wooden pluck + beat-synced 1/8 & 1/16 stereo loops */
    {
        "MICRO MOSAIC", TC_ENG_MODAL, 1,
        72, 60, 78, 20,  0, 0, 0,
        {256, 706, 1029}, {32708, 32610, 32510}, {220, 140, 72},
        4096, 32705, 0, 0, 76, 78, 42, TC_COL_K2
    },
    /* 3. TAPE SWARM: detuned analog tape pad + hiss + MPC pump */
    {
        "TAPE SWARM", TC_ENG_SWARM, 0,
        54, 72, 64, 55,  0, 0, 0,
        {256, 256, 512}, {32750, 32750, 32750}, {200, 180, 100},
        220, 32752, 42, 0, 24, 74, 90, TC_COL_K3
    },
    /* 4. GLASS PLUCK: crystalline glass strike + reverse shimmer echo */
    {
        "GLASS PLUCK", TC_ENG_MODAL, 0,
        84, 48, 80, 0,  0, 1, 1,
        {256, 512, 1019}, {32748, 32718, 32670}, {210, 150, 110},
        3600, 32732, 0, 0, 56, 88, 72, TC_COL_SHM
    },
    /* 5. DRONE FREEZE: slow harmonic swarm made for endless freeze */
    {
        "DRONE FREEZE", TC_ENG_SWARM, 0,
        48, 68, 90, 0,  0, 0, 0,
        {256, 384, 512}, {32760, 32760, 32760}, {220, 160, 120},
        72, 32761, 64, 0, 18, 98, 120, TC_COL_FRZ
    },
    /* 6. DEEP PULSE: saturated tape sub/bass + beat-synced filter groove */
    {
        "DEEP PULSE", TC_ENG_SWARM, 0,
        52, 42, 28, 45,  0, 0, 0,
        {256, 128, 256}, {32730, 32730, 32730}, {240, 220, 90},
        1400, 32724, 116, 1, 16, 48, 52, TC_COL_K4
    },
};

/* Scale tables & note names */
static const uint8_t TC_SCALE_MAJ[7] = {0, 2, 4, 5, 7, 9, 11};
static const uint8_t TC_SCALE_MIN[7] = {0, 2, 3, 5, 7, 8, 10};
static const char *const TC_NOTE_NAMES[12] = {
    "C", "C#", "D", "Eb", "E", "F", "F#", "G", "Ab", "A", "Bb", "B"
};
static const char *const TC_PLAY_NAMES[TC_PLAY_COUNT] = {"CHORD", "OCT+5", "SINGLE"};

/* Shared live instrument state (written by UI & MIDI CC, read by audio ISR) */
typedef struct {
    volatile uint8_t world;        /* 0..5 */
    volatile uint8_t play_mode;    /* 0=CHORD, 1=OCT+5, 2=SINGLE */
    volatile uint8_t key_root;     /* 0..11 */
    volatile uint8_t key_minor;    /* 0=MAJ, 1=MIN */
    volatile int8_t  octave;       /* -2..+2 */
    volatile uint8_t color;        /* K1 0..127 */
    volatile uint8_t alive;        /* K2 0..127 */
    volatile uint8_t cloud;        /* K3 0..127 */
    volatile uint8_t pump;         /* K4 0..127 */
    volatile uint8_t freeze;       /* 0/1 */
    volatile uint8_t reverse;      /* 0/1 */
    volatile uint8_t shimmer;      /* 0/1 */
    volatile uint8_t tape_stop;    /* 0/1 momentary hold */
    volatile uint8_t midi_ch;      /* 0=OMNI, 1..16 */
    volatile uint8_t clk_force_int;/* 0=AUTO (EXT->INT), 1=INT */
    volatile uint8_t int_bpm;      /* 60..180 */
    volatile uint8_t ui_dirty_cc;  /* bumped by MIDI CC/world changes */
    volatile uint8_t cc_world_req; /* 0 = none, 1..6 = switch world in main loop */
    volatile int16_t at_q15;       /* combined smoothed aftertouch 0..32767 */
    volatile int16_t key_at_q15;   /* panel aftertouch (F3..C5) */
    volatile int16_t midi_at_q15;  /* MIDI channel pressure */
    volatile uint32_t master_q12;  /* MASTER pot level 0..4096 */
    volatile uint8_t held_mask_lo; /* active indicator */
    char last_chord_str[16];       /* shown big in middle stage */
} tc_state_t;

static tc_state_t tc;

/* Lock-free main -> audio event queue for panel keys and resets */
enum { TC_EV_NONE = 0, TC_EV_KEY_ON, TC_EV_KEY_OFF, TC_EV_PANIC, TC_EV_WORLD_RESET };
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

/* POD snapshot passed from Core 0 to Core 1 before each cloud render block */
typedef struct {
    uint8_t world;
    uint8_t color;
    uint8_t alive;
    uint8_t cloud;
    uint8_t pump;
    uint8_t freeze;
    uint8_t reverse;
    uint8_t shimmer;
    uint8_t tape_stop;
    uint8_t subdiv_trig;
    uint8_t ext_playing;
    uint8_t pad;
    int16_t at_q15;
    int16_t pad2;
    uint32_t phase_q16;
    uint32_t beat_samples;
} tc_c1_job_t;

static tc_c1_job_t tc_c1_job;
static int16_t tc_dry_prev[2][TC_CTL];   /* written by Core 0 prev block, read by Core 1 */
static int16_t tc_dry_cur[2][TC_CTL];    /* written by Core 0 cur block */
static int16_t tc_wet_out[2][TC_CTL];    /* written by Core 1, read by Core 0 after join */
static volatile int16_t tc_pump_gain_q15 = 32767;
static volatile int16_t tc_tape_speed_q12 = 4096;

/* Visualizer grain snapshot (read by UI) */
typedef struct {
    uint8_t x;       /* 0..220 inside visualizer box */
    uint8_t y;       /* 0..56 */
    uint8_t amp;     /* 0..127 */
    uint8_t tag;     /* 0=norm, 1=rev, 2=shm, 3=frz */
} tc_gvis_t;
static volatile tc_gvis_t tc_grain_vis[TC_NGRAINS];

/* Persistent default record (stored in OBJ_SETTINGS) */
#define TC_PERSIST_MAGIC 0x54433330u /* "TC30" */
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
    uint8_t color;
    uint8_t alive;
    uint8_t cloud;
    uint8_t pump;
    uint8_t rsv[4];
} tc_persist_t;

/* Forward declarations across tinycloud modules */
static void tc_synth_midi_note(uint8_t note, uint8_t vel);
static void tc_synth_all_off(void);
static void tc_synth_key_down(uint8_t key, uint8_t vel);
static void tc_synth_key_up(uint8_t key);
static void tc_apply_world_defaults(uint8_t w);
