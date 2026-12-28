# TinyOS 5.2 — Kurz-Bedienkarte (M-VAVE FM-1)

> **Flagship Release (`5.2`):** *Daylight Ceramic Studio* (`DAY`, Default) & *Warm Dusk* (`DUSK`, Nacht) · **Audio:** 24 Boutique-Instrumente (inkl. 3-Formant `VOX` Vocal-Chop), `-21.0 dB` kalibriert (`0.20 dB` Spread), 3-s-Stereo-Cloud, analoges Dotted-1/8-Delay, FDN-Hall, Auto-Sub, Pocket Groove (`09 USER` + Fills), SP-404 7-Pad `PERF`-Deck & Offline-WebMIDI-Studio · **Menüfrei!**

---

## 1. Ebenen & Navigation (echte FM-1-Tasten)

| Ebene | Öffnen / Schließen | `K1` (Blau) | `K2` (Orange) | `K3` (Weiß) | `K4` (Grün) |
|---|---|---|---|---|---|
| **`JAM`** | Boot-Default / `HOME` | `COLOR` (Filter / Vokal) | `ALIVE` (Drift / Mix) | `CLOUD` (`0 %` = Dry!) | `PUMP` (Sidechain) |
| **`EDIT`** (`SCULPT`) | Tap `EDIT` (`Hold` = `MUTATE`) | `LAYER` | `CHAR` | `HALL` | `MOTION` |
| **`GLO`** (`GROOVE`) | Kurz-Tap `GLO` (< 350 ms) | `BEAT` (`OFF/01..09`) | `BPM` (`60..145`) | `SWING` (`50..68 %`) | `LEVEL` (`0..100 %`) |
| **`PERF`** (`SP-404`) | Kurz-Tap `SEQ` (< 200 ms) | — (Split-Pads `F3..B3`!) | — | — | — |
| **`SAVE`** (`SCENES`) | Tap `SAVE` | Scene `A` | Scene `B` | Scene `C` | Scene `D` |
| **`SYSTEM`** | **`Hold GLO`** (≥ 400 ms) | Int. BPM | AT-Kurve | Build (`2/4B`) | Loop (`AUTO/2/4/8B`) |

- **`EDIT` (`SCULPT`):** `ALGORITHM` = **`DELAY` (`OFF · DOT 1/8 · 1/4 · PING`)** (wirkt auch bei `CLOUD=0%`!) · `SELECT` = **`AUTO-SUB` (`OFF / -1 OCT`)** (Mono-Sub unter `TRIAD`/`WIDE`). `Hold EDIT` = musikalisches **`MUTATE`**.
- **`GLO` (`GROOVE`):**
  - `K1` wählt `OFF`, `01..08` oder das editierbare **`09 USER`** (Standard: *Berlin Dub*, in Flash & WebMIDI Studio speicherbar).
  - `ALGORITHM` schaltet **`FILL: OFF / 4B / 8B`** (Default: `4B` — Rim-/Brush-/Open-Hat-Turnaround auf den letzten 2 Beats vor Bar 1).
  - **Live Stem-Mutes** auf den 4 oberen Tasten (LED hell = aktiv, aus = gemutet, klickfreier 6-ms-Fade): **`FX` = `BASE`** · **`SEL` = `DUBS`** · **`ENV` = `DRMS`** · **`LFO` = `ARP`**. (Auf `JAM` arbeiten sie normal als `FRZ/REV/SHM/STP`; `HOME` räumt alle ab.)
- **`SEQ` (Dual-Funktion):**
  - **Kurz-Tap (`< 200 ms`):** Schaltet das **SP-404 7-Pad Master Punch-In Deck (`PERF`)** ein/aus! Die unteren 7 Tasten **`F3..B3`** sind sofort Momentary-FX-Pads mit ~6-ms-Crossfade:
    - `F3` = **`1/8`** (Beat-Repeat Stutter) · `F#3` = **`1/16`** (Glitch Roll) · `G3` = **`HLF`** (0.5× Vinyl Downpitch) · `G#3` = **`REV`** (Reverse Swoosh) · `A3` = **`ISO`** (DJ HP Isolator) · `A#3` = **`LFI`** (8-bit Radio Crush) · `B3` = **`BRK`** (Master Tape-Brake).
  - **Halten (`≥ 200 ms`):** Momentary **`BUILD`**-Riser → Drop beim Loslassen.
- **`SAVE` (`SCENES`):** **`PRESETS`** wählt **Flash-Song `1..4`** · **`PLAY`** lädt den Song (Fade-Safe) · **`Hold SAVE` (~500 ms)** speichert Song + Loop `A/B` + Groove + Delay + Auto-Sub + Scenes dauerhaft in Flash (`0xC8000..0xD7FFF`).
- **Toggles in `Hold GLO` (`SYSTEM`):** `FX` = `THEME: DAY/DUSK` · `SEL` = `TONE: WARM/STD/AIR` · `ENV` = `LOOP: MULTI/FOLLOW` · `ARP` = **`SCALE LOCK: OFF / WHITE`** · `PRESETS` = `LED GUIDE: ON/OFF` · `ALGORITHM` = Clock `AUTO/INT` · `SELECT` = MIDI-CH.

---

## 2. Looper, Overdub-Undo, Spielmodi & `SCALE LOCK`

