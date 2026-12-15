#!/usr/bin/env python3
# SPDX-License-Identifier: GPL-3.0-only
# Copyright (C) 2026 Leo Kuroshita (@kurogedelic), Hügelton Instruments
"""Build the main-loop code for size (build.py): the functions defined in SIZE_FILES get LLVM's
minsize (about -Oz) while everything else (the sound, render and ISR code, the flash and OTA code,
the main loop) keeps -Os. The JieLi clang 4 has no '#pragma clang attribute' and its minsize
attribute is an error on variables, so build.py compiles the unit (choralroot.c) to LLVM IR without the
optimizer, this script adds 'minsize' to those definitions, and the IR is then compiled at -Os
(without the edit, that round trip is byte-identical to compiling the unit directly). A listed file that is
missing is skipped. (Felucca's UI, editor and project files and the stores 3y231 retired left the list with their
sources in 3y232.)
  size_fns.py IN.ll OUT.ll"""
import re
import sys
from pathlib import Path

_ROOT = Path(__file__).resolve().parents[1]
SRC = _ROOT / "firmware" / "src" if (_ROOT / "firmware" / "src").is_dir() else _ROOT / "src"   # either layout
# the stores and the console: main loop only, never called by sound code
SIZE_FILES = ["storage.c", "upreset.c", "settings_persist.c", "console.c",
              # ChoralRoot's UI, screens and stores (not cr_engine.c, cr_out.c, cr_loop.c: they tick in the audio ISR)
              "cr_ui.c", "cr_edit.c", "cr_draw.c", "cr_gfx.c", "cr_pages.c", "cr_bank.c", "cr_name.c", "cr_settings.c",
              "cr_anim.c", "cr_shim.c", "cr_favs.c", "cr_prog.c", "cr_op1.c",
              # Main-loop display, idle buffer synth, OTA protocol & panel scan (never audio ISR or flash-off RAM)
              "gfx.c", "grain_src.c", "ota.c", "panel.c", "params.c", "lcd.c",
              # the flash diet (HISTORY 3y131): the stores, the backup, the pool, the layouts: main loop too
              "cr_backup.c", "cr_layout.c", "upool.c", "fm6_store.c", "fm6_bank.c", "cz_store.c", "cz_bank.c",
              "cz_legacy.h", "prophet_patch.c"]
