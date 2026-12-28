/* SPDX-License-Identifier: GPL-3.0-only
 * TinyOS 5.1 — Persistent Flash Song Projects (4 Songs in verified FL_DATA region)
 * Layout inside FL_DATA (0x9F000..0xDC000, all inside FL_STORE_OK):
 *   TC_SONG_BASE   = 0xC8000u  (Slot 0: 0xC8000..0xCBFFF, 16 KiB)
 *   TC_SONG_STRIDE = 0x04000u  (Slot 1: 0xCC000..0xCFFFF, Slot 2: 0xD0000..0xD3FFF,
 *                               Slot 3: 0xD4000..0xD7FFF; 0xD8000..0xDBFFF left spare!)
 * Zero overlap with bootloader, app, FL_RES (0x93000..0x9F000), FL_RES2 (0xDC000..0xE0000),
 * FL_OTA (0xE0000..0xE5000), or FL_GLOB (0xFC000..0xFF000). */

#define TC_NUM_SONGS    4u
#define TC_SONG_BASE    0xC8000u
#define TC_SONG_STRIDE  0x04000u
#define TC_SONG_MAGIC   0x54534E35u /* "TSN5" */
#define TC_SONG_VER     1u

_Static_assert(FL_STORE_OK(TC_SONG_BASE, TC_NUM_SONGS * TC_SONG_STRIDE),
               "TinyOS song slots must lie strictly inside FL_STORE_OK");

typedef struct {
    uint32_t magic;
    uint16_t ver;
    uint16_t slot;
    uint32_t len;
    uint32_t crc;
    uint8_t  world;
    uint8_t  bpm;
    uint8_t  bars_a;
    uint8_t  bars_b;
    uint32_t rsv[2];
    uint32_t hcrc;
} tc_song_hdr_t;
_Static_assert(sizeof(tc_song_hdr_t) == 32u, "tc_song_hdr_t must be 32 bytes");

typedef struct {
    uint8_t world;
    uint8_t play_mode;
    uint8_t key_root;
    uint8_t key_minor;
    int8_t  octave;
    uint8_t color, alive, cloud, pump;
    uint8_t layer, mallet, hall, trem;
    uint8_t freeze, reverse, shimmer;
    uint8_t delay_mode, auto_sub;
    uint8_t groove_pat, groove_lvl, swing, int_bpm;
    uint8_t groove_fill, scale_lock;
    uint8_t arp_on, arp_mode;
    uint8_t loop_multi, scene_idx;
    uint16_t count_a, count_b;
    uint16_t len_a, len_b;
    uint8_t  bars_a, bars_b;
    uint8_t  cur_take_a, max_take_a;
    uint8_t  cur_take_b, max_take_b;
    uint8_t  snap_a[5];
    uint8_t  snap_b[5];
    uint8_t  pad[2];
    tc_scene_t scenes[4];
} tc_song_meta_t;

typedef struct {
    uint8_t valid;
    uint8_t world;
    uint8_t bpm;
    uint8_t bars_a;
    uint8_t bars_b;
} tc_song_info_t;

static tc_song_info_t tc_song_info[TC_NUM_SONGS];

static inline uint32_t tc_song_addr(uint8_t slot)
{
    return TC_SONG_BASE + (uint32_t)(slot % TC_NUM_SONGS) * TC_SONG_STRIDE;
}

static int tc_song_read_hdr(uint8_t slot, tc_song_hdr_t *h)
{
    if (!flash_ok || cr_safe || slot >= TC_NUM_SONGS) return -1;
    if (st_read(tc_song_addr(slot), h, sizeof *h)) return -1;
    if (h->magic != TC_SONG_MAGIC || h->ver != TC_SONG_VER || h->slot != slot) return -1;
    if (256u + h->len > TC_SONG_STRIDE || h->len < sizeof(tc_song_meta_t)) return -1;
    if (h->hcrc != st_crc32(h, sizeof *h - 4u)) return -1;
    return 0;
}