- **`ALGORITHM` (`JAM`):** **`SINGLE`** *(Boot-Default)* · **`TRIAD`** *(saubere diatonische 3-Klänge)* · **`OCT+5`** · **`WIDE`** *(Maj7/Min9/11 + Voice-Leading + Velocity-Bloom)*.
- **`SCALE LOCK: WHITE` (`Hold GLO → ARP`):** Legt die 7 exakten Stufen (`I..vii`) jeder beliebigen Tonart direkt auf die weißen Tasten `C–B` (schwarze Tasten rasten sanft ein; die 27 Key-LEDs heben Grundton `I` extra hell hervor).
- **`OCT- + OCT+` kurz zusammen:** Smart Chord-`HOLD` (`HLD`-Pille). **5 s halten:** USB-UBOOT.
- **`REC` (Tap):** Aufnahme → Overdub → Playback.
  - **`Hold REC` (1×, ~400 ms):** **Overdub-Undo** — löscht nur den letzten Take (`UNDO TAKE`), Grundakkorde laufen weiter!
  - **`Hold REC` (2× binnen 1,5 s):** Löscht den kompletten aktiven Slot (`CLEARED A/B`).
- **`PLAY` (Tap):** Start/Stop Looper + Groove. **`Hold PLAY` (~400 ms):** Wechsel `Slot A ↔ B` auf Bar 1.
- **`ARP`:** Tap = On/Off · Hold / `ARP+ALGORITHM` = `ROLL · BROKEN · PULSE · DRIFT · EUCLID` (mit Swing).

---

## 3. Alle 24 Studio-Instrumente (`PRESETS`)

| Familie | Instrumente |
|---|---|
| **KEYS** | `01 FELT PIANO` · `02 REED RHODES` · `03 WARM WURLI` · `04 MELLO FLUTE` · `05 PUMP ORGAN` |
| **PLUCK** | `06 NYLON HARP` · `07 KALIMBA BOX` · `08 MICRO MOSAIC` · `09 VIBRA TREM` · `10 HANG DRUM` |
| **ATMOS** | `11 TAPE SWARM` · `12 CHOIR MIST` · `13 TAPE STRINGS` · `14 VINYL ORGAN` · `15 DRONE GLASS` |
| **BASS / LEAD** | `16 DEEP PULSE` · `17 REESE WARM` · `18 LOFI LEAD` · `19 FLUTE LEAD` · `20 BOWED CELLO` |
| **VOX** | `21 ACTUAL VOX` *(DOT 1/8)* · `22 BREATH CHOP` *(1/4)* · `23 BURIAL HUM` *(Dusk-Pad)* · `24 SKY FORMANT` *(PING)* |

**9 Pocket Grooves (`GLO`):** `01 LOFI DUST` · `02 UK GARAGE` · `03 HOUSE 4x4` · `04 TINY BRUSH` · `05 BREAKBEAT` · `06 AMBIENT PLS` · `07 AFRO SHAKER` · `08 HALF-TIME` · **`09 USER`** *(editierbar via Studio Companion; Auto-Mute bei `EXT`-Clock).*

---

## 4. Offline WebMIDI Studio Companion (`build/site/webapp/studio/index.html`)

100 % offline, eine einzige HTML-Datei (Chrome/Edge, kein CDN, `M-UPGRADE OTA` bleibt unangetastet):
- **24-Instrument Sound Wall**, **2D XY Morph Pad**, Macro-/Sculpt-/Delay-/Auto-Sub-/Build-Regler, Scenes `A–D`, Live Stem-Mutes & **7 haltbare SP-404 `PERF`-Pads** (`CC 44`).
- **16-Step `09 USER` Groove Sequencer** (3×16 Kick/Rim/Hat: Klick = Soft, Shift/Doppelklick = Accent/Open Hat, 6 Starter-Patterns, `Pull`, `Push`, `Save to Flash`).
- **4 Flash-Song Backup & Restore** (Export → `.tinyos.json`, Import mit Chunk-ACK & CRC32-Prüfung).
- **Theme-Umschalter:** *Daylight Ceramic* & *Warm Dusk*, plus *Demo Mode* ohne Hardware.

---

## 5. MPC-Sample MIDI-CC-Tabelle (`12–44`, TRS RX & USB)

| CC | Funktion | Bereich / Auslösung |
|---|---|---|
| `12–15` | `COLOR` · `ALIVE` · `CLOUD` · `PUMP` | `0–127` |
| `20` | Instrument `01..24` | `(cc × 24) >> 7` |
| `21–24` | `FREEZE` · `REVERSE` · `SHIMMER` · `TAPE STOP` | Flanke / Hold |
| `25` | Build-Up-Riser | `0–127` |
| `26` / `27` | Arp Toggle / Scene `A–D` Morph | Edge / `0–31..96–127` |
| `28–31` | `SCULPT`: `LAYER` · `CHAR` · `HALL` · `MOTION` | `0–127` |
| `32–35` | `HOLD` · Loop `A↔B` · `DUST` · `MUTATE` | Edge / `0–127` / Edge |
| `36–38` | Groove Pattern · Level · Swing | `OFF/1..9 (USER)` · `0–127` · `50–68%` |
| `39` | Stereo Delay Mode | `0–31` OFF · `32–63` DOT 1/8 · `64–95` 1/4 · `96–127` PING |
| `40` | Smart Auto-Sub Toggle (`-1 OCT`) | Rising-Edge |
| `41` | Non-Destructive Overdub-Undo | Rising-Edge |
| `42` | Live Stem-Mute Bitmask | `bit0` BASE · `bit1` DUBS · `bit2` DRMS · `bit3` ARP |
| `43` | Flash Song-Slot laden (`1..4`) | `0–31` S1 · `32–63` S2 · `64–95` S3 · `96–127` S4 |
| `44` | SP-404 `PERF` Master FX Pad | `0` OFF · `1..7` (`1/8, 1/16, HLF, REV, ISO, LFI, BRK`) |
