# TinyOS 3.5.1 — Boutique Sound-World Machine (1-Seiten-Bedienkarte)

> **Design:** Daylight Ceramic Studio (`#F4F0E8`) · **Hardware:** M-VAVE FM-1 · **Setup:** Akai MPC Sample (MIDI-Clock-Master über 3,5 mm TRS) → FM-1.

---

## 1. Flache 3-Ebenen-Architektur (Null Menü-Labyrinth!)
1. **Ebene 1 — `JAM` (Default & `HOME`):** Statusleiste (`01..16` + Name + Dual-Loop-Pille `A/B` + `EXT/INT` Sync-Pille), **Living Sound Aura** (links Familien-Badge `KEYS / PLUCK / ATMOS / BASS / LEAD`, rechts Modus-Badge **`SINGLE / TRIAD / OCT+5 / WIDE`**, 3 atmende Ringe, Akkordname, **5 Status-Chips `HLD · FRZ · REV · SHM · STP`**, Vermilion-Bogen bei `SEQ`/`BUILD`) + 4 taktile Keramik-Regler **`K1` COLOR · `K2` ALIVE · `K3` CLOUD · `K4` PUMP** (`CLOUD=0%` = komplett ohne Granular-Wolke; mit `HALL=0%` 100 % trocken!).
2. **Ebene 2a — `EDIT` (`SCULPT` / `Hold EDIT = MUTATE`):** `K1` **`LAYER`** (Layer/Bed) · `K2` **`CHAR`** (Filz↔Glas / Tine / PWM / Mallet) · `K3` **`HALL`** (22-kHz FDN Studio-Hall) · `K4` **`MOTION`** (Tremolo / Autopan / Vibrato). 2. Tap `EDIT` oder `HOME` schließt. **`Hold EDIT` (~400 ms)** würfelt sicher neu (`MUTATED`).
3. **Ebene 2b — `SAVE` (`SCENES A–D`):** 2×2-Kacheln mit **1-Takt-MPC-Smooth-Morph** (Auswahl via `SELECT`, `K1..K4` oder **`C4 / D4 / E4 / F4`**). `Hold SAVE` (~500 ms) sichert klickfrei in Flash.
4. **Ebene 3 — `Hold GLO` (~400 ms, `SYSTEM`):** `PRESETS` = **`LED GUIDE` (`ON/OFF`)** · `SELECT` = MIDI-Kanal (`OMNI / 1..16`) · `ALGORITHM` = Clock (`AUTO / INT`) · `K1` = BPM (`60..180`) · `K2` = AT-Kurve (`SOFT/MED/DEEP`) · `K3` = Build (`2/4 BAR`) · `K4` = Loop (`AUTO/2/4/8B`) · Anzeige `DUST %` (`CC 34`).

---

## 2. Die 16 Boutique-Instrumente (`PRESETS`, 5 Fixed-Point-Topologien)
| Familie | # | Instrument | Topologie / Charakter |
|---|---|---|---|
| **KEYS** | 01 | **FELT PIANO** | `STRING_KS` — Karplus-Strong Filz-Saite + Key-Off-Thump + Pad-Bed |
| **KEYS** | 02 | **REED RHODES** | `TINE_EP` — Tine-EP + Velocity-Röhren-Bark (`vel>85`) + Stereo-Autopan |
| **KEYS** | 03 | **MELLO FLUTE** | `WAVETABLE` — `MELLO_FLUTE ↔ HOLLOW_WOOD` + AT-Vibrato |
| **KEYS** | 04 | **PUMP ORGAN** | `WAVETABLE` — `PUMP_ORGAN ↔ SOFT_BRASS` + Blasebalg-Aftertouch |
| **PLUCK** | 05 | **NYLON HARP** | `STRING_KS` — Helle gezupfte Saite + Key-Off-Thump + Reverse-Shimmer |
| **PLUCK** | 06 | **MICRO MOSAIC** | `MODAL_MALLET` — 4-Moden-Holz + beat-gesyncte 1/8 & 1/16 Micro-Loops |
| **PLUCK** | 07 | **VIBRA TREM** | `MODAL_MALLET` — Vibraphon + Motor-Tremolo + Shimmer-Halo |
| **PLUCK** | 08 | **HANG DRUM** | `MODAL_MALLET` — Handpan-Obertöne `1 : 2 : 3 : 4.2` + Key-Off-Thump |
| **ATMOS** | 09 | **TAPE SWARM** | `ANALOG_BLEP` — 3× PolyBLEP Tape-Pad + Chorus + MPC-Pump |
| **ATMOS** | 10 | **CHOIR MIST** | `WAVETABLE` — `CHOIR_OOH ↔ CHOIR_AAH` + breiter Chorus & Hall |
| **ATMOS** | 11 | **TAPE STRINGS** | `WAVETABLE` — `TAPE_STRINGS ↔ BOWED_CELLO` + Ensemble-Chorus |
| **ATMOS** | 12 | **DRONE GLASS** | `WAVETABLE` — `GLASS_BOW ↔ TINE_BELL` + Endlos-Cloud & Shimmer |
| **BASS** | 13 | **DEEP PULSE** | `ANALOG_BLEP` — PolyBLEP Sub/Pulse + Filter-Groove + Glide (`SINGLE`) |
| **BASS** | 14 | **REESE WARM** | `ANALOG_BLEP` — 3× Detuned Reese-Bass + Glide + Stereo-Chorus |
| **LEAD** | 15 | **LOFI LEAD** | `ANALOG_BLEP` — Warmer PolyBLEP-Lead + Glide + AT-Vibrato |
| **LEAD** | 16 | **BOWED CELLO** | `WAVETABLE` — `BOWED_CELLO ↔ WARM_SAW` + Bogen-Druck & Glide |

