/* SPDX-License-Identifier: GPL-3.0-only
 * TinyOS 4.2 — Daylight Ceramic / Warm Dusk UI (240x240 RGB565) & Hardware Input
 * Flat 3-level architecture: JAM (Living Sound Aura) / EDIT (SCULPT) / GLO (GROOVE) / Hold GLO (SYSTEM).
 * 100% pure TinyOS signature aesthetic — exact physical FM-1 labels only. */

static struct {
    uint32_t prev_notes;
    uint32_t note_t0[27];
    uint8_t  note_wait[27];
    uint8_t  note_sent[27];
    uint32_t glo_t0;
    uint8_t  glo_hold;
    uint32_t save_t0;
    uint8_t  save_done;
    uint32_t edit_t0;
    uint8_t  edit_hold_done;
    uint32_t fx_t0;
    uint8_t  fx_hold_done;
    uint32_t sel_t0;
    uint8_t  sel_hold_done;
    uint8_t  sel_used_enc;
    uint32_t rec_t0;
    uint8_t  rec_hold_done;
    uint32_t rec_undo_ms;
    uint32_t play_t0;
    uint8_t  play_hold_done;
    uint32_t arp_t0;
    uint8_t  arp_hold_done;
    uint8_t  arp_used_enc;
    uint32_t seq_t0;
    uint8_t  seq_hold_on;
    uint32_t oct_t0;
    uint8_t  oct_first;      /* 0=none, 1=OCT-, 2=OCT+ */
    uint8_t  oct_combo_done;
    uint32_t mut_rng;
    uint32_t last_at_ms;
    uint32_t last_draw_ms;
    uint32_t toast_until;
    char     toast[24];
    uint8_t  dirty;
} tc_ui;

static void tc_cat_str(char *d, uint32_t max, const char *s)
{
    uint32_t i = 0;
    while (d[i]) i++;
    while (*s && i + 1u < max) d[i++] = *s++;
    d[i] = 0;
}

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
    tc.world    = widx;
    tc.dx7_live = 0;
    tc.color    = w->def_color;
    tc.alive    = w->def_alive;
    tc.cloud    = w->def_cloud;
    tc.pump     = w->def_pump;
    tc.layer    = w->def_layer;
    tc.mallet   = w->def_mallet;
    tc.hall     = w->def_hall;
    tc.trem     = w->def_trem;
    tc.freeze   = w->def_frz;
    tc.reverse  = w->def_rev;
    tc.shimmer  = w->def_shm;
    tc.delay_mode = w->def_delay;
    tc.tape_stop = 0;
    tc_ev_push(TC_EV_PRESET_LOAD, widx, 0);
    tc_ui.dirty = 1;
}

static uint32_t tc_mut_step(void)
{
    uint32_t r = tc_ui.mut_rng;
    if (r == 0u) r = fm1_ticks() ^ (fm1_ms * 2654435761u) ^ 0x34A1C5E7u;
    if (r == 0u) r = 0x34A1C5E7u;
    r ^= r << 13; r ^= r >> 17; r ^= r << 5;
    tc_ui.mut_rng = r;
    return r;
}

static uint8_t tc_mut_range(uint32_t lo, uint32_t hi)
{
    return (uint8_t)(lo + (tc_mut_step() % (hi - lo + 1u)));
}

/* Controlled musical MUTATE: safe guardrails so result is never mute, dark or harsh */
static void tc_mutate(void)
{
    int is_bass = (TC_WORLDS[tc.world % TC_NWORLDS].family == TC_FAM_BASS);
    tc.morph_active = 0;
    tc.color  = tc_mut_range(34u, 104u);
    tc.alive  = tc_mut_range(24u, 98u);
    tc.cloud  = is_bass ? tc_mut_range(14u, 68u) : tc_mut_range(30u, 108u);
    tc.layer  = tc_mut_range(16u, 112u);
    tc.mallet = tc_mut_range(16u, 108u);
    tc.hall   = is_bass ? tc_mut_range(18u, 64u) : tc_mut_range(36u, 104u);
    tc_toast("MUTATED");
    tc_ui.dirty = 1;
}

static void tc_scene_trigger(uint8_t idx)
{
    if (idx >= 4u) idx = 0;
    const tc_scene_t *s = &tc_scenes[idx];
    tc.morph_start[0] = tc.color;  tc.morph_start[1] = tc.alive;
    tc.morph_start[2] = tc.cloud;  tc.morph_start[3] = tc.pump;
    tc.morph_start[4] = tc.layer;  tc.morph_start[5] = tc.mallet;
    tc.morph_start[6] = tc.hall;   tc.morph_start[7] = tc.trem;
    tc.morph_tgt[0] = s->color;  tc.morph_tgt[1] = s->alive;
    tc.morph_tgt[2] = s->cloud;  tc.morph_tgt[3] = s->pump;
    tc.morph_tgt[4] = s->layer;  tc.morph_tgt[5] = s->mallet;
    tc.morph_tgt[6] = s->hall;   tc.morph_tgt[7] = s->trem;
    uint32_t mlen = tc_clk.beat_samples * 4u; /* exactly 1 MPC bar */
    if (mlen < 44100u) mlen = 88200u;         /* ~2s safe fallback */
    if (mlen > 176400u) mlen = 176400u;
    tc.morph_len = mlen;
    tc.morph_pos = 0;
    tc.scene_idx = idx;
    tc.world = s->world < TC_NWORLDS ? s->world : 0u;
    tc.dx7_live = 0;
    tc_ev_push(TC_EV_PRESET_LOAD, tc.world, 0);
    tc.arp_on = s->arp_on & 1u;
    tc.arp_mode = s->arp_mode < TC_ARP_COUNT ? s->arp_mode : 0u;
    tc.play_mode = s->play_mode < TC_PLAY_COUNT ? s->play_mode : TC_PLAY_SINGLE;
    tc.freeze = s->freeze & 1u;
    tc.reverse = s->reverse & 1u;
    tc.shimmer = s->shimmer & 1u;
    if (s->groove_bpm >= 60u && s->groove_bpm <= 145u && !tc_clk.ext_locked)
        tc_clock_set_int_bpm(s->groove_bpm);
    if (s->groove_pat <= TC_NGROOVES) {
        tc.groove_pat = s->groove_pat;
        if (s->groove_pat > 0u && !tc_clk.ext_locked) {
            tc.groove_playing = 1;
            tc_groove_reset_bar();
        } else {
            tc.groove_playing = 0;
        }
    }
    RING_PUBLISH();
    tc.morph_active = 1;
    tc_ui.dirty = 1;
}

static void tc_scene_store_cur(uint8_t idx)
{
    if (idx >= 4u) return;
    tc_scene_t *s = &tc_scenes[idx];
    s->world = tc.world;
    s->color = tc.color; s->alive = tc.alive; s->cloud = tc.cloud; s->pump = tc.pump;
    s->layer = tc.layer; s->mallet = tc.mallet; s->hall = tc.hall; s->trem = tc.trem;
    s->arp_on = tc.arp_on; s->arp_mode = tc.arp_mode; s->play_mode = tc.play_mode;
    s->freeze = tc.freeze; s->reverse = tc.reverse; s->shimmer = tc.shimmer;
    s->groove_pat = tc.groove_pat;
    s->groove_bpm = tc.int_bpm;
}

static void tc_settings_load(void)
{
    tc_persist_t p;
    uint32_t i;
    for (i = 0; i < 4u; i++) tc_scenes[i] = TC_FACTORY_SCENES[i];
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
        tc.color  = p.color  <= 127u ? p.color  : TC_WORLDS[p.world].def_color;
        tc.alive  = p.alive  <= 127u ? p.alive  : TC_WORLDS[p.world].def_alive;
        tc.cloud  = p.cloud  <= 127u ? p.cloud  : TC_WORLDS[p.world].def_cloud;
        tc.pump   = p.pump   <= 127u ? p.pump   : TC_WORLDS[p.world].def_pump;
        tc.layer  = p.layer  <= 127u ? p.layer  : TC_WORLDS[p.world].def_layer;
        tc.mallet = p.mallet <= 127u ? p.mallet : TC_WORLDS[p.world].def_mallet;
        tc.hall   = p.hall   <= 127u ? p.hall   : TC_WORLDS[p.world].def_hall;
        tc.trem   = p.trem   <= 127u ? p.trem   : TC_WORLDS[p.world].def_trem;
        tc.at_curve   = p.at_curve <= 2u ? p.at_curve : 1u;
        tc.build_bars = p.build_bars == 4u ? 4u : 2u;
        tc.loop_bars  = (p.loop_bars == 2u || p.loop_bars == 4u || p.loop_bars == 8u) ? p.loop_bars : 0u;
        tc.scene_idx  = p.scene_idx < 4u ? p.scene_idx : 0u;
        tc.led_guide  = p.led_guide & 1u;
        tc.loop_multi = p.loop_multi & 1u;
        tc.groove_pat = p.groove_pat <= TC_NGROOVES ? p.groove_pat : 0u;
        tc.groove_lvl = p.groove_lvl <= 127u ? p.groove_lvl : 78u;
        tc.groove_fill = p.groove_fill <= 2u ? p.groove_fill : 1u;
        tc.scale_lock = p.scale_lock & 1u;
        tc.prog_idx   = p.prog_idx < TC_PROG_COUNT ? p.prog_idx : 0u;
        tc.prog_auto_step = p.prog_auto_step & 1u;
        tc.vel_curve  = p.vel_curve <= 2u ? p.vel_curve : 1u;
        tc.swing      = (p.swing >= 50u && p.swing <= 68u) ? p.swing : 50u;
        tc.theme_dusk = p.theme_dusk & 1u;
        tc.master_tone = p.master_tone <= 2u ? p.master_tone : 1u;
        tc.delay_mode = p.delay_mode < TC_DLY_COUNT ? p.delay_mode : 0u;
        tc.auto_sub = p.auto_sub & 1u;
        for (i = 0; i < 16u; i++) {
            if (p.user_kick[i] <= 127u) tc_user_grv.kick[i] = p.user_kick[i];
            if (p.user_snare[i] <= 127u) tc_user_grv.snare[i] = p.user_snare[i];
            tc_user_grv.hat[i] = p.user_hat[i];
        }
        tc.dust = tc.dust_tgt = p.dust <= 127u ? p.dust : 48u;
        tc.dust_q8 = (uint16_t)tc.dust << 8;
        for (i = 0; i < 4u; i++) {
            if (p.scenes[i].world < TC_NWORLDS) {
                tc_scenes[i] = p.scenes[i];
                if (tc_scenes[i].play_mode >= TC_PLAY_COUNT)
                    tc_scenes[i].play_mode = TC_PLAY_SINGLE;
            }
        }
        tc_clock_set_int_bpm(tc.int_bpm);
        return;
    }
    tc.play_mode = TC_PLAY_SINGLE;
    tc.key_root = 0;
    tc.key_minor = 1;
    tc.octave = 0;
    tc.midi_ch = 0;
    tc.clk_force_int = 0;
    tc.int_bpm = 120;
    tc.at_curve = 1;
    tc.build_bars = 2;
    tc.loop_bars = 0;
    tc.scene_idx = 0;
    tc.led_guide = 1;
    tc.loop_multi = 1;
    tc.groove_pat = 0;
    tc.groove_lvl = 78;
    tc.groove_fill = 1;
    tc.scale_lock = 0;
    tc.prog_idx = 0;
    tc.prog_auto_step = 0;
    tc.vel_curve = 1;
    tc.groove_playing = 0;
    tc.swing = 50;
    tc.theme_dusk = 0;
    tc.master_tone = 1;
    tc.delay_mode = 0;
    tc.auto_sub = 0;
    tc.dust = tc.dust_tgt = 48;
    tc.dust_q8 = (uint16_t)(48u << 8);
    tc_apply_world_defaults(0);
}