static void tc_song_scan(void)
{
    uint8_t s;
    for (s = 0; s < TC_NUM_SONGS; s++) {
        tc_song_hdr_t h;
        if (tc_song_read_hdr(s, &h) == 0) {
            tc_song_info[s].valid  = 1;
            tc_song_info[s].world  = h.world < TC_NWORLDS ? h.world : 0u;
            tc_song_info[s].bpm    = (h.bpm >= 60u && h.bpm <= 180u) ? h.bpm : 120u;
            tc_song_info[s].bars_a = h.bars_a;
            tc_song_info[s].bars_b = h.bars_b;
        } else {
            tc_song_info[s].valid  = 0;
            tc_song_info[s].world  = 0;
            tc_song_info[s].bpm    = 0;
            tc_song_info[s].bars_a = 0;
            tc_song_info[s].bars_b = 0;
        }
    }
}

static int tc_song_save(uint8_t slot)
{
    tc_song_meta_t m;
    tc_song_hdr_t h, chk;
    uint32_t base, off, len, n_sec, i, crc = 0;
    const tc_loop_slot_t *sa = &tc_lp.slot[0];
    const tc_loop_slot_t *sb = &tc_lp.slot[1];
    uint32_t na = sa->count <= TC_LOOP_MAX_EV ? sa->count : TC_LOOP_MAX_EV;
    uint32_t nb = sb->count <= TC_LOOP_MAX_EV ? sb->count : TC_LOOP_MAX_EV;

    if (!flash_ok || cr_safe || slot >= TC_NUM_SONGS) return -1;

    len = (uint32_t)sizeof(m) + (na + nb) * (uint32_t)sizeof(tc_lev_t);
    if (256u + len > TC_SONG_STRIDE) return -2;

    memset(&m, 0, sizeof m);
    m.world = tc.world; m.play_mode = tc.play_mode;
    m.key_root = tc.key_root; m.key_minor = tc.key_minor; m.octave = tc.octave;
    m.color = tc.color; m.alive = tc.alive; m.cloud = tc.cloud; m.pump = tc.pump;
    m.layer = tc.layer; m.mallet = tc.mallet; m.hall = tc.hall; m.trem = tc.trem;
    m.freeze = tc.freeze; m.reverse = tc.reverse; m.shimmer = tc.shimmer;
    m.delay_mode = tc.delay_mode; m.auto_sub = tc.auto_sub;
    m.groove_pat = tc.groove_pat; m.groove_lvl = tc.groove_lvl;
    m.groove_fill = tc.groove_fill; m.scale_lock = tc.scale_lock;
    m.swing = tc.swing; m.int_bpm = tc.int_bpm;
    m.arp_on = tc.arp_on; m.arp_mode = tc.arp_mode;
    m.loop_multi = tc.loop_multi; m.scene_idx = tc.scene_idx;
    m.count_a = (uint16_t)na; m.count_b = (uint16_t)nb;
    m.len_a = sa->len_ticks; m.len_b = sb->len_ticks;
    m.bars_a = sa->bars; m.bars_b = sb->bars;
    m.cur_take_a = sa->cur_take; m.max_take_a = sa->max_take;
    m.cur_take_b = sb->cur_take; m.max_take_b = sb->max_take;
    m.snap_a[0] = sa->snap_color; m.snap_a[1] = sa->snap_alive; m.snap_a[2] = sa->snap_layer;
    m.snap_a[3] = sa->snap_mallet; m.snap_a[4] = sa->snap_trem;
    m.snap_b[0] = sb->snap_color; m.snap_b[1] = sb->snap_alive; m.snap_b[2] = sb->snap_layer;
    m.snap_b[3] = sb->snap_mallet; m.snap_b[4] = sb->snap_trem;
    m.pad[0] = (uint8_t)((tc.prog_idx & 7u) | ((tc.prog_auto_step & 1u) << 3) | ((tc.vel_curve & 3u) << 4));
    for (i = 0; i < 4u; i++) m.scenes[i] = tc_scenes[i];

    /* Click-free audio fade around sector erase */
    tc.save_fade_q15 = 0;
    fm1_delay_ms(16);

    base = tc_song_addr(slot);
    n_sec = (256u + len + 4095u) / 4096u;
    st_why = ST_WHY_LOOP;
    for (i = 0; i < n_sec; i++) {
        fm1_wdt_feed();
        if (st_erase(base + i * 4096u) != 0) {
            tc.save_fade_q15 = 32767;
            return -3;
        }
    }

    off = base + 256u;
    if (st_prog(off, &m, sizeof m) != 0) { tc.save_fade_q15 = 32767; return -4; }
    crc = st_crc_run(crc, &m, sizeof m);
    off += sizeof m;

    if (na > 0u) {
        uint32_t ba = na * (uint32_t)sizeof(tc_lev_t);
        if (st_prog(off, sa->ev, ba) != 0) { tc.save_fade_q15 = 32767; return -4; }
        crc = st_crc_run(crc, sa->ev, ba);
        off += ba;
    }
    if (nb > 0u) {
        uint32_t bb = nb * (uint32_t)sizeof(tc_lev_t);
        if (st_prog(off, sb->ev, bb) != 0) { tc.save_fade_q15 = 32767; return -4; }
        crc = st_crc_run(crc, sb->ev, bb);
    }

    memset(&h, 0, sizeof h);
    h.magic  = TC_SONG_MAGIC;
    h.ver    = TC_SONG_VER;
    h.slot   = slot;
    h.len    = len;
    h.crc    = crc;
    h.world  = tc.world;
    h.bpm    = tc.int_bpm;
    h.bars_a = sa->bars;
    h.bars_b = sb->bars;
    h.rsv[0] = h.rsv[1] = 0xFFFFFFFFu;
    h.hcrc   = st_crc32(&h, sizeof h - 4u);

    /* Atomic commit record written LAST */
    if (st_prog(base, &h, sizeof h) != 0) { tc.save_fade_q15 = 32767; return -5; }
    if (tc_song_read_hdr(slot, &chk) != 0 || chk.crc != h.crc) {
        tc.save_fade_q15 = 32767;
        return -6;
    }

    tc_song_info[slot].valid  = 1;
    tc_song_info[slot].world  = h.world;
    tc_song_info[slot].bpm    = h.bpm;
    tc_song_info[slot].bars_a = h.bars_a;
    tc_song_info[slot].bars_b = h.bars_b;
    tc.save_fade_q15 = 32767;
    return 0;
}

