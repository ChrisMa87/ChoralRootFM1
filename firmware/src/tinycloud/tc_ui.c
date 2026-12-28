/* SPDX-License-Identifier: GPL-3.0-only
 * TinyOS 3.0 — Zero-Menu One-Screen Cockpit (240x240 RGB565) & Hardware Input */

static struct {
    uint32_t prev_notes;
    uint32_t prev_btns;
    uint32_t note_t0[27];       /* press timestamp for velocity settling */
    uint8_t  note_wait[27];     /* 1 = waiting for cr_sense_take */
    uint8_t  note_sent[27];     /* 1 = key-on already pushed */
    uint32_t glo_t0;
    uint8_t  glo_hold;          /* 1 = GLO held >= 400 ms (system bar visible) */
    uint32_t save_t0;
    uint8_t  save_done;
    uint32_t last_at_ms;
    uint32_t toast_until;
    char     toast[24];
    uint32_t dirty;
} tc_ui;

static void tc_toast(const char *msg)
{
    str_cpy(tc_ui.toast, msg, sizeof tc_ui.toast);
    tc_ui.toast_until = fm1_ms + 1100u;
    tc_ui.dirty = 1;
}

static void tc_apply_world_defaults(uint8_t widx)
{
    if (widx >= TC_NWORLDS) widx = 0;
    const tc_world_t *w = &TC_WORLDS[widx];
    tc.world   = widx;
    tc.color   = w->def_color;
    tc.alive   = w->def_alive;
    tc.cloud   = w->def_cloud;
    tc.pump    = w->def_pump;
    tc.freeze  = w->def_frz;
    tc.reverse = w->def_rev;
    tc.shimmer = w->def_shm;
    tc.tape_stop = 0;
    tc_ui.dirty = 1;
}

static void tc_settings_load(void)
{
    tc_persist_t p;
    if (flash_ok && !cr_safe && st_load(OBJ_SETTINGS, &p, sizeof p) == (int)sizeof p &&
        p.magic == TC_PERSIST_MAGIC && p.world < TC_NWORLDS && p.play_mode < TC_PLAY_COUNT &&
        p.key_root < 12u && p.key_minor <= 1u && p.octave >= -2 && p.octave <= 2 &&
        p.midi_ch <= 16u && p.int_bpm >= 60u && p.int_bpm <= 180u) {
        tc.world = p.world;
        tc.play_mode = p.play_mode;
        tc.key_root = p.key_root;
        tc.key_minor = p.key_minor;
        tc.octave = p.octave;
        tc.midi_ch = p.midi_ch;
        tc.clk_force_int = p.clk_force_int & 1u;
        tc.int_bpm = p.int_bpm;
        tc.color = p.color <= 127u ? p.color : TC_WORLDS[p.world].def_color;
        tc.alive = p.alive <= 127u ? p.alive : TC_WORLDS[p.world].def_alive;
        tc.cloud = p.cloud <= 127u ? p.cloud : TC_WORLDS[p.world].def_cloud;
        tc.pump  = p.pump  <= 127u ? p.pump  : TC_WORLDS[p.world].def_pump;
        tc_clock_set_int_bpm(tc.int_bpm);
        return;
    }
    tc.play_mode = TC_PLAY_CHORD;
    tc.key_root = 0;  /* C */
    tc.key_minor = 1; /* MIN */
    tc.octave = 0;
    tc.midi_ch = 0;   /* OMNI */
    tc.clk_force_int = 0;
    tc.int_bpm = 120;
    tc_apply_world_defaults(0); /* FELT CLOUD */
}