static void tc_settings_save(void)
{
    tc_persist_t p;
    uint32_t i;
    if (!flash_ok || cr_safe) { tc_toast("NO FLASH"); return; }
    tc_scene_store_cur(tc.scene_idx);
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
    p.color = tc.color; p.alive = tc.alive; p.cloud = tc.cloud; p.pump = tc.pump;
    p.layer = tc.layer; p.mallet = tc.mallet; p.hall = tc.hall; p.trem = tc.trem;
    p.at_curve = tc.at_curve; p.build_bars = tc.build_bars; p.loop_bars = tc.loop_bars;
    p.scene_idx = tc.scene_idx;
    p.led_guide = tc.led_guide & 1u;
    p.loop_multi = tc.loop_multi & 1u;
    p.groove_pat = tc.groove_pat;
    p.groove_lvl = tc.groove_lvl;
    p.groove_fill = tc.groove_fill;
    p.scale_lock = tc.scale_lock & 1u;
    p.prog_idx = tc.prog_idx & 7u;
    p.prog_auto_step = tc.prog_auto_step & 1u;
    p.vel_curve = tc.vel_curve <= 2u ? tc.vel_curve : 1u;
    p.swing      = tc.swing;
    p.theme_dusk = tc.theme_dusk & 1u;
    p.master_tone = tc.master_tone <= 2u ? tc.master_tone : 1u;
    p.delay_mode = tc.delay_mode < TC_DLY_COUNT ? tc.delay_mode : 0u;
    p.auto_sub = tc.auto_sub & 1u;
    for (i = 0; i < 16u; i++) {
        p.user_kick[i]  = tc_user_grv.kick[i];
        p.user_snare[i] = tc_user_grv.snare[i];
        p.user_hat[i]   = tc_user_grv.hat[i];
    }
    p.dust = tc.dust_tgt;
    for (i = 0; i < 4u; i++) p.scenes[i] = tc_scenes[i];
    /* Click-free fade out around flash erase/program */
    tc.save_fade_q15 = 0;
    fm1_delay_ms(16);
    st_why = ST_WHY_GSAVE;
    int rc = st_save(OBJ_SETTINGS, &p, sizeof p);
    tc.save_fade_q15 = 32767;
    tc_toast(rc == 0 ? "SCENE & DEF SAVED" : "SAVE ERR");
}

static inline int32_t tc_clamp_u7(int32_t v)
{
    return v < 0 ? 0 : (v > 127 ? 127 : v);
}

