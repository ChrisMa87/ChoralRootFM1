/* SPDX-License-Identifier: GPL-3.0-only
 * TinyOS 3.2 — Humanized Marimba-Roll & Broken-Chord-Arp (96 PPQN MPC-locked)
 * Patterns: 0=ROLL (1/16 dynamic wave), 1=BROKEN (piano), 2=PULSE (syncopated), 3=DRIFT */

static const char *const TC_ARP_NAMES[4] = {"ROLL", "BROKEN", "PULSE", "DRIFT"};

static struct {
    uint8_t  notes[16];
    uint8_t  vels[16];
    uint8_t  count;
    uint8_t  step;
    uint8_t  tick_acc;
    uint8_t  last_note;
    uint8_t  gate_ticks;
    uint8_t  pad;
    uint32_t rng;
} tc_arp;

static void tc_arp_init(void)
{
    memset(&tc_arp, 0, sizeof tc_arp);
    tc_arp.rng = 0xA8903200u;
}

static uint32_t tc_arp_rng(void)
{
    tc_arp.rng ^= tc_arp.rng << 13;
    tc_arp.rng ^= tc_arp.rng >> 17;
    tc_arp.rng ^= tc_arp.rng << 5;
    return tc_arp.rng;
}

static void tc_arp_clear(void)
{
    if (tc_arp.last_note) {
        tc_synth_note_off_src(tc_arp.last_note, TC_SRC_ARP);
        tc_looper_rec_note(tc_arp.last_note, 0, 0);
        tc_arp.last_note = 0;
    }
    tc_arp.count = 0;
    tc_arp.step = 0;
    tc_arp.tick_acc = 0;
    tc_arp.gate_ticks = 0;
}

static void tc_arp_set_chord(const uint8_t *notes, uint8_t vel, uint8_t n)
{
    uint32_t i;
    tc_arp.count = n > 16u ? 16u : n;
    for (i = 0; i < tc_arp.count; i++) {
        tc_arp.notes[i] = notes[i];
        tc_arp.vels[i] = vel;
    }
    tc_arp.step = 0;
    tc_arp.tick_acc = 96; /* trigger immediately on next tick */
}

static void tc_arp_tick(void)
{
    uint8_t steps = tc_clk.tick96_step;
    if (!tc.arp_on || !steps || tc_arp.count == 0u) {
        if (tc_arp.gate_ticks && steps) {
            if (steps >= tc_arp.gate_ticks) {
                tc_arp.gate_ticks = 0;
                if (tc_arp.last_note) {
                    tc_synth_note_off_src(tc_arp.last_note, TC_SRC_ARP);
                    tc_looper_rec_note(tc_arp.last_note, 0, 0);
                    tc_arp.last_note = 0;
                }
            } else {
                tc_arp.gate_ticks -= steps;
            }
        }
        return;
    }

    static const uint8_t STEP_DIV[4] = {24u, 36u, 48u, 24u}; /* 1/16, dotted-feel, 1/8, 1/16 */
    uint8_t div = STEP_DIV[tc.arp_mode & 3u];

    while (steps--) {
        if (tc_arp.gate_ticks) {
            tc_arp.gate_ticks--;
            if (!tc_arp.gate_ticks && tc_arp.last_note) {
                tc_synth_note_off_src(tc_arp.last_note, TC_SRC_ARP);
                tc_looper_rec_note(tc_arp.last_note, 0, 0);
                tc_arp.last_note = 0;
            }
        }
        tc_arp.tick_acc++;
        if (tc_arp.tick_acc < div) continue;
        tc_arp.tick_acc = 0;

        uint32_t r = tc_arp_rng();
        uint8_t idx = 0, oct_up = 0, gate = (uint8_t)(div - 4u);
        uint8_t base_v = tc_arp.vels[0] ? tc_arp.vels[0] : 88u;
        int32_t vel = base_v;

        switch (tc.arp_mode & 3u) {
        case 0: /* ROLL: dynamic marimba wave */
            idx = tc_arp.step % tc_arp.count;
            {
                static const int8_t WAVE[8] = {-18, -6, 10, 22, 18, 6, -8, -16};
                vel += WAVE[tc_arp.step & 7u] + (int32_t)(r & 7u) - 4;
            }
            gate = 16u;
            break;
        case 1: /* BROKEN: emotional piano arpeggio */
            {
                static const uint8_t ORD[8] = {0, 2, 1, 3, 2, 0, 3, 1};
                idx = ORD[tc_arp.step & 7u] % tc_arp.count;
                if ((tc_arp.step & 7u) == 3u) oct_up = 12u;
                vel += (int32_t)(r & 15u) - 8;
                gate = 30u;
            }
            break;
        case 2: /* PULSE: syncopated chord stabs */
            {
                static const uint8_t HITS[8] = {1, 0, 1, 1, 0, 1, 0, 1};
                if (!HITS[tc_arp.step & 7u]) { tc_arp.step++; continue; }
                idx = tc_arp.step % tc_arp.count;
                gate = 20u;
                vel += 12;
            }
            break;
        default: /* DRIFT: organic wandering sparks */
            idx = (uint8_t)(r % tc_arp.count);
            if ((r & 3u) == 0u) oct_up = 12u;
            if ((r & 7u) == 1u) { tc_arp.step++; continue; }
            vel = 58 + (int32_t)(r & 63u);
            gate = 22u;
            break;
        }
        tc_arp.step++;
        if (vel < 20) vel = 20;
        if (vel > 127) vel = 127;

        uint8_t note = (uint8_t)(tc_arp.notes[idx] + oct_up);
        if (note > 116u) note = (uint8_t)(note - 12u);

        if (tc_arp.last_note) {
            tc_synth_note_off_src(tc_arp.last_note, TC_SRC_ARP);
            tc_looper_rec_note(tc_arp.last_note, 0, 0);
        }
        tc_synth_note_on_src(note, (uint8_t)vel, TC_SRC_ARP);
        tc_looper_rec_note(note, (uint8_t)vel, 1);
        tc_arp.last_note = note;
        tc_arp.gate_ticks = gate;
    }
}
