/* SPDX-License-Identifier: GPL-3.0-only
 * TinyOS 6.5 — Persistent 8-Slot User DX7 Bank (Presets 33..40)
 * Stored in verified spare 4-KiB Flash sector 0xD8000 (inside FL_STORE_OK,
 * strictly above Song slots 0xC8000..0xD7FFF and below FL_RES2 0xDC000). */

#define TC_DX7_FLASH_ADDR 0xD8000u
#define TC_DX7_FLASH_LEN  4096u
#define TC_DX7_MAGIC      0x37584454u /* "TDX7" */
#define TC_DX7_VER        1u

#ifndef TC_HOST_AUDIT
_Static_assert(FL_STORE_OK(TC_DX7_FLASH_ADDR, TC_DX7_FLASH_LEN),
               "DX7 user bank sector must lie strictly inside FL_STORE_OK");
_Static_assert(TC_DX7_FLASH_ADDR >= TC_SONG_BASE + TC_NUM_SONGS * TC_SONG_STRIDE,
               "DX7 user bank sector must not overlap song slots");
#endif

typedef struct {
    uint32_t magic;
    uint16_t ver;
    uint16_t valid_mask;
    uint32_t crc;
    uint32_t rsv[5];
} tc_dx7_hdr_t;
_Static_assert(sizeof(tc_dx7_hdr_t) == 32u, "tc_dx7_hdr_t must be 32 bytes");

/* 8 factory DX7 classics chosen from authentic FM6_FACTORY / FM6_ROM tables:
 *   Slot 0 (33): DX TINE    (fm6_factory 8)
 *   Slot 1 (34): TINE EP    (fm6_factory 0)
 *   Slot 2 (35): FM BASS    (fm6_factory 2)
 *   Slot 3 (36): DX MARIMBA (fm6_factory 12)
 *   Slot 4 (37): STRINGS    (fm6_factory 15)
 *   Slot 5 (38): BELLS      (fm6_factory 11)
 *   Slot 6 (39): FLUTE      (fm6_factory 20)
 *   Slot 7 (40): FM PLUCK   (fm6_factory 7) */
static const uint8_t TC_DX7_DEF_IDX[TC_DX7_NSLOTS] = {8u, 0u, 2u, 12u, 15u, 11u, 20u, 7u};

/* Storage arrays live in tc_worlds.h so tc_synth.c & tc_ui.c can reference them. */

static void tc_dx7_extract_name(const uint8_t *vmem128, char *out11)
{
    uint32_t i, last = 0;
    for (i = 0; i < 10u; i++) {
        uint8_t c = vmem128[118u + i] & 0x7Fu;
        if (c < 32u || c > 126u) c = ' ';
        out11[i] = (char)c;
        if (c != ' ') last = i + 1u;
    }
    out11[last] = 0;
    if (last == 0u) {
        out11[0] = 'D'; out11[1] = 'X'; out11[2] = '7'; out11[3] = 0;
    }
}

static void tc_dx7_sanitize_vmem(const uint8_t *src, uint8_t *dst)
{
    uint8_t v[FP_SIZE + 1u];
    fm6_unpack(src, v);
    memset(dst, 0, 128u);
    fm6_pack(v, dst);
}

static void tc_dx7_slot_name(uint8_t slot, char *out11)
{
    if (slot >= TC_DX7_NSLOTS) {
        out11[0] = 0;
        return;
    }
    tc_dx7_extract_name(tc_dx7_slots[slot], out11);
}

static void tc_dx7_init(void)
{
    uint32_t k;
    tc_dx7_valid_mask = 0;
    memset(tc_dx7_live_vmem, 0, sizeof tc_dx7_live_vmem);
    tc_dx7_live_name[0] = 0;

    /* Pre-populate all 8 slots with authentic classic DX7 voices */
    for (k = 0; k < TC_DX7_NSLOTS; k++) {
        uint8_t pk[128];
        fm6_slot_get(TC_DX7_DEF_IDX[k], pk);
        tc_dx7_sanitize_vmem(pk, tc_dx7_slots[k]);
    }
    memcpy(tc_dx7_live_vmem, tc_dx7_slots[0], 128u);
    tc_dx7_extract_name(tc_dx7_live_vmem, tc_dx7_live_name);

#ifndef TC_HOST_AUDIT
    if (flash_ok && !cr_safe) {
        tc_dx7_hdr_t h;
        if (st_read(TC_DX7_FLASH_ADDR, &h, sizeof h) == 0 &&
            h.magic == TC_DX7_MAGIC && h.ver == TC_DX7_VER) {
            uint8_t tmp[TC_DX7_NSLOTS][128];
            if (st_read(TC_DX7_FLASH_ADDR + sizeof h, tmp, sizeof tmp) == 0 &&
                st_crc32(tmp, sizeof tmp) == h.crc) {
                uint8_t mask = (uint8_t)(h.valid_mask & 0xFFu);
                for (k = 0; k < TC_DX7_NSLOTS; k++) {
                    if (mask & (1u << k))
                        tc_dx7_sanitize_vmem(tmp[k], tc_dx7_slots[k]);
                }
                tc_dx7_valid_mask = mask;
            }
        }
    }
#endif
}