static void tc_ui_input(void)
{
    uint32_t rel = 0;
    uint32_t pressed = fm1_input_edges(&rel);
    uint32_t cur_btns = fm1_in.buttons;
    uint32_t cur_notes = fm1_in.notes;
    uint32_t k, b;

    if (tc.cc_world_req) {
        uint8_t wr = (uint8_t)(tc.cc_world_req - 1u);
        tc.cc_world_req = 0;
        tc_apply_world_defaults(wr);
    }
    if (tc.cc_scene_req) {
        uint8_t sr = (uint8_t)(tc.cc_scene_req - 1u);
        tc.cc_scene_req = 0;
        tc_scene_trigger(sr);
    }
    if (tc.cc_mutate_req) {
        tc.cc_mutate_req = 0;
        tc_mutate();
    }
    if (tc.cc_song_req) {
        uint8_t sl = (uint8_t)(tc.cc_song_req - 1u);
        tc.cc_song_req = 0;
        if (sl < TC_NUM_SONGS) {
            tc.song_slot = sl;
            if (tc_song_load(sl) == 0) {
                char sb[16]; str_cpy(sb, "SONG ", sizeof sb);
                { char nb[4]; fmt_int(nb, (int32_t)(sl + 1u)); tc_cat_str(sb, sizeof sb, nb); }
                tc_cat_str(sb, sizeof sb, " LOADED");
                tc_toast(sb);
            } else {
                tc_toast("SONG EMPTY");
            }
        }
    }

    /* Short GLO tap (< 350 ms) toggles GROOVE view; Hold GLO (>= 400 ms) reveals SYSTEM card */
    {
        uint32_t m_glo = 1u << panel.btn[B_GLO];
        if (cur_btns & m_glo) {
            if (!tc_ui.glo_t0) tc_ui.glo_t0 = fm1_ms | 1u;
            if (fm1_ms - tc_ui.glo_t0 >= 400u) tc_ui.glo_hold = 1;
        } else {
            if ((rel & m_glo) && !tc_ui.glo_hold && tc_ui.glo_t0 && (fm1_ms - tc_ui.glo_t0 < 350u)) {
                tc.view = (tc.view == TC_VIEW_GROOVE) ? TC_VIEW_JAM : TC_VIEW_GROOVE;
                tc_ui.dirty = 1;
            }
            tc_ui.glo_t0 = 0;
            tc_ui.glo_hold = 0;
        }
    }

    /* Hold FX (~400 ms) toggles CLOUD <-> TAPE mode; tap = FREEZE (CLOUD) or REC/DUB/PLAY (TAPE) */
    {
        uint32_t m_fx = 1u << panel.btn[B_FX];
        if (!tc_ui.glo_hold && tc.view != TC_VIEW_GROOVE) {
            if (cur_btns & m_fx) {
                if (!tc_ui.fx_t0) { tc_ui.fx_t0 = fm1_ms | 1u; tc_ui.fx_hold_done = 0; }
                if (!tc_ui.fx_hold_done && fm1_ms - tc_ui.fx_t0 >= 400u) {
                    tc_ui.fx_hold_done = 1;
                    tc.space_mode ^= 1u;
                    tc.freeze = 0;
                    tc.tape_rev = 0;
                    tc.tape_speed = 0;
                    tc_ev_push(TC_EV_TAPE_MODE_TOGGLE, 0, 0);
                    tc_toast(tc.space_mode ? "MODE: TAPE" : "MODE: CLOUD");
                }
            } else {
                if ((rel & m_fx) && !tc_ui.fx_hold_done && tc_ui.fx_t0) {
                    if (tc.space_mode) tc_ev_push(TC_EV_TAPE_REC_TAP, 0, 0);
                    else tc.freeze ^= 1u;
                    tc_ui.dirty = 1;
                }
                tc_ui.fx_t0 = 0;
                tc_ui.fx_hold_done = 0;
            }
        } else {
            tc_ui.fx_t0 = 0;
            tc_ui.fx_hold_done = 0;
        }
    }

    /* Hold SEL (~400 ms) in PROG mode cycles 8 progressions; tap = REV / DUBS / TONE */
    {
        uint32_t m_sel = 1u << panel.btn[B_SCL];
        if (!tc_ui.glo_hold && tc.view != TC_VIEW_GROOVE) {
            if (cur_btns & m_sel) {
                if (!tc_ui.sel_t0) { tc_ui.sel_t0 = fm1_ms | 1u; tc_ui.sel_hold_done = 0; tc_ui.sel_used_enc = 0; }
                if (!tc_ui.sel_hold_done && !tc_ui.sel_used_enc && tc.play_mode == TC_PLAY_PROG && fm1_ms - tc_ui.sel_t0 >= 400u) {
                    tc_ui.sel_hold_done = 1;
                    tc.prog_idx = (uint8_t)((tc.prog_idx + 1u) % TC_PROG_COUNT);
                    char pb[22]; str_cpy(pb, "P0", sizeof pb);
                    { char nb[4]; fmt_int(nb, (int32_t)(tc.prog_idx + 1u)); tc_cat_str(pb, sizeof pb, nb); }
                    tc_cat_str(pb, sizeof pb, " ");
                    tc_cat_str(pb, sizeof pb, TC_PROG_NAMES[tc.prog_idx]);
                    tc_toast(pb);
                }
            } else {
                if ((rel & m_sel) && !tc_ui.sel_hold_done && !tc_ui.sel_used_enc && tc_ui.sel_t0) {
                    if (tc.space_mode) {
                        tc.tape_rev ^= 1u;
                        tc_toast(tc.tape_rev ? "TAPE REV" : "TAPE FWD");
                    } else {
                        tc.reverse ^= 1u;
                    }
                    tc_ui.dirty = 1;
                }
                tc_ui.sel_t0 = 0;
                tc_ui.sel_hold_done = 0;
                tc_ui.sel_used_enc = 0;
            }
        } else {
            tc_ui.sel_t0 = 0;
            tc_ui.sel_hold_done = 0;
            tc_ui.sel_used_enc = 0;
        }
    }

    /* Hold EDIT (~400 ms) = controlled musical MUTATE; short tap = SCULPT overlay */
    {
        uint32_t m_edit = 1u << panel.btn[B_EDIT];
        if (cur_btns & m_edit) {
            if (!tc_ui.edit_t0) { tc_ui.edit_t0 = fm1_ms | 1u; tc_ui.edit_hold_done = 0; }
            if (!tc_ui.edit_hold_done && fm1_ms - tc_ui.edit_t0 >= 400u) {
                tc_ui.edit_hold_done = 1;
                tc_mutate();
            }
        } else {
            if ((rel & m_edit) && !tc_ui.edit_hold_done) {
                tc.view = (tc.view == TC_VIEW_EDIT) ? TC_VIEW_JAM : TC_VIEW_EDIT;
                tc_ui.dirty = 1;
            }
            tc_ui.edit_t0 = 0;
            tc_ui.edit_hold_done = 0;
        }
    }

    /* Hold SAVE (~500 ms) saves default state; short tap toggles SCENES */
    {
        uint32_t m_save = 1u << panel.btn[B_SAVE];
        if (cur_btns & m_save) {
            if (!tc_ui.save_t0) { tc_ui.save_t0 = fm1_ms | 1u; tc_ui.save_done = 0; }
            if (!tc_ui.save_done && fm1_ms - tc_ui.save_t0 >= 500u) {
                tc_ui.save_done = 1;
                if (tc.view == TC_VIEW_SCENES) {
                    int rc = tc_song_save(tc.song_slot);
                    tc_settings_save();
                    if (rc == 0) {
                        char sb[16]; str_cpy(sb, "SONG ", sizeof sb);
                        { char nb[4]; fmt_int(nb, (int32_t)(tc.song_slot + 1u)); tc_cat_str(sb, sizeof sb, nb); }
                        tc_cat_str(sb, sizeof sb, " SAVED");
                        tc_toast(sb);
                    } else {
                        tc_toast("SONG SAVE ERR");
                    }
                } else {
                    tc_settings_save();
                }
            }
        } else {
            if ((rel & m_save) && !tc_ui.save_done) {
                tc.view = (tc.view == TC_VIEW_SCENES) ? TC_VIEW_JAM : TC_VIEW_SCENES;
                tc_ui.dirty = 1;
            }
            tc_ui.save_t0 = 0;
            tc_ui.save_done = 0;
        }
    }

    /* Hold REC (~400 ms): 1st hold = non-destructive UNDO TAKE; 2nd within 1.5s = CLEAR A/B */
    if (cur_btns & (1u << panel.btn[B_REC])) {
        if (!tc_ui.rec_t0) { tc_ui.rec_t0 = fm1_ms | 1u; tc_ui.rec_hold_done = 0; }
        if (!tc_ui.rec_hold_done && fm1_ms - tc_ui.rec_t0 >= 400u) {
            tc_ui.rec_hold_done = 1;
            const tc_loop_slot_t *as = &tc_lp.slot[tc_lp.active_slot];
            if (as->max_take > 1u && (!tc_ui.rec_undo_ms || fm1_ms - tc_ui.rec_undo_ms > 1500u)) {
                tc_ui.rec_undo_ms = fm1_ms | 1u;
                tc_ev_push(TC_EV_LOOP_UNDO, 0, 0);
                tc_toast("UNDO TAKE");
            } else {
                tc_ui.rec_undo_ms = 0;
                tc_ev_push(TC_EV_LOOP_CLEAR, 0, 0);
                tc_toast(tc_lp.active_slot ? "CLEARED B" : "CLEARED A");
            }
        }
    } else {
        tc_ui.rec_t0 = 0;
        tc_ui.rec_hold_done = 0;
    }

    /* Hold PLAY (~400 ms) switches Loop Slot A <-> B (quantized on Bar 1); short tap = Play/Stop */
    {
        uint32_t m_play = 1u << panel.btn[B_PLAY];
        if (cur_btns & m_play) {
            if (!tc_ui.play_t0) { tc_ui.play_t0 = fm1_ms | 1u; tc_ui.play_hold_done = 0; }
            if (!tc_ui.play_hold_done && fm1_ms - tc_ui.play_t0 >= 400u) {
                uint8_t cur_st = tc_lp.slot[tc_lp.active_slot].state;
                uint8_t tgt = (uint8_t)(tc_lp.active_slot ^ 1u);
                tc_ui.play_hold_done = 1;
                tc_ev_push(TC_EV_LOOP_SLOT_TOGGLE, 0, 0);
                if (cur_st == TC_LP_PLAY || cur_st == TC_LP_OVERDUB || cur_st == TC_LP_REC) {
                    if (tc_lp.pending_slot != tc_lp.active_slot)
                        tc_toast("SWITCH CANCEL");
                    else
                        tc_toast(tgt ? "NEXT > B" : "NEXT > A");
                } else {
                    tc_toast(tgt ? "SLOT B" : "SLOT A");
                }
            }
        } else {
            if ((rel & m_play) && !tc_ui.play_hold_done && !tc_ui.glo_hold) {
                if (tc.view == TC_VIEW_SCENES) {
                    if (tc_song_load(tc.song_slot) == 0) {
                        char sb[16]; str_cpy(sb, "SONG ", sizeof sb);
                        { char nb[4]; fmt_int(nb, (int32_t)(tc.song_slot + 1u)); tc_cat_str(sb, sizeof sb, nb); }
                        tc_cat_str(sb, sizeof sb, " LOADED");
                        tc_toast(sb);
                    } else {
                        tc_toast("SONG EMPTY");
                    }
                } else {
                    tc_ev_push(TC_EV_LOOP_PLAY_TAP, 0, 0);
                }
                tc_ui.dirty = 1;
            }
            tc_ui.play_t0 = 0;
            tc_ui.play_hold_done = 0;
        }
    }

    /* Hold ARP (~400 ms) cycles 5 ARP patterns incl. EUCLID; short tap = toggle */
    {
        uint32_t m_arp = 1u << panel.btn[B_ARP];
        if (!tc_ui.glo_hold && (cur_btns & m_arp)) {
            if (!tc_ui.arp_t0) { tc_ui.arp_t0 = fm1_ms | 1u; tc_ui.arp_hold_done = 0; tc_ui.arp_used_enc = 0; }
            if (!tc_ui.arp_hold_done && fm1_ms - tc_ui.arp_t0 >= 400u) {
                tc_ui.arp_hold_done = 1;
                tc.arp_mode = (uint8_t)((tc.arp_mode + 1u) % TC_ARP_COUNT);
                char ab[18]; str_cpy(ab, "ARP ", sizeof ab); tc_cat_str(ab, sizeof ab, TC_ARP_NAMES[tc.arp_mode]);
                tc_toast(ab);
            }
        } else if (!tc_ui.glo_hold) {
            if ((rel & m_arp) && !tc_ui.arp_hold_done && !tc_ui.arp_used_enc) {
                tc_ev_push(TC_EV_ARP_TOGGLE, 0, 0);
                tc_ui.dirty = 1;
            }
            tc_ui.arp_t0 = 0;
            tc_ui.arp_hold_done = 0;
            tc_ui.arp_used_enc = 0;
        }
    }

    /* OCT- + OCT+ 60 ms combo window = Smart Chord-Hold toggle (single tap = octave) */
    {
        uint32_t m_dn = 1u << panel.btn[B_OCTDN];
        uint32_t m_up = 1u << panel.btn[B_OCTUP];
        int dn = (cur_btns & m_dn) != 0u;
        int up = (cur_btns & m_up) != 0u;
        if (dn && up) {
            if (!tc_ui.oct_combo_done) {
                tc_ui.oct_combo_done = 1;
                tc_ui.oct_first = 0;
                tc_ui.oct_t0 = 0;
                tc_toast(tc.hold_on ? "HOLD OFF" : "HOLD ON");
                tc_ev_push(TC_EV_HOLD_TOGGLE, 0, 0);
            }
        } else if (dn || up) {
            if (!tc_ui.oct_combo_done) {
                if (!tc_ui.oct_first) {
                    tc_ui.oct_first = dn ? 1u : 2u;
                    tc_ui.oct_t0 = fm1_ms | 1u;
                } else if (fm1_ms - tc_ui.oct_t0 >= 60u) {
                    if (tc_ui.oct_first == 1u && tc.octave > -2) { tc.octave--; tc_ui.dirty = 1; }
                    else if (tc_ui.oct_first == 2u && tc.octave < 2) { tc.octave++; tc_ui.dirty = 1; }
                    tc_ui.oct_combo_done = 1;
                }
            }
        } else {
            if (tc_ui.oct_first && !tc_ui.oct_combo_done) {
                if (tc_ui.oct_first == 1u && tc.octave > -2) { tc.octave--; tc_ui.dirty = 1; }
                else if (tc_ui.oct_first == 2u && tc.octave < 2) { tc.octave++; tc_ui.dirty = 1; }
            }
            tc_ui.oct_first = 0;
            tc_ui.oct_t0 = 0;
            tc_ui.oct_combo_done = 0;
        }
    }

    /* Physical FM-1 buttons */
    for (b = 0; b < NB; b++) {
        uint32_t mask = 1u << panel.btn[b];
        if (pressed & mask) {
            switch (b) {
            case B_FX:
                if (tc_ui.glo_hold) {
                    tc.theme_dusk ^= 1u;
                    lcd_fill(0, 0, 240, 240, (tc.theme_dusk ? &TC_PAL_DUSK : &TC_PAL_DAY)->bg);
                    tc_toast(tc.theme_dusk ? "THEME: DUSK" : "THEME: DAY");
                } else if (tc.view == TC_VIEW_GROOVE) {
                    tc.stem_mute ^= 1u;
                    tc_ev_push(TC_EV_STEM_SYNC, 0, 0);
                }
                tc_ui.dirty = 1;
                break;
            case B_SCL:
                if (tc_ui.glo_hold) {
                    static const char *const TN[3] = {"TONE: WARM", "TONE: STUDIO", "TONE: AIR"};
                    tc.master_tone = (uint8_t)((tc.master_tone + 1u) % 3u);
                    tc_toast(TN[tc.master_tone]);
                } else if (tc.view == TC_VIEW_GROOVE) {
                    tc.stem_mute ^= 2u;
                    tc_ev_push(TC_EV_STEM_SYNC, 0, 0);
                }
                tc_ui.dirty = 1;
                break;
            case B_ENV:
                if (tc_ui.glo_hold) {
                    tc.loop_multi ^= 1u;
                    tc_toast(tc.loop_multi ? "LOOP: MULTI" : "LOOP: FOLLOW");
                } else if (tc.view == TC_VIEW_GROOVE) {
                    tc.stem_mute ^= 4u;
                    tc_ev_push(TC_EV_STEM_SYNC, 0, 0);
                } else if (tc.space_mode) {
                    static const char *const SPN[3] = {"TAPE 1.0X", "TAPE 0.5X", "TAPE 2.0X"};
                    tc.tape_speed = (uint8_t)((tc.tape_speed + 1u) % 3u);
                    tc_toast(SPN[tc.tape_speed]);
                } else {
                    tc.shimmer ^= 1u;
                }
                tc_ui.dirty = 1;
                break;
            case B_ARP:
                if (tc_ui.glo_hold) {
                    tc.scale_lock ^= 1u;
                    tc_toast(tc.scale_lock ? "SCALE: WHITE" : "SCALE: OFF");
                    tc_ui.dirty = 1;
                }
                break;
            case B_LFO:
                if (!tc_ui.glo_hold && tc.view == TC_VIEW_GROOVE) {
                    tc.stem_mute ^= 8u;
                    tc_ev_push(TC_EV_STEM_SYNC, 0, 0);
                    tc_ui.dirty = 1;
                }
                break;
            case B_REC:
                if (tc_ui.glo_hold) {
                    static const char *const VN[3] = {"VEL: SOFT", "VEL: LINEAR", "VEL: HARD"};
                    tc.vel_curve = (uint8_t)((tc.vel_curve + 1u) % 3u);
                    tc_toast(VN[tc.vel_curve]);
                    tc_ui.dirty = 1;
                } else {
                    tc_ev_push(TC_EV_LOOP_REC_TAP, 0, 0);
                    tc_ui.dirty = 1;
                }
                break;
            case B_PLAY:
                if (tc_ui.glo_hold) {
                    tc.prog_auto_step ^= 1u;
                    tc_toast(tc.prog_auto_step ? "PROG: 1 BAR" : "PROG: MANUAL");
                    tc_ui.dirty = 1;
                }
                break;
            case B_HOME:
                tc.build_held = 0;
                tc.build_cc_q15 = 0;
                if (tc.hold_on) tc_ev_push(TC_EV_HOLD_OFF, 0, 0);
                if (tc.view != TC_VIEW_JAM) {
                    tc.view = TC_VIEW_JAM;
                    tc_ui.dirty = 1;
                } else {
                    tc.stem_mute = 0;
                    if (tc.space_mode) {
                        tc.tape_rev = 0;
                        tc.tape_speed = 0;
                        tc_ev_push(TC_EV_TAPE_CLEAR, 0, 0);
                        tc_toast("TAPE CLEARED");
                    } else {
                        tc_apply_world_defaults(tc.world);
                        tc_ev_push(TC_EV_WORLD_RESET, 0, 0);
                        tc_toast("WORLD RESET");
                    }
                }
                break;
            default: break;
            }
        }
    }
    tc.tape_stop = (tc.view != TC_VIEW_GROOVE) && ((cur_btns & (1u << panel.btn[B_LFO])) != 0u);
    /* Dual-function SEQ: hold >= 200 ms = Build-Up Riser; short tap < 200 ms = SP-404 PERF deck */
    {
        uint32_t m_seq = 1u << panel.btn[B_SEQ];
        if (cur_btns & m_seq) {
            if (!tc_ui.seq_t0) { tc_ui.seq_t0 = fm1_ms | 1u; tc_ui.seq_hold_on = 0; }
            if (fm1_ms - tc_ui.seq_t0 >= 200u) {
                tc_ui.seq_hold_on = 1;
                tc.build_held = 1;
            }
        } else {
            if ((rel & m_seq) && !tc_ui.seq_hold_on && tc_ui.seq_t0) {
                tc.view = (tc.view == TC_VIEW_PERF) ? TC_VIEW_JAM : TC_VIEW_PERF;
                if (tc.view != TC_VIEW_PERF) tc.perf_pad = 0;
                tc_ui.dirty = 1;
            }
            tc.build_held = 0;
            tc_ui.seq_t0 = 0;
            tc_ui.seq_hold_on = 0;
        }
    }

    /* Encoders */
    int32_t e_pre = panel_enc(EN_PRESET);
    int32_t e_alg = panel_enc(EN_ALGO);
    int32_t e_sel = panel_enc(EN_SELECT);
    int32_t e_k1  = panel_enc(EN_K1);
    int32_t e_k2  = panel_enc(EN_K2);
    int32_t e_k3  = panel_enc(EN_K3);
    int32_t e_k4  = panel_enc(EN_K4);

    if (tc_ui.glo_hold) {
        if (e_pre) {
            tc.led_guide ^= 1u;
            tc_ui.dirty = 1;
        }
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
        if (e_k2) {
            int32_t cv = (int32_t)tc.at_curve + e_k2;
            while (cv < 0) cv += 3;
            while (cv >= 3) cv -= 3;
            tc.at_curve = (uint8_t)cv;
            tc_ui.dirty = 1;
        }
        if (e_k3) {
            tc.build_bars = (tc.build_bars == 2u) ? 4u : 2u;
            tc_ui.dirty = 1;
        }
        if (e_k4) {
            static const uint8_t LB[4] = {0, 2, 4, 8};
            uint32_t idx = 0, i;
            for (i = 0; i < 4u; i++) if (LB[i] == tc.loop_bars) idx = i;
            idx = (uint32_t)((int32_t)idx + e_k4 + 4) & 3u;
            tc.loop_bars = LB[idx];
            tc_ui.dirty = 1;
        }
    } else {
        if (e_pre) {
            if (tc.view == TC_VIEW_SCENES) {
                int32_t sl = (int32_t)tc.song_slot + e_pre;
                while (sl < 0) sl += (int32_t)TC_NUM_SONGS;
                while (sl >= (int32_t)TC_NUM_SONGS) sl -= (int32_t)TC_NUM_SONGS;
                tc.song_slot = (uint8_t)sl;
                tc_ui.dirty = 1;
            } else {
                int32_t w = (int32_t)tc.world + e_pre;
                while (w < 0) w += (int32_t)TC_NWORLDS;
                while (w >= (int32_t)TC_NWORLDS) w -= (int32_t)TC_NWORLDS;
                tc_apply_world_defaults((uint8_t)w);
                {
                    const tc_world_t *nw = &TC_WORLDS[tc.world];
                    char wb[24], nm[12];
                    str_cpy(wb, TC_ENG_BADGES[nw->eng_badge % TC_ENG_COUNT], sizeof wb);
                    tc_cat_str(wb, sizeof wb, " ");
                    {
                        uint32_t wn = (uint32_t)tc.world + 1u;
                        char nb[4];
                        nb[0] = (char)('0' + (wn / 10u));
                        nb[1] = (char)('0' + (wn % 10u));
                        nb[2] = ' '; nb[3] = 0;
                        tc_cat_str(wb, sizeof wb, nb);
                    }
                    if (nw->eng_badge == TC_ENG_DX7) {
                        tc_dx7_slot_name(nw->eng_preset, nm);
                        tc_cat_str(wb, sizeof wb, nm);
                    } else {
                        tc_cat_str(wb, sizeof wb, nw->name);
                    }
                    tc_toast(wb);
                }
            }
        }
        if (e_alg) {
            if (tc.view == TC_VIEW_EDIT) {
                int32_t dm = (int32_t)tc.delay_mode + e_alg;
                while (dm < 0) dm += (int32_t)TC_DLY_COUNT;
                while (dm >= (int32_t)TC_DLY_COUNT) dm -= (int32_t)TC_DLY_COUNT;
                tc.delay_mode = (uint8_t)dm;
                tc_ui.dirty = 1;
            } else if (tc.view == TC_VIEW_GROOVE) {
                int32_t gf = (int32_t)tc.groove_fill + e_alg;
                while (gf < 0) gf += 3;
                while (gf >= 3) gf -= 3;
                tc.groove_fill = (uint8_t)gf;
                tc_ui.dirty = 1;
            } else if (cur_btns & (1u << panel.btn[B_ARP])) {
                tc.arp_mode = (uint8_t)(((int32_t)tc.arp_mode + e_alg + (int32_t)TC_ARP_COUNT * 4) % (int32_t)TC_ARP_COUNT);
                tc_ui.arp_used_enc = 1;
                char ab[18]; str_cpy(ab, "ARP ", sizeof ab); tc_cat_str(ab, sizeof ab, TC_ARP_NAMES[tc.arp_mode]);
                tc_toast(ab);
            } else if (tc.play_mode == TC_PLAY_PROG && (cur_btns & (1u << panel.btn[B_SCL]))) {
                tc.prog_idx = (uint8_t)(((int32_t)tc.prog_idx + e_alg + (int32_t)TC_PROG_COUNT * 4) % (int32_t)TC_PROG_COUNT);
                tc_ui.sel_used_enc = 1;
                char pb[22]; str_cpy(pb, "P0", sizeof pb);
                { char nb[4]; fmt_int(nb, (int32_t)(tc.prog_idx + 1u)); tc_cat_str(pb, sizeof pb, nb); }
                tc_cat_str(pb, sizeof pb, " ");
                tc_cat_str(pb, sizeof pb, TC_PROG_NAMES[tc.prog_idx]);
                tc_toast(pb);
            } else {
                int32_t m = (int32_t)tc.play_mode + e_alg;
                while (m < 0) m += (int32_t)TC_PLAY_COUNT;
                while (m >= (int32_t)TC_PLAY_COUNT) m -= (int32_t)TC_PLAY_COUNT;
                tc.play_mode = (uint8_t)m;
                tc_ui.dirty = 1;
            }
        }
        if (e_sel) {
            if (tc.view == TC_VIEW_EDIT) {
                tc.auto_sub ^= 1u;
                tc_ui.dirty = 1;
            } else if (tc.build_held) {
                tc.build_bars = (tc.build_bars == 2u) ? 4u : 2u;
                tc_ui.dirty = 1;
            } else {
                int32_t ks = (int32_t)tc.key_root + ((int32_t)tc.key_minor * 12) + e_sel;
                while (ks < 0) ks += 24;
                while (ks >= 24) ks -= 24;
                tc.key_root = (uint8_t)(ks % 12);
                tc.key_minor = (uint8_t)(ks >= 12 ? 1 : 0);
                tc_ui.dirty = 1;
            }
        }
        if (tc.view == TC_VIEW_SCENES) {
            if (e_sel) {
                int32_t si = (int32_t)tc.scene_idx + e_sel;
                while (si < 0) si += 4;
                tc_scene_trigger((uint8_t)(si & 3));
            }
            if (e_k1) tc_scene_trigger(0);
            if (e_k2) tc_scene_trigger(1);
            if (e_k3) tc_scene_trigger(2);
            if (e_k4) tc_scene_trigger(3);
        } else if (tc.view == TC_VIEW_GROOVE) {
            if (e_k1) {
                int32_t gp = (int32_t)tc.groove_pat + e_k1;
                if (gp < 0) gp = 0;
                if (gp > (int32_t)TC_NGROOVES) gp = (int32_t)TC_NGROOVES;
                if (tc.groove_pat == 0u && gp > 0 && !tc_clk.ext_locked) {
                    tc.groove_playing = 1;
                    tc_groove_reset_bar();
                } else if (gp == 0) {
                    tc.groove_playing = 0;
                }
                tc.groove_pat = (uint8_t)gp;
                tc.last_knob = 0; tc.last_knob_ms = fm1_ms; tc_ui.dirty = 1;
            }
            if (e_k2) {
                int32_t nb = (int32_t)tc.int_bpm + e_k2;
                if (nb < 60) nb = 60;
                if (nb > 145) nb = 145;
                tc_clock_set_int_bpm((uint32_t)nb);
                tc.last_knob = 1; tc.last_knob_ms = fm1_ms; tc_ui.dirty = 1;
            }
            if (e_k3) {
                int32_t sw = (int32_t)tc.swing + e_k3;
                if (sw < 50) sw = 50;
                if (sw > 68) sw = 68;
                tc.swing = (uint8_t)sw;
                tc.last_knob = 2; tc.last_knob_ms = fm1_ms; tc_ui.dirty = 1;
            }
            if (e_k4) {
                tc.groove_lvl = (uint8_t)tc_clamp_u7((int32_t)tc.groove_lvl + e_k4 * 4);
                tc.last_knob = 3; tc.last_knob_ms = fm1_ms; tc_ui.dirty = 1;
            }
        } else if (tc.view == TC_VIEW_EDIT) {
            if (e_k1) { tc.layer  = (uint8_t)tc_clamp_u7((int32_t)tc.layer  + e_k1 * 4); tc.last_knob = 0; tc.last_knob_ms = fm1_ms; tc_ui.dirty = 1; }
            if (e_k2) { tc.mallet = (uint8_t)tc_clamp_u7((int32_t)tc.mallet + e_k2 * 4); tc.last_knob = 1; tc.last_knob_ms = fm1_ms; tc_ui.dirty = 1; }
            if (e_k3) { tc.hall   = (uint8_t)tc_clamp_u7((int32_t)tc.hall   + e_k3 * 4); tc.last_knob = 2; tc.last_knob_ms = fm1_ms; tc_ui.dirty = 1; }
            if (e_k4) { tc.trem   = (uint8_t)tc_clamp_u7((int32_t)tc.trem   + e_k4 * 4); tc.last_knob = 3; tc.last_knob_ms = fm1_ms; tc_ui.dirty = 1; }
        } else {
            if (e_k1) { tc.color = (uint8_t)tc_clamp_u7((int32_t)tc.color + e_k1 * 4); tc.last_knob = 0; tc.last_knob_ms = fm1_ms; tc_ui.dirty = 1; }
            if (e_k2) { tc.alive = (uint8_t)tc_clamp_u7((int32_t)tc.alive + e_k2 * 4); tc.last_knob = 1; tc.last_knob_ms = fm1_ms; tc_ui.dirty = 1; }
            if (e_k3) { tc.cloud = (uint8_t)tc_clamp_u7((int32_t)tc.cloud + e_k3 * 4); tc.last_knob = 2; tc.last_knob_ms = fm1_ms; tc_ui.dirty = 1; }
            if (e_k4) { tc.pump  = (uint8_t)tc_clamp_u7((int32_t)tc.pump  + e_k4 * 4); tc.last_knob = 3; tc.last_knob_ms = fm1_ms; tc_ui.dirty = 1; }
        }
    }

    /* 27-Key Scanner (F3..G5) with cr_sense.c velocity & PERF split deck */
    uint32_t rise = cur_notes & ~tc_ui.prev_notes;
    uint32_t fall = ~cur_notes & tc_ui.prev_notes;
    tc_ui.prev_notes = cur_notes;

    if (tc.view == TC_VIEW_PERF) {
        uint8_t pp = 0;
        for (k = 0; k < 7u; k++) if (cur_notes & (1u << k)) pp = (uint8_t)(k + 1u);
        if (pp != tc.perf_pad) { tc.perf_pad = pp; tc_ui.dirty = 1; }
    }

    for (k = 0; k < 27u; k++) {
        uint32_t bit = 1u << k;
        if (tc.view == TC_VIEW_PERF && k < 7u) {
            tc_ui.note_wait[k] = 0;
            if (tc_ui.note_sent[k]) {
                tc_ui.note_sent[k] = 0;
                tc_ev_push(TC_EV_KEY_OFF, (uint8_t)k, 0);
            }
            continue;
        }
        if (rise & bit) {
            /* In SCENES view, C4(7)/D4(9)/E4(11)/F4(12) trigger A/B/C/D 1-Bar Smooth-Morph */
            if (tc.view == TC_VIEW_SCENES && (k == 7u || k == 9u || k == 11u || k == 12u)) {
                uint8_t sc = (k == 7u) ? 0u : (k == 9u ? 1u : (k == 11u ? 2u : 3u));
                tc_scene_trigger(sc);
                continue;
            }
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

    /* Aftertouch (F3..C5, bits 0x000FFFFF) polled every 5 ms with EARLY/BAL/DEEP curve + deadzone */
    if (fm1_ms - tc_ui.last_at_ms >= 5u) {
        static const uint8_t AT_SENS_MAP[3] = {2u, 0u, 1u}; /* cr_sense: 2=High/Early, 0=Mid, 1=Low/Deep */
        static const uint8_t AT_DEAD[3]     = {4u, 10u, 16u};
        uint8_t ac = tc.at_curve <= 2u ? tc.at_curve : 1u;
        tc_ui.last_at_ms = fm1_ms;
        cr_sense_pressure_poll(fm1_ms, AT_SENS_MAP[ac]);
        uint8_t mx = 0;
        for (k = 0; k < 20u; k++) {
            if ((cur_notes & (1u << k)) && cr_sense_at[k] > mx)
                mx = cr_sense_at[k];
        }
        if (mx <= AT_DEAD[ac]) mx = 0;
        else if (ac == 2u) {
            uint32_t u = (uint32_t)(mx - AT_DEAD[ac]);
            mx = (uint8_t)((u * u * 127u) / (111u * 111u));
        }
        int32_t target_at = ((int32_t)mx * 32767) / 127;
        tc.key_at_q15 = (int16_t)(tc.key_at_q15 + ((target_at - tc.key_at_q15) >> 2));
        int32_t comb = tc.key_at_q15 > tc.midi_at_q15 ? tc.key_at_q15 : tc.midi_at_q15;
        tc.at_q15 = (int16_t)comb;
    }
}

static void tc_ui_leds(void)
{
    uint32_t k, p;
    for (p = 0; p < FM1_NCOL; p++) {
        fm1_led[p] = fm1_led_dim[p] = fm1_led_dim2[p] = fm1_led_faint[p] = 0;
    }
    #define TC_BTN_LED(bid, lit, dim) do { \
        uint32_t _id = panel.btn[bid], _c, _r; \
        for (_c = 0; _c < FM1_NCOL; _c++) \
            for (_r = 1; _r < 5u; _r++) \
                if (FM1_KEYMAP[_r][_c] == (int8_t)_id) { \
                    if (lit) fm1_led[_c] |= (uint8_t)(1u << _r); \
                    else if (dim) fm1_led_dim[_c] |= (uint8_t)(1u << _r); \
                } \
    } while (0)

    uint8_t lstate = tc_lp.slot[tc_lp.active_slot].state;
    int lp_sw_blink = (tc_lp.pending_slot != tc_lp.active_slot) && (((fm1_ms >> 7) & 1u) != 0u);
    if (tc.view == TC_VIEW_GROOVE && !tc_ui.glo_hold) {
        /* Stem-Mute LEDs: bright = active, off = muted */
        TC_BTN_LED(B_FX,  !(tc.stem_mute & 1u), 0);
        TC_BTN_LED(B_SCL, !(tc.stem_mute & 2u), 0);
        TC_BTN_LED(B_ENV, !(tc.stem_mute & 4u), 0);
        TC_BTN_LED(B_LFO, !(tc.stem_mute & 8u), 0);
    } else if (tc.space_mode) {
        uint8_t ts = tc_tape_vis.state;
        TC_BTN_LED(B_FX,  ts == 2u || ts == 4u || (ts == 1u && ((fm1_ms >> 7) & 1u)), ts == 3u);
        TC_BTN_LED(B_SCL, tc.tape_rev, 1);
        TC_BTN_LED(B_ENV, tc.tape_speed != 0u, 1);
        TC_BTN_LED(B_LFO, tc.tape_stop, 1);
    } else {
        TC_BTN_LED(B_FX,    tc.freeze, 1);
        TC_BTN_LED(B_SCL,   tc.reverse, 1);
        TC_BTN_LED(B_ENV,   tc.shimmer, 1);
        TC_BTN_LED(B_LFO,   tc.tape_stop, 1);
    }
    TC_BTN_LED(B_ARP,   tc.arp_on, 1);
    TC_BTN_LED(B_SEQ,   tc.view == TC_VIEW_PERF || tc.build_held || tc.build_q15 > 512, 1);
    TC_BTN_LED(B_REC,   lstate == TC_LP_REC || lstate == TC_LP_OVERDUB || lstate == TC_LP_ARM_REC, lstate != TC_LP_EMPTY);
    TC_BTN_LED(B_EDIT,  tc.view == TC_VIEW_EDIT, 1);
    TC_BTN_LED(B_PLAY,  lp_sw_blink || (tc_clk.beat_led_cnt > 80u && (lstate == TC_LP_PLAY || lstate == TC_LP_OVERDUB || tc_clk.beat_in_bar == 0u)),
                        lstate == TC_LP_PLAY || lstate == TC_LP_OVERDUB);
    {
        uint32_t _id, _c, _r;
        _id = panel.btn[B_OCTDN];
        for (_c = 0; _c < FM1_NCOL; _c++)
            for (_r = 1; _r < 5u; _r++)
                if (FM1_KEYMAP[_r][_c] == (int8_t)_id) {
                    if (tc.octave < 0) fm1_led[_c] |= (uint8_t)(1u << _r);
                    else if (tc.hold_on) fm1_led_dim2[_c] |= (uint8_t)(1u << _r);
                    else fm1_led_dim[_c] |= (uint8_t)(1u << _r);
                }
        _id = panel.btn[B_OCTUP];
        for (_c = 0; _c < FM1_NCOL; _c++)
            for (_r = 1; _r < 5u; _r++)
                if (FM1_KEYMAP[_r][_c] == (int8_t)_id) {
                    if (tc.octave > 0) fm1_led[_c] |= (uint8_t)(1u << _r);
                    else if (tc.hold_on) fm1_led_dim2[_c] |= (uint8_t)(1u << _r);
                    else fm1_led_dim[_c] |= (uint8_t)(1u << _r);
                }
    }
    TC_BTN_LED(B_HOME,  (fm1_in.buttons & (1u << panel.btn[B_HOME])) != 0, 1);
    {
        uint32_t _id = panel.btn[B_GLO], _c, _r;
        for (_c = 0; _c < FM1_NCOL; _c++)
            for (_r = 1; _r < 5u; _r++)
                if (FM1_KEYMAP[_r][_c] == (int8_t)_id) {
                    if (tc_ui.glo_hold || tc.view == TC_VIEW_GROOVE) fm1_led[_c] |= (uint8_t)(1u << _r);
                    else if (tc.groove_playing && tc.groove_pat > 0u) fm1_led_dim2[_c] |= (uint8_t)(1u << _r);
                    else fm1_led_dim[_c] |= (uint8_t)(1u << _r);
                }
    }
    TC_BTN_LED(B_SAVE,  tc.view == TC_VIEW_SCENES || tc_ui.save_done, 1);

    /* 27-LED Live Scale & Loop Guide: 0=off, 1=scale (faint/dim), 2=loop (dim2), 3=pressed/hold (lit) */
    uint32_t loop_mask = 0;
    uint32_t active_mask = fm1_in.notes | tc.hold_key_mask;
    if (tc.led_guide) {
        uint32_t vi;
        int32_t base = 53 + (int32_t)tc.octave * 12;
        for (vi = 0; vi < TC_NVOICE; vi++) {
            if (tc_v[vi].active && tc_v[vi].gate && tc_v[vi].src == TC_SRC_LOOP) {
                int32_t idx = (int32_t)tc_v[vi].note - base;
                while (idx < 0) idx += 12;
                while (idx >= 27) idx -= 12;
                if (idx >= 0 && idx < 27) loop_mask |= (1u << idx);
            }
        }
    }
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
                    if (tc.view == TC_VIEW_PERF && k < 7u) {
                        if (tc.perf_pad == (uint8_t)(k + 1u)) fm1_led[_c] |= (uint8_t)(1u << _r);
                        else fm1_led_dim2[_c] |= (uint8_t)(1u << _r);
                    }
                    else if ((active_mask >> k) & 1u) fm1_led[_c] |= (uint8_t)(1u << _r);
                    else if (tc.play_mode == TC_PLAY_PROG) {
                        uint32_t mpc = (53u + k) % 12u;
                        if (mpc == 0u || mpc == 2u || mpc == 4u || mpc == 5u) {
                            uint8_t cs = (mpc == 0u) ? 0u : (mpc == 2u ? 1u : (mpc == 4u ? 2u : 3u));
                            if (tc.hold_on && tc.prog_step_cur == cs) fm1_led[_c] |= (uint8_t)(1u << _r);
                            else fm1_led_dim2[_c] |= (uint8_t)(1u << _r);
                        } else if (mpc == 7u || mpc == 9u || mpc == 11u) {
                            fm1_led_faint[_c] |= (uint8_t)(1u << _r);
                        }
                    }
                    else if (tc.scale_lock == 1u) {
                        uint32_t mpc = (53u + k) % 12u;
                        int is_wh = (mpc == 0u || mpc == 2u || mpc == 4u || mpc == 5u || mpc == 7u || mpc == 9u || mpc == 11u);
                        if (mpc == 0u) fm1_led_dim2[_c] |= (uint8_t)(1u << _r);
                        else if (is_wh) fm1_led_dim[_c] |= (uint8_t)(1u << _r);
                    }
                    else if (tc.led_guide && ((loop_mask >> k) & 1u)) fm1_led_dim2[_c] |= (uint8_t)(1u << _r);
                    else if (tc.led_guide && is_tonic) fm1_led_dim[_c] |= (uint8_t)(1u << _r);
                    else if (tc.led_guide && in_sc) fm1_led_faint[_c] |= (uint8_t)(1u << _r);
                }
            }
        }
    }
    #undef TC_BTN_LED
}