# .. and these functions of files whose other functions render or tick in the ISR: the main loop's (a sound load, a
# blob, the deep pages' get / set, which the engine picks up in its block), and the main loop itself
SIZE_FUNCS = ["fm1_main", "felucca_init",
              "fm6_track_loaded", "fm6_load_slot", "fm6_put_patch", "fm6_set_patch", "fm6_init", "fm6_pack", "fm6_unpack",
              "fm6_dset", "fm6_dref", "fm6_dget", "fm6_blob_read", "fm6_blob_set", "fm6_rom_patch",
              "cz_track_loaded", "cz_factory_tone", "cz_factory_bank", "cz_ed_decode", "cz_dset", "cz_dref", "cz_dget",
              "quad_unpack", "quad_blob_ok", "quad_set", "quad_blob_set", "quad_blob_get", "quad_blob_preset",
              "quad_hires", "quad_hires_v4", "quad_range", "quad_range_v4", "quad_v5_of_v4", "quad_range_v3",
              "quad_v4_of_v3", "quad_range_v2", "quad_tr", "quad_init_patch", "quad_clampv", "quad_mac_of",
              "quad_mac_val", "quad_mac_patch", "quad_pack6", "quad_unpack6", "quad_pack", "quad_rb_v1", "quad_fbq",
              "quad_harm_v2", "quad_v2_to_v3", "quad_macros_out", "quad_preset_patch", "quad_index", "quad_ix",
              "quad_desc", "quad_get", "quad_mac_put", "quad_track_loaded",
              "va_unpack", "va_blob_ok", "va_set", "va_get", "va_desc",
              "va_range", "va_tr", "va_init_patch", "va_clampv", "va_pack", "va_macros_out", "va_preset_patch",
              "va_mfine", "va_mfine_put", "va_index", "va_blob_get", "va_blob_set", "va_blob_preset", "va_track_loaded", "va_ftype_str", "va_mpos_str",
              "p5_patch_valid", "p5_preset_patch",
              "p5_factory", "p5_patch_id", "p5_preset_of", "p5_preset_id", "p5_patch_put", "p5_track_loaded",
              "p5_voice_restore", "p5_blob_get", "p5_blob_set", "p5_blob_preset", "p5_dref", "p5_dget", "p5_dset",
              "p5_mod_dst",
              "grain_range", "grain_clampv", "grain_tr", "grain_init_patch", "grain_mfine", "grain_mfine_put",
              "grain_macros_out", "grain_get", "grain_set", "grain_desc", "grain_mod_dst", "grain_pack", "grain_unpack",
              "grain_blob_get", "grain_blob_set", "grain_preset_patch", "grain_blob_preset", "grain_track_loaded",
              "grain_wave", "grain_write", "grain_poll", "grain_render_whole",
              "uh_wait", "uh_csr0", "uh_xfer", "uh_ctl", "uh_dg", "uh_dg_s", "uh_dg_clear", "uh_note", "uh_result",
              "uh_port_addr", "uh_probe", "uh_hub_port_probe", "uh_hub_status", "uh_hub_probe", "uh_hub_poll_next",
              "uh_hub_retry", "uh_hub_retry_due", "uh_start_ep", "uh_session_end", "uh_host_up", "uh_host_down",
              "uh_connect", "uh_task",
              "cr_ble_boot", "cr_ble_poll", "cr_ble_status", "cr_ble_set", "cr_ble_forget", "cr_ble_debug",
              "crbl_flash_read", "crbl_quiet", "crbl_start", "cr_ble_start_boot", "cr_ble_set_test", "cr_ble_supplies",
              "crd_kit_load",
              "get_desc", "ep0_service", "usb_start", "usb_stop", "usb_replug", "usb_retry",
              "ep1_config", "e0_chunk", "e0_send", "ota_wire_send", "ota_frame_get", "ota_frame_done",
              "ota_wire_mark", "ota_wire_gone", "usb_bus_reset", "usb_detach", "ua_off_shown", "ua_off_set", "ua_off_apply",
              "ua_cfg_build", "ua_cap_config", "ua_set_interface", "ua_control_get", "ua_control_setup", "ua_control_data",
              "xf_defaults", "xf_ms", "xf_rt_ms", "xf_lowcut_hz", "xf_pre_ms", "xq_low_hz", "xq_high_hz",
              "xf_delay_times", "xr_size_q8", "xf_hb_clear", "xg_ord",
              "eng_idx", "eng_ok", "eng_vis", "eng_state_clear", "drum_reuse", "step_lanes", "step_accents",
              "fx_output_set", "rev_clear", "crd_flags", "trk_vmode", "p5_pool_size", "trk_all_off",
              "splash", "cr_panel_setup", "dbg_boot", "fm1_fault", "hexs",
              "crm_cc_eng", "crm_cc_slot", "crm_cc_block", "crm_cc_of", "crm_cc_val", "crm_cc_out", "crm_echo_note", "crm_echo_hit",
              # cr_engine.c's chord naming (display only: the screen's snapshot and the UI, never a voice; HISTORY 3y318)
              "crx_str", "crx_cat", "crx_app", "crx_figure", "crx_name_std", "cr_chord_name", "crx_degree",
              "cr_chord_numeral", "cr_chord_solfege", "cr_note_name", "crx_recog_at", "crx_recog", "cr_chord_recognise",
              "crx_single", "crx_singles", "crx_heard", "cr_chord_info",
              # Pure main-loop UI helpers from cr_loop.c & cr_out.c (never audio ISR ticks)
              "cr_loop_init", "cr_loop_seed", "cr_loop_layers", "crl_put16", "crl_put32", "crl_get16", "crl_get32",
              "cr_loop_pack", "cr_loop_unpack", "crl_ed_kill", "crl_ed_renorm", "crl_ed_flat", "crl_ed_write",
              "crl_ed_sp", "cr_loop_ed_open", "cr_loop_ed_close", "cr_loop_ed_map", "cr_loop_ed_cursor",
              "cr_loop_ed_clear", "cr_loop_ed_preview", "cr_loop_ed_nlen", "cr_loop_ed_setnlen", "cr_loop_ed_nfrac",
              "cr_loop_ed_setnfrac", "cr_loop_ed_prop", "cr_loop_ed_setprop", "cr_loop_ed_len", "cr_loop_ed_vel",
              "cr_loop_ed_transpose", "cr_mforget", "cr_mpedal_up", "cr_mbend", "cr_mcontrol",
              "cr_loop_set_rate", "cr_loop_stop", "cr_loop_rec", "cr_loop_play", "cr_loop_undo", "cr_loop_clear",
              "cr_loop_panic", "cr_loop_set", "cr_loop_queue", "cr_loop_step", "cr_loop_step_len", "cr_loop_drums",
              "cr_loop_metro", "cr_loop_ring", "cr_loop_where", "cr_loop_pos", "cr_init", "cr_panic",
              "cr_set_playstyle", "cr_set_ext_addition", "cr_set_sixth_up", "cr_set_secret", "cr_set_key",
              "cr_set_transpose", "cr_set_single_notes", "cr_set_key_plays", "cr_set_key_snap", "cr_set_keyboard",
              "cr_set_full_chords", "cr_set_bass", "cr_set_bass_mode", "cr_set_stream", "cr_set_perform",
              "cr_set_perform_part", "cr_set_perform_follow", "cr_set_perform_mode_ex", "cr_set_perform_mode",
              "cr_set_param_ex", "cr_set_param", "cr_set_sticky", "cr_set_tempo", "cr_pad_arm", "cr_pad_armed",
              "cr_pad_up", "cr_pad_down", "cr_pad_stop_all", "cr_pad_get", "cr_pad_set", "cr_scale_mask",
              "cr_scale_bits", "cr_scale_minor", "cr_perform_shown", "cr_perform_pos", "cr_perform_stepping",
              "cr_op_box", "cu_g_at", "cu_g_vis", "cu_g_of", "cu_opt_next", "cu_opt_root", "cu_opt_enter",
              "cu_mroot", "cu_mroot_allup", "cu_mroot_flush", "cu_options_list"]
