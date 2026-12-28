/* SPDX-License-Identifier: GPL-3.0-only
 * TinyOS 5.2 — Isolated Studio SysEx Handler (ZERO edits to usb.c / ota.c!)
 * Header: F0 00 54 43 <cmd> <payload...> <xor7> F7
 * M-UPGRADE OTA (0x00 0x59 ...), 0x7F and 0x7D stay 100% untouched! */

static uint8_t tc_sx_tx[160];
static uint8_t tc_sx_raw[80];
static uint8_t tc_sx_song_open;
static uint8_t tc_sx_song_slot;
static uint32_t tc_sx_song_len;

static void tc_sx_send(uint8_t cmd, const uint8_t *body, uint32_t n)
{
    uint32_t i, o = 0;
    uint8_t x = 0;
    if (n + 6u > sizeof tc_sx_tx) return;
    tc_sx_tx[o++] = 0xF0u;
    tc_sx_tx[o++] = 0x00u; x ^= 0x00u;
    tc_sx_tx[o++] = 0x54u; x ^= 0x54u;
    tc_sx_tx[o++] = 0x43u; x ^= 0x43u;
    tc_sx_tx[o++] = (uint8_t)(cmd & 0x7Fu); x ^= (uint8_t)(cmd & 0x7Fu);
    for (i = 0; i < n; i++) {
        uint8_t b = (uint8_t)(body[i] & 0x7Fu);
        tc_sx_tx[o++] = b;
        x ^= b;
    }
    tc_sx_tx[o++] = (uint8_t)(x & 0x7Fu);
    tc_sx_tx[o++] = 0xF7u;
    (void)ota_wire_send(tc_sx_tx, o);
}

static uint8_t tc_sx_vel_to_lvl(uint8_t v)
{
    uint8_t x = (uint8_t)(v & 0x7Fu);
    if (x == 0u) return 0u;
    return x >= 90u ? 2u : 1u;
}

static uint8_t tc_sx_lvl_to_vel(uint8_t lv, int is_hat)
{
    if (lv == 0u) return 0u;
    if (is_hat) return lv >= 2u ? 196u : 56u;
    return lv >= 2u ? 116u : 68u;
}