/* Integer ring primitive for the Living Sound Aura (zero float!) */
static void tc_aura_ring(int32_t cx, int32_t cy, int32_t r, uint16_t c, int32_t thick)
{
    int32_t x = r, y = 0, err = 1 - r;
    if (r < 2) return;
    while (x >= y) {
        int32_t t;
        for (t = 0; t < thick; t++) {
            cv_pset(cx + x, cy + y + t, c); cv_pset(cx - x, cy + y + t, c);
            cv_pset(cx + x, cy - y - t, c); cv_pset(cx - x, cy - y - t, c);
            cv_pset(cx + y, cy + x + t, c); cv_pset(cx - y, cy + x + t, c);
            cv_pset(cx + y, cy - x - t, c); cv_pset(cx - y, cy - x - t, c);
        }
        y++;
        if (err < 0) err += 2 * y + 1;
        else { x--; err += 2 * (y - x + 1); }
    }
}

/* Draw one horizontal strip of the Living Sound Aura (cv_oy offsets strip coords) */
static void tc_draw_aura_strip(int32_t strip_y, const tc_world_t *w, const tc_pal_t *pal)
{
    int32_t cx = 120, cy = 78 - strip_y;
    int32_t pump_in = (32767 - tc_pump_gain_q15) >> 11; /* 0..15 px contraction */
    int32_t rms_lift = (int32_t)tc.audio_rms_q15 >> 11; /* 0..15 px live RMS breathing! */
    int32_t cloud_r = 22 + (int32_t)((tc.cloud * 20u) >> 7) + (rms_lift >> 1) - (pump_in >> 1);
    int32_t at_glow = tc.at_q15 >> 12; /* 0..7 */
    uint16_t acc = tc.perf_pad ? pal->verm : tc_world_accent(pal, w->family);
    if (cloud_r < 14) cloud_r = 14;
    if (cloud_r > 54) cloud_r = 54;

    /* 3 concentric breathing rings driven by REAL live audio RMS + PUMP + AT (or Tape Loop Ring!) */
    uint8_t t_st = tc_tape_vis.state;
    if (tc.space_mode == 1u) {
        uint16_t tc_col = (t_st == 2u) ? pal->verm : (t_st == 4u ? pal->k2 : (t_st == 1u ? pal->gold : pal->emer));
        int32_t tr = 34;
        tc_aura_ring(cx, cy, tr + 5, pal->bdr, 1);
        tc_aura_ring(cx, cy, tr, t_st ? tc_col : pal->stone, t_st ? 2 : 1);
        tc_aura_ring(cx, cy, 14, pal->card, 1);
        if (t_st >= 2u) {
            uint32_t ang_idx = ((uint32_t)tc_tape_vis.head_q12 >> 4) & 255u;
            int32_t sx = TC_SIN[(ang_idx + 64u) & 255u];
            int32_t sy_v = TC_SIN[ang_idx];
            int32_t hx = cx + ((sx * tr) >> 15);
            int32_t hy = cy + ((sy_v * tr) >> 15);
            if (hy > -6 && hy < 70)
                cv_rrect(hx - 4, hy - 4, 8, 8, 4, tc_col, pal->bg);
        }
    } else {
        uint16_t r_outer = tc.freeze ? pal->gold : (tc.perf_pad ? pal->verm : pal->bdr);
        uint16_t r_mid   = tc.shimmer ? pal->gold : acc;
        tc_aura_ring(cx, cy, cloud_r + 10 + (rms_lift >> 1) + (at_glow >> 1), r_outer, 1);
        tc_aura_ring(cx, cy, cloud_r, r_mid, rms_lift > 6 ? 3 : 2);
        tc_aura_ring(cx, cy, cloud_r - 12 > 8 ? cloud_r - 12 : 8, pal->card, 1);
    }

    /* Compact Engine badge (top-left) & Mode/Play badge (top-right) of Aura strip */
    {
        int32_t fy = 31 - strip_y;
        if (fy > -16 && fy < 64) {
            if (tc.space_mode) {
                uint16_t fc = (t_st == 2u) ? pal->verm : (t_st == 4u ? pal->k2 : pal->emer);
                cv_rrect(8, fy, 42, 13, 4, fc, pal->bg);
                cv_text_c(29, fy + 1, &AF_S, "TAPE", pal->cream, fc);
            } else if (tc.dx7_live) {
                cv_rrect(8, fy, 58, 13, 4, pal->verm, pal->bg);
                cv_text_c(37, fy + 1, &AF_S, "DX7 LIVE", pal->cream, pal->verm);
            } else {
                uint8_t eb = w->eng_badge < TC_ENG_COUNT ? w->eng_badge : 0u;
                uint16_t ec = tc_eng_col(pal, eb);
                cv_rrect(8, fy, 36, 13, 4, ec, pal->bg);
                cv_text_c(26, fy + 1, &AF_S, TC_ENG_BADGES[eb], pal->cream, ec);
            }
            cv_rrect(184, fy, 48, 13, 4, pal->card, pal->bg);
            cv_text_c(208, fy + 1, &AF_S, TC_PLAY_NAMES[tc.play_mode % TC_PLAY_COUNT], pal->ink, pal->card);
        }
    }

    /* Organic grain sparkles orbiting inside the Aura well (CLOUD mode only) */
    uint32_t k;
    for (k = 0; !tc.space_mode && k < TC_NGRAINS; k++) {
        uint8_t amp = tc_grain_vis[k].amp;
        if (amp < 12u) continue;
        int32_t gx = 10 + (int32_t)tc_grain_vis[k].x;
        int32_t gy = 34 + (int32_t)tc_grain_vis[k].y - strip_y;
        if (gy < -6 || gy > 70) continue;
        uint8_t tag = tc_grain_vis[k].tag;
        uint16_t gc = tag == 3u ? pal->gold : (tag == 2u ? pal->gold : (tag == 1u ? pal->k2 : acc));
        int32_t sz = amp > 85u ? 5 : 3;
        cv_rrect(gx - sz / 2, gy - sz / 2, sz, sz, sz / 2, gc, pal->bg);
    }

    /* Crisp chord name & mode subtitle centered on the Aura (or Vermilion Build-Up arc!) */
    if (tc.build_q15 > 512) {
        int32_t bar_y = 66 - strip_y;
        int32_t bw = ((int32_t)tc.build_q15 * 176) >> 15;
        if (bar_y > -28 && bar_y < 68) {
            cv_rrect(28, bar_y - 2, 184, 30, 8, pal->card, pal->bg);
            cv_frame(28, bar_y - 2, 184, 30, pal->verm);
            cv_rect(32, bar_y + 20, bw > 176 ? 176 : bw, 4, pal->verm);
            char bb[22];
            str_cpy(bb, "BUILD ", sizeof bb);
            char t1[4]; fmt_int(t1, 1 + (((int32_t)tc.build_q15 * (int32_t)tc.build_bars) >> 15));
            tc_cat_str(bb, sizeof bb, t1);
            tc_cat_str(bb, sizeof bb, " > DROP");
            cv_text_c(120, bar_y + 4, &AF_S, bb, pal->verm, pal->card);
        }
    } else if (tc_ui.toast_until && (int32_t)(tc_ui.toast_until - fm1_ms) > 0) {
        int32_t ty = 64 - strip_y;
        if (ty > -30 && ty < 68) {
            cv_rrect(22, ty, 196, 28, 8, pal->ink, pal->bg);
            cv_text_c(120, ty + 7, &AF_S, tc_ui.toast, pal->cream, pal->ink);
        }
    } else {
        int32_t ty = 62 - strip_y;
        if (ty > -32 && ty < 68)
            cv_text_c(120, ty, &AF_L, tc.last_chord_str, pal->ink, pal->bg);
        int32_t sy = 96 - strip_y;
        if (sy > -20 && sy < 68) {
            char sub[32];
            str_cpy(sub, TC_PLAY_NAMES[tc.play_mode % TC_PLAY_COUNT], sizeof sub);
            tc_cat_str(sub, sizeof sub, " / ");
            tc_cat_str(sub, sizeof sub, TC_NOTE_NAMES[tc.key_root % 12u]);
            tc_cat_str(sub, sizeof sub, tc.key_minor ? "m" : "M");
            if (tc.arp_on) {
                tc_cat_str(sub, sizeof sub, " / ");
                tc_cat_str(sub, sizeof sub, TC_ARP_NAMES[tc.arp_mode % TC_ARP_COUNT]);
            }
            if (tc.octave != 0) {
                char ob[6];
                tc_cat_str(sub, sizeof sub, tc.octave > 0 ? " +" : " ");
                fmt_int(ob, tc.octave);
                tc_cat_str(sub, sizeof sub, ob);
            }
            if (tc.stem_mute) tc_cat_str(sub, sizeof sub, " [M]");
            cv_text_c(120, sy, &AF_S, sub, pal->stone, pal->bg);
        }
    }
}