static void tc_settings_save(void)
{
    tc_persist_t p;
    if (!flash_ok || cr_safe) {
        tc_toast("NO FLASH");
        return;
    }
    memset(&p, 0, sizeof p);
    p.magic = TC_PERSIST_MAGIC;
    p.world = tc.world;
    p.play_mode = tc.play_mode;
    p.key_root = tc.key_root;
    p.key_minor = tc.key_minor;
    p.octave = tc.octave;
    p.midi_ch = tc.midi_ch;
    p.clk_force_int = tc.clk_force_int;
    p.int_bpm = tc.int_bpm;
    p.color = tc.color;
    p.alive = tc.alive;
    p.cloud = tc.cloud;
    p.pump  = tc.pump;
    st_why = ST_WHY_GSAVE;
    if (st_save(OBJ_SETTINGS, &p, sizeof p) == 0)
        tc_toast("DEFAULT SAVED");
    else
        tc_toast("SAVE ERR");
}

static void tc_ui_input(void)
{
    uint32_t rel = 0;
    uint32_t pressed = fm1_input_edges(&rel);
    uint32_t cur_btns = fm1_in.buttons;
    uint32_t cur_notes = fm1_in.notes;
    uint32_t k, b;

    /* Handle MIDI CC world change request from audio ISR */
    if (tc.cc_world_req) {
        uint8_t wr = (uint8_t)(tc.cc_world_req - 1u);
        tc.cc_world_req = 0;
        tc_apply_world_defaults(wr);
    }

    /* Hold GLO (~400 ms) reveals single system strip */
    uint32_t m_glo = 1u << panel.btn[B_GLO];
    if (cur_btns & m_glo) {
        if (!tc_ui.glo_t0) tc_ui.glo_t0 = fm1_ms | 1u;
        if (fm1_ms - tc_ui.glo_t0 >= 400u)
            tc_ui.glo_hold = 1;
    } else {
        tc_ui.glo_t0 = 0;
        tc_ui.glo_hold = 0;
    }

    /* Hold SAVE (~500 ms) saves default state */
    uint32_t m_save = 1u << panel.btn[B_SAVE];
    if (cur_btns & m_save) {
        if (!tc_ui.save_t0) { tc_ui.save_t0 = fm1_ms | 1u; tc_ui.save_done = 0; }
        if (!tc_ui.save_done && fm1_ms - tc_ui.save_t0 >= 500u) {
            tc_ui.save_done = 1;
            tc_settings_save();
        }
    } else {
        tc_ui.save_t0 = 0;
        tc_ui.save_done = 0;
    }

    /* Fixed performance buttons */
    for (b = 0; b < NB; b++) {
        uint32_t mask = 1u << panel.btn[b];
        if (pressed & mask) {
            switch (b) {
            case B_FX:  tc.freeze  ^= 1u; tc_ui.dirty = 1; break;
            case B_SCL: tc.reverse ^= 1u; tc_ui.dirty = 1; break;
            case B_ENV: tc.shimmer ^= 1u; tc_ui.dirty = 1; break;
            case B_OCTDN:
                if (tc.octave > -2) { tc.octave--; tc_ui.dirty = 1; }
                break;
            case B_OCTUP:
                if (tc.octave < 2) { tc.octave++; tc_ui.dirty = 1; }
                break;
            case B_HOME:
                tc_apply_world_defaults(tc.world);
                tc_ev_push(TC_EV_WORLD_RESET, 0, 0);
                tc_toast("WORLD RESET");
                break;
            default: break;
            }
        }
    }
    /* LFO = Momentary-Hold TAPE STOP */
    tc.tape_stop = (cur_btns & (1u << panel.btn[B_LFO])) != 0u;

    /* Encoders (fixed, never context-switching except GLO system strip) */
    int32_t e_pre = panel_enc(EN_PRESET);
    int32_t e_alg = panel_enc(EN_ALGO);
    int32_t e_sel = panel_enc(EN_SELECT);
    int32_t e_k1  = panel_enc(EN_K1);
    int32_t e_k2  = panel_enc(EN_K2);
    int32_t e_k3  = panel_enc(EN_K3);
    int32_t e_k4  = panel_enc(EN_K4);

    if (tc_ui.glo_hold) {
        if (e_sel) {
            int32_t ch = (int32_t)tc.midi_ch + e_sel;
            while (ch < 0) ch += 17;
            while (ch > 16) ch -= 17;
            tc.midi_ch = (uint8_t)ch;
            tc_ui.dirty = 1;
        }
        if (e_alg) {
            tc.clk_force_int ^= 1u;
            if (tc.clk_force_int) tc_clock_set_int_bpm(tc.int_bpm);
            tc_ui.dirty = 1;
        }
        if (e_k1) {
            tc_clock_set_int_bpm((uint32_t)((int32_t)tc.int_bpm + e_k1));
            tc_ui.dirty = 1;
        }
    } else {
        if (e_pre) {
            int32_t w = (int32_t)tc.world + e_pre;
            while (w < 0) w += (int32_t)TC_NWORLDS;
            while (w >= (int32_t)TC_NWORLDS) w -= (int32_t)TC_NWORLDS;
            tc_apply_world_defaults((uint8_t)w);
        }
        if (e_alg) {
            int32_t m = (int32_t)tc.play_mode + e_alg;
            while (m < 0) m += (int32_t)TC_PLAY_COUNT;
            while (m >= (int32_t)TC_PLAY_COUNT) m -= (int32_t)TC_PLAY_COUNT;
            tc.play_mode = (uint8_t)m;
            tc_ui.dirty = 1;
        }
        if (e_sel) {
            int32_t ks = (int32_t)tc.key_root + ((int32_t)tc.key_minor * 12) + e_sel;
            while (ks < 0) ks += 24;
            while (ks >= 24) ks -= 24;
            tc.key_root = (uint8_t)(ks % 12);
            tc.key_minor = (uint8_t)(ks >= 12 ? 1 : 0);
            tc_ui.dirty = 1;
        }
        if (e_k1) {
            int32_t v = (int32_t)tc.color + e_k1 * 4;
            tc.color = (uint8_t)(v < 0 ? 0 : (v > 127 ? 127 : v));
            tc_ui.dirty = 1;
        }
        if (e_k2) {
            int32_t v = (int32_t)tc.alive + e_k2 * 4;
            tc.alive = (uint8_t)(v < 0 ? 0 : (v > 127 ? 127 : v));
            tc_ui.dirty = 1;
        }
        if (e_k3) {
            int32_t v = (int32_t)tc.cloud + e_k3 * 4;
            tc.cloud = (uint8_t)(v < 0 ? 0 : (v > 127 ? 127 : v));
            tc_ui.dirty = 1;
        }
        if (e_k4) {
            int32_t v = (int32_t)tc.pump + e_k4 * 4;
            tc.pump = (uint8_t)(v < 0 ? 0 : (v > 127 ? 127 : v));
            tc_ui.dirty = 1;
        }
    }

    /* 27-Key Scanner (F3..G5) with cr_sense.c velocity */
    uint32_t rise = cur_notes & ~tc_ui.prev_notes;
    uint32_t fall = ~cur_notes & tc_ui.prev_notes;
    tc_ui.prev_notes = cur_notes;

    for (k = 0; k < 27u; k++) {
        uint32_t bit = 1u << k;
        if (rise & bit) {
            tc_ui.note_wait[k] = 1;
            tc_ui.note_sent[k] = 0;
            tc_ui.note_t0[k] = fm1_ms;
        }
        if (tc_ui.note_wait[k] && !tc_ui.note_sent[k]) {
            uint32_t vel = cr_sense_take(k);
            if (vel || (fm1_ms - tc_ui.note_t0[k] >= 14u)) {
                cr_sense_land[k] = 0;
                tc_ui.note_wait[k] = 0;
                tc_ui.note_sent[k] = 1;
                tc_ev_push(TC_EV_KEY_ON, (uint8_t)k, (uint8_t)(vel ? vel : 96u));
            }
        }
        if (fall & bit) {
            tc_ui.note_wait[k] = 0;
            if (tc_ui.note_sent[k]) {
                tc_ui.note_sent[k] = 0;
                tc_ev_push(TC_EV_KEY_OFF, (uint8_t)k, 0);
            }
        }
    }

    /* Aftertouch (F3..C5, bits 0x000FFFFF) polled every 5 ms */
    if (fm1_ms - tc_ui.last_at_ms >= 5u) {
        tc_ui.last_at_ms = fm1_ms;
        cr_sense_pressure_poll(fm1_ms, 0u);
        uint8_t mx = 0;
        for (k = 0; k < 20u; k++) {
            if ((cur_notes & (1u << k)) && cr_sense_at[k] > mx)
                mx = cr_sense_at[k];
        }
        int32_t target_at = ((int32_t)mx * 32767) / 127;
        tc.key_at_q15 = (int16_t)(tc.key_at_q15 + ((target_at - tc.key_at_q15) >> 2));
        int32_t comb = tc.key_at_q15 > tc.midi_at_q15 ? tc.key_at_q15 : tc.midi_at_q15;
        tc.at_q15 = (int16_t)comb;
    }

    tc_ui.prev_btns = cur_btns;
}