DEF = re.compile(r"^(?:static|void|int|uint\w*|int\w*|const)\b[^;=(]*?\b([A-Za-z_]\w*)\s*\(", re.M)
IR_DEF = re.compile(r"^(define [^\n]*?@\"?([\w.]+)\"?\([^\n]*\)(?: unnamed_addr| local_unnamed_addr)?)( #\d+[^\n]*\{)$",
                    re.M)


def definitions(text):
    """names of the functions text defines (a signature at column 0 whose ')' is followed by '{')"""
    names = []
    text = re.sub(r"/\*.*?\*/|//[^\n]*", " ", text, flags=re.S)        # comments (none hold code)
    for m in DEF.finditer(text):
        i, depth = m.end() - 1, 0
        while i < len(text):
            depth += {"(": 1, ")": -1}.get(text[i], 0)
            i += 1
            if depth == 0:
                break
        rest = re.sub(r"^(__attribute__\s*\(\(.*?\)\)\s*)+", "", text[i:i + 200].lstrip())
        if rest.startswith("{"):
            names.append(m.group(1))
    return names


def size_names():
    names = set(SIZE_FUNCS)
    for f in SIZE_FILES:
        if (SRC / f).is_file():
            names.update(definitions((SRC / f).read_text()))
    return names


def main(src, dst):
    names, hit = size_names(), set()

    def mark(m):
        if m.group(2) not in names:
            return m.group(0)
        hit.add(m.group(2))
        return m.group(1) + " minsize" + m.group(3)
    Path(dst).write_text(IR_DEF.sub(mark, Path(src).read_text()))
    print(f"size: {len(hit)} main-loop functions built for size ({len(names) - len(hit)} not in this build)")
    return 0


if __name__ == "__main__":
    sys.exit(main(*sys.argv[1:3]))