static void tc_draw_edit_strip(int32_t strip_y, const tc_pal_t *pal)
{
    static const char *const SL[4] = {"ENV", "RES", "HALL", "MOTN"};
    uint16_t SC[4] = {pal->k1, pal->k2, pal->k3, pal->k4};
    uint8_t  SV[4] = {tc.layer, tc.mallet, tc.hall, tc.trem};
    int32_t y0 = 32 - strip_y;
    uint32_t k;

    cv_rrect(8, y0, 224, 120, 10, pal->card, pal->bg);
    cv_frame(8, y0, 224, 120, pal->bdr);
    cv_text_on(18, y0 + 8, &AF_M, "SCULPT", pal->ink, pal->card);
    {
        char db[14];
        uint16_t d_bg = tc.delay_mode ? pal->k1 : pal->bg;
        uint16_t d_fg = tc.delay_mode ? pal->cream : pal->stone;
        str_cpy(db, "DLY:", sizeof db);
        tc_cat_str(db, sizeof db, TC_DLY_NAMES[tc.delay_mode % TC_DLY_COUNT]);
        cv_rrect(92, y0 + 7, 74, 15, 4, d_bg, pal->card);
        cv_text_c(129, y0 + 8, &AF_S, db, d_fg, d_bg);

        uint16_t s_bg = tc.auto_sub ? pal->k4 : pal->bg;
        uint16_t s_fg = tc.auto_sub ? pal->cream : pal->stone;
        cv_rrect(170, y0 + 7, 52, 15, 4, s_bg, pal->card);
        cv_text_c(196, y0 + 8, &AF_S, tc.auto_sub ? "SUB:-1" : "SUB:OF", s_fg, s_bg);
    }
    cv_rect(18, y0 + 27, 204, 1, pal->bdr);
    for (k = 0; k < 4u; k++) {
        int32_t ry = y0 + 34 + (int32_t)k * 18;
        if (ry < -18 || ry > 68) continue;
        cv_text_on(18, ry, &AF_S, SL[k], pal->ink, pal->card);
        int32_t bw = (int32_t)((SV[k] * 116u) / 127u);
        cv_rrect(72, ry + 3, 116, 7, 3, pal->bg, pal->card);
        if (bw > 2) cv_rrect(72, ry + 3, bw, 7, 3, SC[k], pal->bg);
        char vb[6];
        fmt_int(vb, (int32_t)((SV[k] * 100u + 63u) / 127u));
        cv_text_r(222, ry, &AF_S, vb, pal->stone, pal->card);
    }
    cv_text_c(120, y0 + 104, &AF_S, "ALG:DLY  SEL:SUB  EDIT/HOME", pal->stone, pal->card);
}