static void tc_ui_leds(void)
{
    uint32_t k, p;
    for (p = 0; p < FM1_NCOL; p++) {
        fm1_led[p] = 0;
        fm1_led_dim[p] = 0;
        fm1_led_dim2[p] = 0;
        fm1_led_faint[p] = 0;
    }
    /* Helper lambda-style macros for button LEDs */
    #define TC_BTN_LED(bid, lit, dim) do { \
        uint32_t _id = panel.btn[bid], _c, _r; \
        for (_c = 0; _c < FM1_NCOL; _c++) \
            for (_r = 1; _r < 5u; _r++) \
                if (FM1_KEYMAP[_r][_c] == (int8_t)_id) { \
                    if (lit) fm1_led[_c] |= (uint8_t)(1u << _r); \
                    else if (dim) fm1_led_dim[_c] |= (uint8_t)(1u << _r); \
                } \
    } while (0)

    TC_BTN_LED(B_FX,  tc.freeze, 1);
    TC_BTN_LED(B_SCL, tc.reverse, 1);
    TC_BTN_LED(B_ENV, tc.shimmer, 1);
    TC_BTN_LED(B_LFO, tc.tape_stop, 1);
    TC_BTN_LED(B_PLAY, tc_clk.beat_led_cnt > 80u, 0);
    TC_BTN_LED(B_OCTDN, tc.octave < 0, 1);
    TC_BTN_LED(B_OCTUP, tc.octave > 0, 1);
    TC_BTN_LED(B_HOME, (fm1_in.buttons & (1u << panel.btn[B_HOME])) != 0, 1);
    TC_BTN_LED(B_GLO,  tc_ui.glo_hold, 1);
    TC_BTN_LED(B_SAVE, tc_ui.save_done, 1);

    /* 27 Keys: lit when pressed, dim on tonic, faint on in-scale notes */
    const uint8_t *sc = tc.key_minor ? TC_SCALE_MIN : TC_SCALE_MAJ;
    for (k = 0; k < 27u; k++) {
        uint32_t pc_rel = (53u + k + (uint32_t)(120 - tc.key_root)) % 12u;
        int is_tonic = (pc_rel == 0u);
        int in_sc = 0;
        uint32_t j;
        for (j = 0; j < 7u; j++) if (sc[j] == pc_rel) in_sc = 1;
        uint32_t id = 14u + k, _c, _r;
        for (_c = 0; _c < FM1_NCOL; _c++) {
            for (_r = 1; _r < 5u; _r++) {
                if (FM1_KEYMAP[_r][_c] == (int8_t)id) {
                    if ((fm1_in.notes >> k) & 1u) fm1_led[_c] |= (uint8_t)(1u << _r);
                    else if (is_tonic) fm1_led_dim[_c] |= (uint8_t)(1u << _r);
                    else if (in_sc) fm1_led_faint[_c] |= (uint8_t)(1u << _r);
                }
            }
        }
    }
    #undef TC_BTN_LED
}