static void tc_studio_sysex_poll(void)
{
    const uint8_t *p = 0;
    uint32_t n = 0, i;
    if (!ota_frame_get(&p, &n))
        return;

    /* Strict namespace check: only consume our 00 54 43 ("TC") frames! */
    if (n < 5u || p[0] != 0x00u || p[1] != 0x54u || p[2] != 0x43u)
        return;

    uint8_t x = 0;
    for (i = 0; i + 1u < n; i++) x ^= p[i];
    int chk_ok = ((x & 0x7Fu) == (p[n - 1u] & 0x7Fu));
    uint8_t cmd = p[3];
    const uint8_t *body = p + 4;
    uint32_t blen = n - 5u;

    /* Copy before releasing frame if needed */
    uint8_t lb[64];
    uint32_t cl = blen < sizeof lb ? blen : sizeof lb;
    for (i = 0; i < cl; i++) lb[i] = body[i];
    /* Preserve full packed body for SET_SONG_CHUNK & DX7 128-byte VMEM commands */
    uint8_t lbig[144];
    uint32_t cb = blen < sizeof lbig ? blen : sizeof lbig;
    for (i = 0; i < cb; i++) lbig[i] = body[i];
    ota_frame_done();

    if (!chk_ok) return;

    switch (cmd) {
    case 0x01u: { /* GET_STATE -> 0x41 (37 7-bit bytes incl. CPU profiler & TAPE state) */
        uint8_t r[37], sm = 0;
        for (i = 0; i < TC_NUM_SONGS; i++) if (tc_song_info[i].valid) sm |= (uint8_t)(1u << i);
        r[0]  = 6u; r[1] = 5u; /* TinyOS 6.5 */
        r[2]  = tc.world & 0x7Fu;
        r[3]  = tc.play_mode & 0x7Fu;
        r[4]  = tc.key_root & 0x7Fu;
        r[5]  = tc.key_minor & 1u;
        r[6]  = tc.color & 0x7Fu;
        r[7]  = tc.alive & 0x7Fu;
        r[8]  = tc.cloud & 0x7Fu;
        r[9]  = tc.pump & 0x7Fu;
        r[10] = tc.layer & 0x7Fu;
        r[11] = tc.mallet & 0x7Fu;
        r[12] = tc.hall & 0x7Fu;
        r[13] = tc.trem & 0x7Fu;
        r[14] = (uint8_t)((tc.freeze & 1u) | ((tc.reverse & 1u) << 1) |
                          ((tc.shimmer & 1u) << 2) | ((tc.hold_on & 1u) << 3) |
                          ((tc.arp_on & 1u) << 4) | ((tc.auto_sub & 1u) << 5) |
                          ((tc.theme_dusk & 1u) << 6));
        r[15] = tc.delay_mode & 3u;
        r[16] = tc.master_tone & 3u;
        r[17] = tc.groove_pat & 0x7Fu;
        r[18] = tc.groove_lvl & 0x7Fu;
        r[19] = tc.groove_fill & 3u;
        r[20] = (uint8_t)((tc.swing >= 50u ? tc.swing - 50u : 0u) & 0x7Fu);
        r[21] = (uint8_t)(tc_clk.bpm_display & 0x7Fu);
        r[22] = (uint8_t)((tc_clk.bpm_display >> 7) & 1u);
        r[23] = tc.stem_mute & 0x0Fu;
        r[24] = tc.scene_idx & 3u;
        r[25] = tc.perf_pad & 7u;
        r[26] = tc.scale_lock & 1u;
        r[27] = tc.arp_mode & 7u;
        r[28] = tc_clk.ext_locked & 1u;
        r[29] = (tc.batt_raw >= 591) ? 100u : (tc.batt_raw >= 561 ? 75u : (tc.batt_raw >= 531 ? 50u : (tc.batt_raw >= 505 ? 25u : (tc.batt_raw > 0 ? 10u : 0u))));
        r[30] = sm & 0x0Fu;
        r[31] = tc.song_slot & 3u;
        r[32] = tc.cpu0_pct & 0x7Fu;
        r[33] = tc.cpu1_pct & 0x7Fu;
        r[34] = tc.audio_drops & 0x7Fu;
        r[35] = (uint8_t)((tc.space_mode & 1u) | ((tc.tape_speed & 3u) << 1) | ((tc.tape_rev & 1u) << 3) | ((tc.prog_idx & 7u) << 4));
        r[36] = (uint8_t)((tc_tape_vis.state & 7u) | ((tc.vel_curve & 3u) << 3) |
                          ((tc.prog_auto_step & 1u) << 5) | ((tc.dx7_live & 1u) << 6));
        tc_sx_send(0x41u, r, sizeof r);
        break;
    }
    case 0x02u: { /* GET_USER_GROOVE -> 0x42 (48 step levels) */
        uint8_t r[48];
        for (i = 0; i < 16u; i++) {
            r[i]      = tc_sx_vel_to_lvl(tc_user_grv.kick[i]);
            r[16 + i] = tc_sx_vel_to_lvl(tc_user_grv.snare[i]);
            r[32 + i] = tc_sx_vel_to_lvl(tc_user_grv.hat[i]);
        }
        tc_sx_send(0x42u, r, sizeof r);
        break;
    }
    case 0x03u: { /* SET_USER_GROOVE: save_flag + 48 step levels -> 0x43 ack */
        if (cl >= 49u) {
            uint8_t save = lb[0] & 1u;
            for (i = 0; i < 16u; i++) {
                tc_user_grv.kick[i]  = tc_sx_lvl_to_vel(lb[1 + i], 0);
                tc_user_grv.snare[i] = tc_sx_lvl_to_vel(lb[17 + i], 0);
                tc_user_grv.hat[i]   = tc_sx_lvl_to_vel(lb[33 + i], 1);
            }
            if (save) tc_settings_save();
            tc.ui_dirty_cc = 1;
            uint8_t ack[1] = {0u};
            tc_sx_send(0x43u, ack, 1u);
        } else {
            uint8_t ack[1] = {1u};
            tc_sx_send(0x43u, ack, 1u);
        }
        break;
    }
    case 0x04u: { /* GET_SONG_INFO -> 0x44 (4 * 5 bytes) */
        uint8_t r[20];
        for (i = 0; i < TC_NUM_SONGS; i++) {
            r[i * 5u + 0u] = tc_song_info[i].valid & 1u;
            r[i * 5u + 1u] = tc_song_info[i].world & 0x7Fu;
            r[i * 5u + 2u] = tc_song_info[i].bpm & 0x7Fu;
            r[i * 5u + 3u] = tc_song_info[i].bars_a & 0x7Fu;
            r[i * 5u + 4u] = tc_song_info[i].bars_b & 0x7Fu;
        }
        tc_sx_send(0x44u, r, sizeof r);
        break;
    }
    case 0x05u: { /* GET_SONG_CHUNK: slot, idx_hi, idx_lo -> 0x45 */
        if (cl >= 3u) {
            uint8_t slot = lb[0] & 3u;
            uint32_t idx = ((uint32_t)lb[1] << 7) | (uint32_t)lb[2];
            tc_song_hdr_t h;
            if (tc_song_read_hdr(slot, &h) == 0) {
                uint32_t tot_bytes = 256u + h.len;
                uint32_t tot_chunks = (tot_bytes + 63u) / 64u;
                if (idx < tot_chunks) {
                    uint32_t off = idx * 64u;
                    uint32_t cn = (tot_bytes - off > 64u) ? 64u : (tot_bytes - off);
                    if (st_read(tc_song_addr(slot) + off, tc_sx_raw, cn) == 0) {
                        uint8_t r[100];
                        r[0] = slot;
                        r[1] = (uint8_t)((idx >> 7) & 0x7Fu);
                        r[2] = (uint8_t)(idx & 0x7Fu);
                        r[3] = (uint8_t)((tot_chunks >> 7) & 0x7Fu);
                        r[4] = (uint8_t)(tot_chunks & 0x7Fu);
                        uint32_t pn = ota_pack7(tc_sx_raw, cn, r + 5);
                        tc_sx_send(0x45u, r, 5u + pn);
                        break;
                    }
                }
            }
            uint8_t er[1] = {1u};
            tc_sx_send(0x45u, er, 1u);
        }
        break;
    }
    case 0x06u: { /* SET_SONG_BEGIN: slot, len_hi, len_mid, len_lo -> 0x46 */
        uint8_t ack[1] = {1u};
        if (cl >= 4u && flash_ok && !cr_safe) {
            uint8_t slot = lb[0] & 3u;
            uint32_t len = ((uint32_t)lb[1] << 14) | ((uint32_t)lb[2] << 7) | (uint32_t)lb[3];
            if (len >= sizeof(tc_song_meta_t) && 256u + len <= TC_SONG_STRIDE) {
                tc.save_fade_q15 = 0;
                fm1_delay_ms(16);
                uint32_t n_sec = (256u + len + 4095u) / 4096u;
                uint32_t base = tc_song_addr(slot);
                int ok = 1;
                for (i = 0; i < n_sec; i++) {
                    fm1_wdt_feed();
                    if (st_erase(base + i * 4096u) != 0) { ok = 0; break; }
                }
                if (ok) {
                    tc_sx_song_open = 1;
                    tc_sx_song_slot = slot;
                    tc_sx_song_len = len;
                    ack[0] = 0u;
                } else {
                    tc.save_fade_q15 = 32767;
                }
            }
        }
        tc_sx_send(0x46u, ack, 1u);
        break;
    }
    case 0x07u: { /* SET_SONG_CHUNK: slot, idx_hi, idx_lo, packed7... -> 0x47 */
        uint8_t ack[3] = {0u, 0u, 1u};
        if (tc_sx_song_open && cb > 3u) {
            uint8_t slot = lbig[0] & 3u;
            uint32_t idx = ((uint32_t)lbig[1] << 7) | (uint32_t)lbig[2];
            ack[0] = lbig[1]; ack[1] = lbig[2];
            uint32_t dec = ota_unpack7(lbig + 3, cb - 3u, tc_sx_raw, 64u);
            uint32_t off = idx * 64u;
            if (slot == tc_sx_song_slot && dec > 0u && off + dec <= 256u + tc_sx_song_len) {
                if (st_prog(tc_song_addr(slot) + off, tc_sx_raw, dec) == 0)
                    ack[2] = 0u;
            }
        }
        tc_sx_send(0x47u, ack, 3u);
        break;
    }
    case 0x08u: { /* SET_SONG_END: slot -> verify CRC & scan -> 0x48 */
        uint8_t ack[1] = {1u};
        if (tc_sx_song_open && cl >= 1u && (lb[0] & 3u) == tc_sx_song_slot) {
            tc_song_hdr_t h;
            if (tc_song_read_hdr(tc_sx_song_slot, &h) == 0) {
                uint32_t rem = h.len, off = tc_song_addr(tc_sx_song_slot) + 256u, crc = 0;
                int ok = 1;
                while (rem > 0u) {
                    uint32_t k = rem > 256u ? 256u : rem;
                    if (st_read(off, st_buf, k) != 0) { ok = 0; break; }
                    crc = st_crc_run(crc, st_buf, k);
                    off += k; rem -= k;
                }
                if (ok && crc == h.crc) {
                    tc_song_scan();
                    ack[0] = 0u;
                }
            }
        }
        tc_sx_song_open = 0;
        tc.save_fade_q15 = 32767;
        tc.ui_dirty_cc = 1;
        tc_sx_send(0x48u, ack, 1u);
        break;
    }
    case 0x09u: { /* DX7_AUDITION: 128 7-bit VMEM bytes -> live RAM (0 flash writes) -> 0x49 */
        uint8_t ack[1] = {1u};
        if (cb >= 128u) {
            ack[0] = (uint8_t)(tc_dx7_audition(lbig) == 0 ? 0u : 1u);
        }
        tc_sx_send(0x49u, ack, 1u);
        break;
    }
    case 0x0Au: { /* DX7_SAVE_SLOT: [slot 0..7] (+ optional 128 VMEM bytes) -> 0x4A [slot, rc] */
        uint8_t ack[2] = {0u, 1u};
        if (cb >= 1u) {
            uint8_t slot = lbig[0] & 7u;
            ack[0] = slot;
            if (cb >= 129u)
                ack[1] = (uint8_t)(tc_dx7_save_slot(slot, lbig + 1) == 0 ? 0u : 1u);
            else
                ack[1] = (uint8_t)(tc_dx7_save_slot(slot, 0) == 0 ? 0u : 1u);
        }
        tc_sx_send(0x4Au, ack, 2u);
        break;
    }
    case 0x0Bu: { /* DX7_GET_SLOTS: empty -> 0x4B (8x10 ASCII + mask); [slot] -> 0x4C (slot + 128 VMEM) */
        if (cb >= 1u) {
            uint8_t slot = lbig[0] & 7u;
            uint8_t r[129];
            r[0] = slot;
            for (i = 0; i < 128u; i++) r[1u + i] = tc_dx7_slots[slot][i] & 0x7Fu;
            tc_sx_send(0x4Cu, r, sizeof r);
        } else {
            uint8_t r[82];
            for (i = 0; i < TC_DX7_NSLOTS; i++) {
                uint32_t j;
                for (j = 0; j < 10u; j++) {
                    uint8_t c = tc_dx7_slots[i][118u + j] & 0x7Fu;
                    r[i * 10u + j] = (c >= 32u && c <= 126u) ? c : ' ';
                }
            }
            r[80] = tc_dx7_valid_mask & 0x7Fu;
            r[81] = (tc_dx7_valid_mask >> 7) & 1u;
            tc_sx_send(0x4Bu, r, sizeof r);
        }
        break;
    }
    default:
        break;
    }
}