static void tc_draw_groove_strip(int32_t strip_y, const tc_pal_t *pal)
{
    int32_t y0 = 32 - strip_y;
    char b[28];

    cv_rrect(8, y0, 224, 120, 10, pal->card, pal->bg);
    cv_frame(8, y0, 224, 120, pal->bdr);
    cv_text_on(18, y0 + 8, &AF_M, "GROOVE", pal->ink, pal->card);
    {
        static const char *const FL[3] = {"FILL:OF", "FILL:4B", "FILL:8B"};
        uint16_t fbg = tc.groove_fill ? pal->k2 : pal->bg;
        uint16_t ffg = tc.groove_fill ? pal->cream : pal->stone;
        cv_rrect(108, y0 + 7, 54, 15, 4, fbg, pal->card);
        cv_text_c(135, y0 + 8, &AF_S, FL[tc.groove_fill % 3u], ffg, fbg);
    }
    cv_text_r(222, y0 + 10, &AF_S, tc.groove_playing && tc.groove_pat ? "PLAY" : "GLO/HM",
              tc.groove_playing && tc.groove_pat ? pal->emer : pal->stone, pal->card);
    cv_rect(18, y0 + 27, 204, 1, pal->bdr);

    if (tc.groove_pat == 0u) {
        cv_text_c(120, y0 + 48, &AF_M, "BEAT OFF", pal->stone, pal->card);
        cv_text_c(120, y0 + 74, &AF_S, "TURN K1 FOR 01..08", pal->stone, pal->card);
    } else {
        b[0] = (char)('0' + (tc.groove_pat / 10u));
        b[1] = (char)('0' + (tc.groove_pat % 10u));
        b[2] = ' '; b[3] = 0;
        tc_cat_str(b, sizeof b, TC_GRV_NAMES[tc.groove_pat - 1u]);
        cv_text_c(120, y0 + 42, &AF_M, b, pal->ink, pal->card);
        /* 16-step tactile dot indicator */
        uint32_t st;
        const tc_grv_pat_t *gp = (tc.groove_pat >= 9u) ? &tc_user_grv : &TC_GROOVES[tc.groove_pat - 1u];
        for (st = 0; st < 16u; st++) {
            int32_t dx = 18 + (int32_t)st * 13;
            int act = (tc.groove_playing && ((tc_grv.step + 15u) & 15u) == st);
            uint16_t col = act ? pal->verm : (gp->kick[st] ? pal->k1 : (gp->snare[st] ? pal->k2 : pal->bdr));
            cv_rrect(dx, y0 + 74, 9, 10, 2, col, pal->card);
        }
    }
    /* 4 Live Stem-Mute chips mapped to FX / SEL / ENV / LFO while GROOVE is open */
    {
        static const char *const SM[4] = {"BASE", "DUBS", "DRMS", "ARP"};
        uint32_t m;
        for (m = 0; m < 4u; m++) {
            int32_t mx = 16 + (int32_t)m * 53;
            int on = !(tc.stem_mute & (1u << m));
            uint16_t mbg = on ? pal->emer : pal->bg;
            uint16_t mfg = on ? pal->cream : pal->stone;
            cv_rrect(mx, y0 + 93, 49, 18, 5, mbg, pal->card);
            cv_text_c(mx + 24, y0 + 96, &AF_S, SM[m], mfg, mbg);
        }
    }
}