static void tc_cat_str(char *d, uint32_t max, const char *s)
{
    uint32_t i = 0;
    while (d[i]) i++;
    while (*s && i + 1u < max) d[i++] = *s++;
    d[i] = 0;
}

static void tc_draw_bar_dock(void)
{
    /* Bottom dock y=176..239 (64 px tall) */
    static const char *const K_LBL[4] = {"COLOR", "ALIVE", "CLOUD", "PUMP"};
    uint16_t K_COL[4] = {TC_COL_K1, TC_COL_K2, TC_COL_K3, TC_COL_K4};
    uint8_t  K_VAL[4] = {tc.color, tc.alive, tc.cloud, tc.pump};
    uint32_t k;

    cv_begin(240, 64, TC_COL_BG);
    for (k = 0; k < 4u; k++) {
        int32_t x = 4 + (int32_t)k * 58;
        int32_t w = 56;
        cv_rrect(x, 4, w, 56, 6, TC_COL_CARD, TC_COL_BG);
        cv_rect(x + 6, 8, 44, 3, K_COL[k]);
        cv_text_c(x + w / 2, 15, &AF_S, K_LBL[k], TC_COL_MUTED, TC_COL_CARD);
        char vb[8];
        fmt_int(vb, (int32_t)((K_VAL[k] * 100u + 63u) / 127u));
        cv_text_c(x + w / 2, 29, &AF_M, vb, TC_COL_CREAM, TC_COL_CARD);
        int32_t bw = (int32_t)((K_VAL[k] * 44u) / 127u);
        cv_rect(x + 6, 50, 44, 4, TC_COL_DIM);
        if (bw > 0) cv_rect(x + 6, 50, bw, 4, K_COL[k]);
    }
    cv_blit(0, 176);
}