## 3. Die 4 Factory-Scenes (`SAVE` → `A–D`)
- **`A · CLN TRIAD`** (`01 FELT PIANO`, **`TRIAD`**, `CLOUD=0%`, `HALL=22%`, `PUMP=0%`) · **`B · VIBRA RL`** (`07 VIBRA TREM` + `ARP ROLL` + Shimmer)
- **`C · REESE PM`** (`14 REESE WARM`, starker MPC-Pump) · **`D · CHOIR MS`** (`10 CHOIR MIST`, Cloud + Shimmer + Freeze)

---

## 4. Alle echten FM-1-Tasten, Combos & 27-LED-Guide
- **Regler:** `PRESETS` (Instrument 01–16; Boot: `01 FELT PIANO` trocken & direkt mit `CLOUD≈15%`, `ALIVE≈15%`, `PUMP=0%`, `HALL≈25%`) · `ALGORITHM` (4 Modi: **`SINGLE`** *Boot-Default, 27 Tasten polyphon* / **`TRIAD`** *saubere diatonische 3-Klänge, verminderte Stufe = `sus2`, kein 7/9/11, max. 2–4 ms Humanize* / **`OCT+5`** / **`WIDE`** *Maj7/Min9/11 + Voice-Leading + Velocity-Extensions*) · `SELECT` (Tonart C–B Maj/Min) · `K1–K4` (Blau/Terracotta/Charcoal/Sage) · `MASTER` (Poti).
- **Performance:** `FX` (**Freeze**) · `SEL` (**Reverse**) · `ENV` (**Shimmer**) · `LFO` (Hold = **Tape Stop**) · `SEQ` (Hold = **Build-Up-Riser** 2/4 Takte → 16-ms-Drop!).
- **Live-Flow & Dual-Loop (`A ↔ B`):**
  - `ARP`: Tap = Toggle; Hold / +`ALGORITHM` = **`ROLL` / `BROKEN` / `PULSE` / `DRIFT` / `EUCLID`** (3/16 + punktierte 8tel).
  - `REC`: Tap = taktsynchrone Rec/Overdub/Stop; Hold (~400 ms) = **nur aktiven Slot löschen**.
  - `PLAY`: Tap = Start/Stop; Hold (~400 ms) = **Loop Slot `A ↔ B` wechseln** (laufend quantisiert auf **Bar 1**, gestoppt sofort).
- **Smart Chord-Hold & Navigation:** **`OCT-` + `OCT+` zusammen** (60-ms-Combo) = **`HOLD` On/Off** (5 s zusammen = **UBOOT-Recovery**) · Einzel-Tap `OCT-`/`OCT+` = Oktave -2..+2 · **`HOME`** = `HOLD`/Build aus, Ebene schließen / Instrument-Reset.
- **27-LED-Guide (`F3..G5`, `Hold GLO` → `PRESETS`):** Stufe 1 (sanft) = **Skalentöne** · Stufe 2 (mittel) = **klingende Loop-Töne** · Stufe 3 (hell) = **gedrückte / per `HOLD` gehaltene Tasten**.

---

## 5. MPC-Sample MIDI-CC-Tabelle (TRS 3,5 mm, RX-only)
| CC | Funktion | CC | Funktion |
|---|---|---|---|
| **12–15** | `COLOR` · `ALIVE` · `CLOUD` · `PUMP` | **26** | **Arp On/Off** (Rising-Edge) |
| **20** | **Instrument `01..16`** (`val >> 3`, nur Wechsel) | **27** | **Scene A–D Morph** (`0–31 / 32–63 / 64–95 / 96–127`) |
| **21–24** | `FREEZE` · `REVERSE` · `SHIMMER` · `TAPE STOP` | **28–31** | `SCULPT`: `LAYER` · `CHAR` · `HALL` · `MOTION` |
| **25** | **Build-Up-Riser** (0–127 kontinuierlich) | **32 / 33** | **Smart Chord-Hold** / **Loop Slot `A ↔ B`** (Rising-Edge) |
| **64 / 123** | Sustain / All Notes Off | **34 / 35** | **`DUST`-Intensität** (0–127) / **Musical `MUTATE`** (Rising-Edge) |

**Web-Installer:** `build/site/webapp/installer/index.html` (Chrome/Edge, USB, Paket `build/milestones/TinyOS_3.5.1_Playable.fwsc`, Identity `FM-1_920`).