static int tc_dx7_audition(const uint8_t *vmem128)
{
    uint8_t clean[128], v[FP_SIZE + 1u];
    uint32_t i;
    if (!vmem128) return -1;
    tc_dx7_sanitize_vmem(vmem128, clean);
    memcpy(tc_dx7_live_vmem, clean, 128u);
    tc_dx7_extract_name(clean, tc_dx7_live_name);
    fm6_unpack(clean, v);

#ifndef TC_HOST_AUDIT
    uint32_t f = irq_save();
#endif
    trk_all_off(&trk[0]);
    memset(tc_src_nn, 0, sizeof tc_src_nn);
    memset(tc_key_nn, 0, sizeof tc_key_nn);
    trk[0].eng_req = ENGI_FM6;
    trk[0].engine  = ENGI_FM6;
    eng_state_clear(0);
    trk[0].xf_on = 0; trk[0].xf = 0; trk[0].nmono = 0; trk[0].mono_note = 0; trk[0].xp_n = 0;
    trk[0].p[P_VOICE] = V_POLY;
    trk[0].p[P_LEVEL] = 104;
    trk[0].p[P_DIST] = 0;
    trk[0].p[P_CHOR] = 0;
    trk[0].p[P_DLY] = 0;
    trk[0].p[P_REV] = 0;
    for (i = 0; i < 8u; i++) { trk[0].p[P_E0 + i] = 0; tc_base_e[i] = 0; }
    memcpy(fm6_fn[0], FM6_FNDEF, FM6_NFN);
    fm6_put_patch(0, v, 1);
    tc_trim_tgt_q8 = 320;
    tc_trim_cur_q8 = 320;
    tc_active_world = 0xFFu;
#ifndef TC_HOST_AUDIT
    irq_restore(f);
#endif
    tc.dx7_live = 1;
    tc.color = 64;
    tc.alive = 16;
    tc.layer = 64;
    tc.mallet = 64;
    tc.trem = 0;
    tc.ui_dirty_cc = 1;
    return 0;
}

static int tc_dx7_save_slot(uint8_t slot, const uint8_t *vmem128)
{
    uint8_t clean[128];
    if (slot >= TC_DX7_NSLOTS) return -1;
    if (vmem128) tc_dx7_sanitize_vmem(vmem128, clean);
    else         memcpy(clean, tc_dx7_live_vmem, 128u);
    memcpy(tc_dx7_slots[slot], clean, 128u);
    tc_dx7_valid_mask |= (uint8_t)(1u << slot);

#ifndef TC_HOST_AUDIT
    if (!flash_ok || cr_safe) return -2;
    tc_dx7_hdr_t h;
    memset(&h, 0, sizeof h);
    h.magic = TC_DX7_MAGIC;
    h.ver = TC_DX7_VER;
    h.valid_mask = tc_dx7_valid_mask;
    h.crc = st_crc32(tc_dx7_slots, sizeof tc_dx7_slots);

    /* Fade audio gently around flash erase/write */
    tc.save_fade_q15 = 0;
    fm1_delay_ms(16);
    fm1_wdt_feed();
    int rc = st_erase(TC_DX7_FLASH_ADDR);
    if (rc == 0) rc = st_prog(TC_DX7_FLASH_ADDR, &h, sizeof h);
    if (rc == 0) rc = st_prog(TC_DX7_FLASH_ADDR + sizeof h, tc_dx7_slots, sizeof tc_dx7_slots);
    if (rc == 0) {
        tc_dx7_hdr_t chk;
        if (st_read(TC_DX7_FLASH_ADDR, &chk, sizeof chk) != 0 ||
            chk.magic != TC_DX7_MAGIC || chk.crc != h.crc)
            rc = -3;
    }
    tc.save_fade_q15 = 32767;
    if (rc != 0) return rc;
#endif

    tc.dx7_live = 0;
    tc.world = (uint8_t)(TC_DX7_SLOT0 + slot);
    tc_ev_push(TC_EV_PRESET_LOAD, tc.world, 0);
    tc.ui_dirty_cc = 1;
    return 0;
}