static void tc_draw_system_strip(int32_t strip_y, const tc_pal_t *pal)
{
    static const char *const ATC[3] = {"ERL", "BAL", "DEP"};
    static const char *const VLC[3] = {"SFT", "LIN", "HRD"};
    static const char *const TONE[3] = {"WARM", "STD", "AIR"};
    int32_t y0 = 32 - strip_y;
    char b[28];

    cv_rrect(8, y0, 224, 120, 10, pal->card, pal->bg);
    cv_frame(8, y0, 224, 120, pal->ink);
    cv_text_on(18, y0 + 8, &AF_M, "SYSTEM", pal->ink, pal->card);
    cv_text_r(222, y0 + 10, &AF_S, "HOLD SAVE", pal->verm, pal->card);
    cv_rect(18, y0 + 27, 204, 1, pal->bdr);

    str_cpy(b, "MIDI: ", sizeof b);
    if (tc.midi_ch == 0u) tc_cat_str(b, sizeof b, "OMNI");
    else { char t[6]; fmt_int(t, tc.midi_ch); tc_cat_str(b, sizeof b, t); }
    cv_text_on(18, y0 + 34, &AF_S, b, pal->ink, pal->card);

    str_cpy(b, "CLK: ", sizeof b);
    tc_cat_str(b, sizeof b, tc.clk_force_int ? "INT" : "AUTO");
    cv_text_r(222, y0 + 34, &AF_S, b, pal->ink, pal->card);

    str_cpy(b, "AT:", sizeof b);
    tc_cat_str(b, sizeof b, ATC[tc.at_curve % 3u]);
    tc_cat_str(b, sizeof b, " V:");
    tc_cat_str(b, sizeof b, VLC[tc.vel_curve % 3u]);
    cv_text_on(18, y0 + 50, &AF_S, b, pal->ink, pal->card);

    str_cpy(b, "TONE: ", sizeof b);
    tc_cat_str(b, sizeof b, TONE[tc.master_tone % 3u]);
    cv_text_r(222, y0 + 50, &AF_S, b, pal->k1, pal->card);

    str_cpy(b, "THEME: ", sizeof b);
    tc_cat_str(b, sizeof b, tc.theme_dusk ? "DUSK" : "DAY");
    cv_text_on(18, y0 + 66, &AF_S, b, pal->k2, pal->card);

    str_cpy(b, "LOOP: ", sizeof b);
    if (tc.loop_bars == 0u) tc_cat_str(b, sizeof b, "AUTO");
    else { char t[6]; fmt_int(t, tc.loop_bars); tc_cat_str(b, sizeof b, t); tc_cat_str(b, sizeof b, "B"); }
    tc_cat_str(b, sizeof b, tc.loop_multi ? " MUL" : " FLW");
    cv_text_r(222, y0 + 66, &AF_S, b, pal->ink, pal->card);

    str_cpy(b, "LED: ", sizeof b);
    tc_cat_str(b, sizeof b, tc.led_guide ? "ON" : "OFF");
    cv_text_on(18, y0 + 80, &AF_S, b, tc.led_guide ? pal->emer : pal->stone, pal->card);

    str_cpy(b, "SCL:", sizeof b);
    tc_cat_str(b, sizeof b, tc.scale_lock ? "WHT" : "OFF");
    tc_cat_str(b, sizeof b, " P:");
    tc_cat_str(b, sizeof b, tc.prog_auto_step ? "1B" : "MN");
    cv_text_r(222, y0 + 80, &AF_S, b, tc.scale_lock || tc.prog_auto_step ? pal->k1 : pal->stone, pal->card);

    str_cpy(b, "CPU C0:", sizeof b);
    { char t[6]; fmt_int(t, (int32_t)tc.cpu0_pct); tc_cat_str(b, sizeof b, t); }
    tc_cat_str(b, sizeof b, "% C1:");
    { char t[6]; fmt_int(t, (int32_t)tc.cpu1_pct); tc_cat_str(b, sizeof b, t); }
    tc_cat_str(b, sizeof b, "% D:");
    { char t[6]; fmt_int(t, (int32_t)tc.audio_drops); tc_cat_str(b, sizeof b, t); }
    cv_text_c(120, y0 + 99, &AF_S, b, tc.audio_drops ? pal->verm : pal->emer, pal->card);
}

static void tc_draw_perf_strip(int32_t strip_y, const tc_pal_t *pal)
{
    int32_t y0 = 32 - strip_y;
    uint32_t k;
    cv_rrect(8, y0, 224, 120, 10, pal->card, pal->bg);
    cv_frame(8, y0, 224, 120, tc.perf_pad ? pal->verm : pal->bdr);
    cv_text_on(18, y0 + 8, &AF_M, "PERF FX", pal->ink, pal->card);
    cv_text_r(222, y0 + 10, &AF_S, tc.perf_pad ? TC_PERF_NAMES[(tc.perf_pad - 1u) % 7u] : "F3-B3 / SEQ",
              tc.perf_pad ? pal->verm : pal->stone, pal->card);
    cv_rect(18, y0 + 27, 204, 1, pal->bdr);

    /* Live mini waveform scope */
    int32_t wy = y0 + 46;
    if (wy > -20 && wy < 70) {
        int32_t sx;
        for (sx = 0; sx < 200; sx += 2) {
            int32_t sv = scope_buf[(sx * 128 / 200) & (SCOPE_N - 1u)] >> 10;
            if (sv > 12) sv = 12;
            if (sv < -12) sv = -12;
            cv_rect(20 + sx, wy - (sv < 0 ? -sv : 0), 2, (sv < 0 ? -sv : sv) + 2, tc.perf_pad ? pal->verm : pal->k1);
        }
    }

    /* 7 Bold SP-404 Momentary Pad Cards (F3..B3) */
    for (k = 0; k < 7u; k++) {
        int32_t px = 14 + (int32_t)k * 31;
        int act = (tc.perf_pad == (uint8_t)(k + 1u));
        uint16_t pbg = act ? pal->verm : pal->bg;
        uint16_t pfg = act ? pal->cream : pal->ink;
        cv_rrect(px, y0 + 68, 28, 38, 5, pbg, pal->card);
        cv_text_c(px + 14, y0 + 81, &AF_S, TC_PERF_NAMES[k], pfg, pbg);
    }
}

static void tc_draw_scenes_strip(int32_t strip_y, const tc_pal_t *pal)
{
    static const char *const SL[4] = {"A", "B", "C", "D"};
    uint16_t SC[4] = {pal->k1, pal->gold, pal->k2, pal->emer};
    int32_t y0 = 32 - strip_y;
    uint32_t k;

    cv_rrect(8, y0, 224, 120, 10, pal->card, pal->bg);
    cv_frame(8, y0, 224, 120, pal->bdr);
    {
        char sb[26];
        const tc_song_info_t *si = &tc_song_info[tc.song_slot % TC_NUM_SONGS];
        str_cpy(sb, "SNG", sizeof sb);
        { char t[4]; fmt_int(t, (int32_t)(tc.song_slot + 1u)); tc_cat_str(sb, sizeof sb, t); }
        tc_cat_str(sb, sizeof sb, ":");
        if (si->valid) {
            char t[6]; fmt_int(t, (int32_t)si->bpm);
            tc_cat_str(sb, sizeof sb, t);
            tc_cat_str(sb, sizeof sb, "BPM");
        } else {
            tc_cat_str(sb, sizeof sb, "EMPTY");
        }
        cv_text_on(16, y0 + 8, &AF_S, sb, si->valid ? pal->emer : pal->stone, pal->card);
    }
    cv_text_r(224, y0 + 8, &AF_S, "PRE:SNG PLY:LD", pal->stone, pal->card);
    for (k = 0; k < 4u; k++) {
        int32_t tx = 16 + (int32_t)(k & 1u) * 106;
        int32_t ty = y0 + 30 + (int32_t)(k >> 1) * 38;
        int act = (tc.scene_idx == k);
        uint16_t bg = act ? SC[k] : pal->bg;
        uint16_t fg = act ? pal->cream : pal->ink;
        if (ty < -38 || ty > 68) continue;
        cv_rrect(tx, ty, 100, 32, 6, bg, pal->card);
        cv_text_on(tx + 8, ty + 3, &AF_S, SL[k], fg, bg);
        cv_text_on(tx + 22, ty + 3, &AF_S, tc_scenes[k].name, fg, bg);
        cv_text_on(tx + 8, ty + 17, &AF_S, TC_WORLDS[tc_scenes[k].world % TC_NWORLDS].name, act ? pal->cream : pal->stone, bg);
    }
    /* Live 1-Bar Morph Progress Bar */
    int32_t my = y0 + 108;
    if (my > -12 && my < 68) {
        cv_rect(16, my, 208, 5, pal->bg);
        if (tc.morph_active && tc.morph_len > 0u) {
            int32_t mw = (int32_t)((tc.morph_pos * 208u) / tc.morph_len);
            if (mw > 208) mw = 208;
            cv_rect(16, my, mw, 5, SC[tc.scene_idx & 3u]);
        }
    }
}