static int tc_song_load(uint8_t slot)
{
    tc_song_hdr_t h;
    tc_song_meta_t m;
    uint32_t base, off, rem, crc = 0, i;

    if (tc_song_read_hdr(slot, &h) != 0) return -1;
    base = tc_song_addr(slot);

    /* Verify full payload CRC BEFORE touching live state */
    off = base + 256u;
    rem = h.len;
    while (rem > 0u) {
        uint32_t k = rem > 256u ? 256u : rem;
        if (st_read(off, st_buf, k) != 0) return -2;
        crc = st_crc_run(crc, st_buf, k);
        off += k;
        rem -= k;
    }
    if (crc != h.crc) return -3;

    if (st_read(base + 256u, &m, sizeof m) != 0) return -4;
    if (m.count_a > TC_LOOP_MAX_EV || m.count_b > TC_LOOP_MAX_EV) return -5;
    if (sizeof m + ((uint32_t)m.count_a + (uint32_t)m.count_b) * (uint32_t)sizeof(tc_lev_t) > h.len) return -5;

    tc.save_fade_q15 = 0;
    tc_ev_push(TC_EV_PANIC, 0, 0);
    fm1_delay_ms(16);

    tc_lp.slot[0].state = TC_LP_STOPPED;
    tc_lp.slot[1].state = TC_LP_STOPPED;
    tc_lp.active_slot = 0;
    tc_lp.pending_slot = 0;
    tc_lp.loop_at_q15 = 0;

    off = base + 256u + (uint32_t)sizeof m;
    if (m.count_a > 0u) {
        uint32_t ba = (uint32_t)m.count_a * (uint32_t)sizeof(tc_lev_t);
        if (st_read(off, tc_lp.slot[0].ev, ba) != 0) { tc.save_fade_q15 = 32767; return -6; }
        off += ba;
    }
    if (m.count_b > 0u) {
        uint32_t bb = (uint32_t)m.count_b * (uint32_t)sizeof(tc_lev_t);
        if (st_read(off, tc_lp.slot[1].ev, bb) != 0) { tc.save_fade_q15 = 32767; return -6; }
    }

    tc_lp.slot[0].count = m.count_a; tc_lp.slot[0].len_ticks = m.len_a;
    tc_lp.slot[0].bars = m.bars_a; tc_lp.slot[0].pos_tick = 0; tc_lp.slot[0].cur_bar = 1;
    tc_lp.slot[0].cur_take = m.cur_take_a; tc_lp.slot[0].max_take = m.max_take_a;
    tc_lp.slot[0].snap_color = m.snap_a[0]; tc_lp.slot[0].snap_alive = m.snap_a[1];
    tc_lp.slot[0].snap_layer = m.snap_a[2]; tc_lp.slot[0].snap_mallet = m.snap_a[3];
    tc_lp.slot[0].snap_trem = m.snap_a[4];
    tc_lp.slot[0].state = (m.count_a > 0u && m.len_a > 0u) ? TC_LP_STOPPED : TC_LP_EMPTY;

    tc_lp.slot[1].count = m.count_b; tc_lp.slot[1].len_ticks = m.len_b;
    tc_lp.slot[1].bars = m.bars_b; tc_lp.slot[1].pos_tick = 0; tc_lp.slot[1].cur_bar = 1;
    tc_lp.slot[1].cur_take = m.cur_take_b; tc_lp.slot[1].max_take = m.max_take_b;
    tc_lp.slot[1].snap_color = m.snap_b[0]; tc_lp.slot[1].snap_alive = m.snap_b[1];
    tc_lp.slot[1].snap_layer = m.snap_b[2]; tc_lp.slot[1].snap_mallet = m.snap_b[3];
    tc_lp.slot[1].snap_trem = m.snap_b[4];
    tc_lp.slot[1].state = (m.count_b > 0u && m.len_b > 0u) ? TC_LP_STOPPED : TC_LP_EMPTY;

    tc.world      = m.world < TC_NWORLDS ? m.world : 0u;
    tc.play_mode  = m.play_mode < TC_PLAY_COUNT ? m.play_mode : TC_PLAY_SINGLE;
    tc.key_root   = m.key_root < 12u ? m.key_root : 0u;
    tc.key_minor  = m.key_minor & 1u;
    tc.octave     = (m.octave >= -2 && m.octave <= 2) ? m.octave : 0;
    tc.color      = m.color <= 127u ? m.color : 60u;
    tc.alive      = m.alive <= 127u ? m.alive : 20u;
    tc.cloud      = m.cloud <= 127u ? m.cloud : 20u;
    tc.pump       = m.pump <= 127u ? m.pump : 0u;
    tc.layer      = m.layer <= 127u ? m.layer : 20u;
    tc.mallet     = m.mallet <= 127u ? m.mallet : 30u;
    tc.hall       = m.hall <= 127u ? m.hall : 30u;
    tc.trem       = m.trem <= 127u ? m.trem : 0u;
    tc.freeze     = m.freeze & 1u;
    tc.reverse    = m.reverse & 1u;
    tc.shimmer    = m.shimmer & 1u;
    tc.delay_mode = m.delay_mode < TC_DLY_COUNT ? m.delay_mode : 0u;
    tc.auto_sub   = m.auto_sub & 1u;
    tc.groove_pat = m.groove_pat <= TC_NGROOVES ? m.groove_pat : 0u;
    tc.groove_lvl = m.groove_lvl <= 127u ? m.groove_lvl : 78u;
    tc.groove_fill = m.groove_fill <= 2u ? m.groove_fill : 1u;
    tc.scale_lock = m.scale_lock & 1u;
    tc.groove_playing = 0;
    tc.swing      = (m.swing >= 50u && m.swing <= 68u) ? m.swing : 50u;
    tc.arp_on     = m.arp_on & 1u;
    tc.arp_mode   = m.arp_mode < TC_ARP_COUNT ? m.arp_mode : 0u;
    tc.loop_multi = m.loop_multi & 1u;
    tc.scene_idx  = m.scene_idx < 4u ? m.scene_idx : 0u;
    tc.prog_idx   = m.pad[0] & 7u;
    tc.prog_auto_step = (m.pad[0] >> 3) & 1u;
    tc.vel_curve  = ((m.pad[0] >> 4) & 3u) <= 2u ? ((m.pad[0] >> 4) & 3u) : 1u;
    tc.stem_mute  = 0;
    tc.morph_active = 0;
    if (m.int_bpm >= 60u && m.int_bpm <= 180u)
        tc_clock_set_int_bpm(m.int_bpm);
    for (i = 0; i < 4u; i++) {
        if (m.scenes[i].world < TC_NWORLDS)
            tc_scenes[i] = m.scenes[i];
    }

    tc.save_fade_q15 = 32767;
    tc.ui_dirty_cc = 1;
    return 0;
}