static void tc_ui_draw(void)
{
    const tc_world_t *w = &TC_WORLDS[tc.world % TC_NWORLDS];
    char b[28];

    /* Force warm-studio background tokens for gfx */
    ux.bg = TC_COL_BG;
    ux.text = TC_COL_CREAM;
    ux.theme = w->accent;
    ux.gen++;

    /* Strip 1: Header (y=0..47, 48 px) */
    cv_begin(240, 48, TC_COL_BG);
    cv_text_on(8, 6, &AF_M, w->name, TC_COL_CREAM, TC_COL_BG);
    str_cpy(b, TC_PLAY_NAMES[tc.play_mode % TC_PLAY_COUNT], sizeof b);
    tc_cat_str(b, sizeof b, " / ");
    tc_cat_str(b, sizeof b, TC_NOTE_NAMES[tc.key_root % 12u]);
    tc_cat_str(b, sizeof b, tc.key_minor ? "m" : "M");
    if (tc.octave != 0) {
        char ob[6];
        tc_cat_str(b, sizeof b, tc.octave > 0 ? " +" : " ");
        fmt_int(ob, tc.octave);
        tc_cat_str(b, sizeof b, ob);
    }
    cv_text_on(8, 25, &AF_S, b, TC_COL_MUTED, TC_COL_BG);

    /* Right side: Sync Pill + Beat Dot */
    uint16_t sp_bg = tc_clk.ext_locked ? TC_COL_EXT : TC_COL_CARD;
    uint16_t sp_fg = tc_clk.ext_locked ? TC_COL_BG : TC_COL_CREAM;
    cv_rrect(164, 8, 68, 22, 6, sp_bg, TC_COL_BG);
    fmt_int(b, (int32_t)tc_clk.bpm_display);
    tc_cat_str(b, sizeof b, tc_clk.ext_locked ? " EXT" : " INT");
    cv_text_c(195, 13, &AF_S, b, sp_fg, sp_bg);
    /* Pulsing beat dot */
    uint16_t dot_c = tc_clk.beat_led_cnt > 80u ? TC_COL_EXT : TC_COL_DIM;
    cv_rrect(218, 34, 8, 8, 4, dot_c, TC_COL_BG);
    cv_rect(8, 45, 224, 1, TC_COL_BDR);
    cv_blit(0, 0);

    /* Strip 2: Granular Cloud Visualizer (y=48..111, 64 px) */
    cv_begin(240, 64, TC_COL_BG);
    cv_rrect(8, 4, 224, 56, 8, TC_COL_STAGE, TC_COL_BG);
    cv_frame(8, 4, 224, 56, tc.freeze ? TC_COL_FRZ : TC_COL_BDR);
    uint32_t k;
    for (k = 0; k < TC_NGRAINS; k++) {
        uint8_t amp = tc_grain_vis[k].amp;
        if (amp < 8u) continue;
        int32_t gx = 10 + (int32_t)tc_grain_vis[k].x;
        int32_t gy = 6 + (int32_t)tc_grain_vis[k].y;
        uint8_t tag = tc_grain_vis[k].tag;
        uint16_t gc = tag == 3u ? TC_COL_FRZ : (tag == 2u ? TC_COL_SHM : (tag == 1u ? TC_COL_REV : w->accent));
        int32_t sz = amp > 90u ? 6 : (amp > 45u ? 4 : 3);
        cv_rrect(gx - sz / 2, gy - sz / 2, sz, sz, sz / 2, gc, TC_COL_STAGE);
    }
    cv_blit(0, 48);

    /* Strip 3: Chord Name + Aftertouch Bar + 4 Pills (y=112..175, 64 px) */
    cv_begin(240, 64, TC_COL_BG);
    if (tc_ui.toast_until && (int32_t)(tc_ui.toast_until - fm1_ms) > 0) {
        cv_rrect(24, 6, 192, 26, 6, TC_COL_CARD, TC_COL_BG);
        cv_text_c(120, 12, &AF_M, tc_ui.toast, w->accent, TC_COL_CARD);
    } else {
        cv_text_c(120, 2, &AF_L, tc.last_chord_str, TC_COL_CREAM, TC_COL_BG);
    }
    /* Slim Aftertouch bar */
    cv_rect(10, 31, 220, 4, TC_COL_CARD);
    int32_t atw = ((int32_t)tc.at_q15 * 220) >> 15;
    if (atw > 0)
        cv_rect(10, 31, atw > 220 ? 220 : atw, 4, tc.shimmer ? TC_COL_SHM : w->accent);

    if (tc_ui.glo_hold) {
        /* Single system overlay strip while GLO is held */
        cv_rrect(8, 39, 224, 22, 5, TC_COL_CARD, TC_COL_BG);
        str_cpy(b, "CH:", sizeof b);
        if (tc.midi_ch == 0u) tc_cat_str(b, sizeof b, "OMNI");
        else { char cb[6]; fmt_int(cb, tc.midi_ch); tc_cat_str(b, sizeof b, cb); }
        tc_cat_str(b, sizeof b, tc.clk_force_int ? "  CLK:INT" : "  CLK:AUTO");
        tc_cat_str(b, sizeof b, "  BPM:");
        { char bb[6]; fmt_int(bb, tc.int_bpm); tc_cat_str(b, sizeof b, bb); }
        cv_text_c(120, 44, &AF_S, b, TC_COL_CREAM, TC_COL_CARD);
    } else {
        static const char *const PL[4] = {"FRZ", "REV", "SHM", "STP"};
        uint16_t PC[4] = {TC_COL_FRZ, TC_COL_REV, TC_COL_SHM, TC_COL_STP};
        uint8_t  PO[4] = {tc.freeze, tc.reverse, tc.shimmer, tc.tape_stop};
        for (k = 0; k < 4u; k++) {
            int32_t px = 8 + (int32_t)k * 57;
            uint16_t bg = PO[k] ? PC[k] : TC_COL_CARD;
            uint16_t fg = PO[k] ? TC_COL_BG : TC_COL_MUTED;
            cv_rrect(px, 39, 53, 21, 5, bg, TC_COL_BG);
            cv_text_c(px + 26, 44, &AF_S, PL[k], fg, bg);
        }
    }
    cv_blit(0, 112);

    /* Strip 4: Fixed 4-Macro Bottom Dock (y=176..239) */
    tc_draw_bar_dock();
}