static void tc_ui_draw(void)
{
    /* Calm ~28 Hz refresh rate so SPI DMA never competes with audio */
    if (!tc_ui.dirty && !tc.ui_dirty_cc && (fm1_ms - tc_ui.last_draw_ms < 35u))
        return;
    tc_ui.last_draw_ms = fm1_ms;
    tc_ui.dirty = 0;
    tc.ui_dirty_cc = 0;

    const tc_pal_t *pal = tc.theme_dusk ? &TC_PAL_DUSK : &TC_PAL_DAY;
    const tc_world_t *w = &TC_WORLDS[tc.world % TC_NWORLDS];
    uint16_t acc = tc_world_accent(pal, w->family);
    char b[28];

    ux.bg = pal->bg;
    ux.text = pal->ink;
    ux.theme = acc;
    ux.gen++;

    /* Strip 0: Slim Ceramic Header (y=0..27, 28 px) */
    cv_begin(240, 28, pal->bg);
    cv_rrect(6, 10, 6, 6, 3, tc.dx7_live ? pal->verm : acc, pal->bg);
    if (tc.dx7_live) {
        str_cpy(b, tc_dx7_live_name, sizeof b);
    } else {
        uint32_t wn = (uint32_t)tc.world + 1u;
        b[0] = (char)('0' + (wn / 10u));
        b[1] = (char)('0' + (wn % 10u));
        b[2] = ' ';
        b[3] = 0;
        if (w->eng_badge == TC_ENG_DX7) {
            char nm[12];
            tc_dx7_slot_name(w->eng_preset, nm);
            tc_cat_str(b, sizeof b, nm);
        } else {
            tc_cat_str(b, sizeof b, w->name);
        }
    }
    /* Clip title neatly before loop pill at x=112 */
    if (b[15] != 0) b[15] = 0;
    cv_text_on(15, 6, &AF_S, b, pal->ink, pal->bg);

    /* Compact Dual-Loop Slot pill (A/B) at x=112..152 when active or pending switch */
    {
        const tc_loop_slot_t *ls = &tc_lp.slot[tc_lp.active_slot];
        const tc_loop_slot_t *os = &tc_lp.slot[tc_lp.active_slot ^ 1u];
        if (ls->state != TC_LP_EMPTY || tc_lp.active_slot != 0u || os->state != TC_LP_EMPTY) {
            char lp[12];
            uint16_t lp_bg = (ls->state == TC_LP_PLAY) ? pal->emer : pal->card;
            uint16_t lp_fg = (ls->state == TC_LP_PLAY) ? pal->cream : pal->ink;
            int sw_pend = (tc_lp.pending_slot != tc_lp.active_slot);
            lp[0] = tc_lp.active_slot ? 'B' : 'A';
            lp[1] = ' ';
            lp[2] = 0;
            if (ls->state == TC_LP_REC) { lp_bg = pal->verm; lp_fg = pal->cream; }
            else if (ls->state == TC_LP_OVERDUB) { lp_bg = pal->k2; lp_fg = pal->cream; }
            else if (ls->state == TC_LP_ARM_REC) { lp_bg = pal->gold; lp_fg = pal->cream; tc_cat_str(lp, sizeof lp, "ARM"); }
            if (sw_pend && ((fm1_ms >> 8) & 1u)) { lp_bg = pal->gold; lp_fg = pal->cream; }
            if (ls->state == TC_LP_EMPTY) {
                tc_cat_str(lp, sizeof lp, "--");
            } else if (ls->state != TC_LP_ARM_REC) {
                char t1[4];
                fmt_int(t1, ls->cur_bar); tc_cat_str(lp, sizeof lp, t1);
                tc_cat_str(lp, sizeof lp, "/");
                fmt_int(t1, ls->bars ? ls->bars : (tc.loop_bars ? tc.loop_bars : 4)); tc_cat_str(lp, sizeof lp, t1);
            }
            cv_rrect(112, 4, 40, 18, 6, lp_bg, pal->bg);
            cv_text_c(132, 7, &AF_S, lp, lp_fg, lp_bg);
        }
    }

    /* Sync pill (x=156..218) with beat/groove dot inside at x=211 */
    uint16_t sp_bg = tc_clk.ext_locked ? pal->emer : pal->card;
    uint16_t sp_fg = tc_clk.ext_locked ? pal->cream : pal->ink;
    cv_rrect(156, 4, 62, 18, 6, sp_bg, pal->bg);
    fmt_int(b, (int32_t)tc_clk.bpm_display);
    tc_cat_str(b, sizeof b, tc_clk.ext_locked ? " EXT" : " INT");
    cv_text_c(183, 7, &AF_S, b, sp_fg, sp_bg);
    {
        uint16_t dot_c = (tc.groove_playing && tc_grv.pulse_cnt > 4u)
            ? pal->k2 : (tc_clk.beat_led_cnt > 80u ? (tc_clk.ext_locked ? pal->cream : pal->emer) : pal->bdr);
        cv_rrect(210, 10, 5, 5, 2, dot_c, sp_bg);
    }

    /* Minimal 4-bar battery icon (x=222..237, verified fm1_an.batt thresholds 591/561/531/505) */
    {
        int32_t br = tc.batt_raw;
        cv_frame(222, 8, 13, 10, br > 0 && br < 505 ? pal->verm : pal->stone);
        cv_rect(235, 11, 2, 4, br > 0 && br < 505 ? pal->verm : pal->stone);
        if (br > 0) {
            int bars = (br >= 591) ? 4 : (br >= 561 ? 3 : (br >= 531 ? 2 : 1));
            uint16_t bc = (br < 505) ? pal->verm : (bars == 2 ? pal->gold : pal->emer);
            int bi;
            for (bi = 0; bi < bars; bi++)
                cv_rect(224 + bi * 2 + (bi > 1 ? 1 : 0), 10, 2, 6, bc);
        }
    }
    cv_rect(6, 26, 228, 1, pal->bdr);
    cv_blit(0, 0);

    /* Strip 1 (y=28..91, 64 px) & Strip 2 (y=92..155, 64 px) */
    int32_t sy;
    for (sy = 28; sy <= 92; sy += 64) {
        cv_begin(240, 64, pal->bg);
        if (tc_ui.glo_hold)                 tc_draw_system_strip(sy, pal);
        else if (tc.view == TC_VIEW_PERF)   tc_draw_perf_strip(sy, pal);
        else if (tc.view == TC_VIEW_EDIT)   tc_draw_edit_strip(sy, pal);
        else if (tc.view == TC_VIEW_SCENES) tc_draw_scenes_strip(sy, pal);
        else if (tc.view == TC_VIEW_GROOVE) tc_draw_groove_strip(sy, pal);
        else                                tc_draw_aura_strip(sy, w, pal);
        cv_blit(0, (uint32_t)sy);
    }

    /* Strip 3: Aftertouch Bar + 5 Status Chips (y=156..175, 20 px) */
    cv_begin(240, 20, pal->bg);
    cv_rect(10, 0, 220, 2, pal->card);
    int32_t atw = ((int32_t)tc.at_q15 * 220) >> 15;
    if (atw > 0) cv_rect(10, 0, atw > 220 ? 220 : atw, 2, tc.shimmer ? pal->gold : acc);
    {
        uint8_t ts = tc_tape_vis.state;
        static const char *const TPL[5] = {"TAP", "ARM", "REC", "PLY", "DUB"};
        static const char *const SPL[3] = {"1X", "0.5", "2X"};
        const char *p1 = tc.space_mode ? TPL[ts % 5u] : "FRZ";
        const char *p2 = "REV";
        const char *p3 = tc.space_mode ? SPL[tc.tape_speed % 3u] : "SHM";
        const char *PL[5] = {"HLD", p1, p2, p3, "STP"};
        uint16_t c1 = tc.space_mode
            ? (ts == 2u ? pal->verm : (ts == 4u ? pal->k2 : (ts == 1u ? pal->gold : pal->emer)))
            : pal->gold;
        uint16_t PC[5] = {pal->k1, c1, pal->k2, tc.space_mode ? pal->k1 : pal->gold, pal->verm};
        uint8_t  PO[5] = {
            tc.hold_on,
            tc.space_mode ? (ts > 0u) : tc.freeze,
            tc.space_mode ? tc.tape_rev : tc.reverse,
            tc.space_mode ? (tc.tape_speed != 0u) : tc.shimmer,
            tc.tape_stop
        };
        uint32_t k;
        for (k = 0; k < 5u; k++) {
            int32_t px = 6 + (int32_t)k * 46;
            uint16_t bg = PO[k] ? PC[k] : pal->card;
            uint16_t fg = PO[k] ? pal->cream : pal->stone;
            cv_rrect(px, 4, 43, 14, 4, bg, pal->bg);
            cv_text_c(px + 21, 5, &AF_S, PL[k], fg, bg);
        }
    }
    cv_blit(0, 156);

    /* Strip 4: Tactile 4-Card Ceramic Bottom Dock (y=176..239, 64 px) */
    {
        int is_ed = (tc.view == TC_VIEW_EDIT);
        int is_gr = (tc.view == TC_VIEW_GROOVE);
        static const char *const KL_JAM[4]  = {"COLOR", "ALIVE", "CLOUD", "PUMP"};
        static const char *const KL_ED[4]   = {"ENV", "RES", "HALL", "MOTN"};
        static const char *const KL_GR[4]   = {"BEAT", "BPM", "SWING", "LEVEL"};
        const char *const *KL = is_gr ? KL_GR : (is_ed ? KL_ED : KL_JAM);
        uint16_t KC[4] = {pal->k1, pal->k2, pal->k3, pal->k4};
        uint8_t  KV[4] = {
            is_gr ? (uint8_t)((tc.groove_pat * 127u) / TC_NGROOVES) : (is_ed ? tc.layer  : tc.color),
            is_gr ? (uint8_t)(((tc.int_bpm - 60u) * 127u) / 85u)     : (is_ed ? tc.mallet : tc.alive),
            is_gr ? (uint8_t)(((tc.swing - 50u) * 127u) / 18u)       : (is_ed ? tc.hall   : tc.cloud),
            is_gr ? tc.groove_lvl                                    : (is_ed ? tc.trem   : tc.pump)
        };
        uint32_t k, seg;
        int32_t hi_on = (fm1_ms - tc.last_knob_ms < 600u);

        cv_begin(240, 64, pal->bg);
        for (k = 0; k < 4u; k++) {
            int32_t x = 4 + (int32_t)k * 58;
            int32_t wcard = 55;
            cv_rrect(x, 4, wcard, 56, 7, pal->card, pal->bg);
            if (hi_on && tc.last_knob == k)
                cv_frame(x, 4, wcard, 56, KC[k]);
            cv_rrect(x + 6, 10, 6, 6, 3, KC[k], pal->card);
            cv_text_on(x + 15, 7, &AF_S, KL[k], pal->stone, pal->card);
            char vb[8];
            if (is_gr && k == 0u) {
                if (tc.groove_pat == 0u) str_cpy(vb, "OFF", sizeof vb);
                else fmt_int(vb, tc.groove_pat);
            } else if (is_gr && k == 1u) {
                fmt_int(vb, tc.int_bpm);
            } else if (is_gr && k == 2u) {
                fmt_int(vb, tc.swing);
            } else {
                fmt_int(vb, (int32_t)((KV[k] * 100u + 63u) / 127u));
            }
            cv_text_c(x + wcard / 2, 23, &AF_M, vb, pal->ink, pal->card);
            uint32_t lit = (KV[k] * 8u + 63u) / 127u;
            for (seg = 0; seg < 8u; seg++) {
                uint16_t sc = seg < lit ? KC[k] : pal->bdr;
                cv_rect(x + 6 + (int32_t)seg * 5 + (int32_t)(seg >> 2), 48, 4, 5, sc);
            }
        }
        cv_blit(0, 176);
    }
}
