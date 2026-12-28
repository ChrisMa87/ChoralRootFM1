# TinyOS 3.4 — Sound-World Machine (1-Seiten-Bedienkarte)

> **Design:** Daylight Ceramic Studio (`#F4F0E8`) · **Hardware:** M-VAVE FM-1 · **Setup:** Akai MPC Sample (MIDI-Clock-Master über 3,5 mm TRS) → FM-1.

---

## 1. Flache 3-Ebenen-Architektur (Null Menü-Labyrinth!)
1. **Ebene 1 — `JAM` (Default & `HOME`):** Statusleiste (Welt + Dual-Loop-Pille `A/B` + `EXT/INT` Sync-Pille), **Living Sound Aura** (3 atmende Ringe mit `CLOUD`/`ALIVE`/`PUMP`/Aftertouch, Akkordname, **5 Status-Chips `HLD · FRZ · REV · SHM · STP`**, Vermilion-Bogen bei `SEQ`/`BUILD`) + 4 taktile Keramik-Regler **`K1` COLOR · `K2` ALIVE · `K3` CLOUD · `K4` PUMP**.
2. **Ebene 2a — `EDIT` (`SCULPT` / `Hold EDIT = MUTATE`):** `K1` **`LAYER`** (Modal ↔ Bed) · `K2` **`MALLET`** (Filz ↔ Glas) · `K3` **`HALL`** (22-kHz FDN Studio-Hall) · `K4` **`TREM`** (Vibraphon-Motor). 2. Tap `EDIT` oder `HOME` schließt. **`Hold EDIT` (~400 ms)** würfelt `COLOR/ALIVE/CLOUD/LAYER/MALLET/HALL` musikalisch sicher neu (`MUTATED`).
3. **Ebene 2b — `SAVE` (`SCENES A–D`):** 2×2-Kacheln mit **1-Takt-MPC-Smooth-Morph** (Auswahl via `SELECT`, `K1..K4` oder Tasten **`C4 / D4 / E4 / F4`**). `Hold SAVE` (~500 ms) sichert klickfrei in Flash.
4. **Ebene 3 — `Hold GLO` (~400 ms, `SYSTEM`):** `PRESETS` = **`LED GUIDE` (`ON/OFF`)** · `SELECT` = MIDI-Kanal (`OMNI / 1..16`) · `ALGORITHM` = Clock (`AUTO / INT`) · `K1` = BPM (`60..180`) · `K2` = AT-Kurve (`SOFT/MED/DEEP`) · `K3` = Build (`2/4 BAR`) · `K4` = Loop (`AUTO/2/4/8B`) · Anzeige `DUST %` (`CC 34`).

---

## 2. Die 8 Klangwelten (`PRESETS`-Regler)
| # | Welt | Charakter |
|---|---|---|
| 1 | **FELT CLOUD** | Filz-Hammer-Piano (+ Key-Off-Thump) + warmes Pad-Bed + weite Stereo-Wolke & Hall |
| 2 | **MICRO MOSAIC** | Holz-Mallet + beat-gesyncte 1/8- & 1/16-Stereo-Micro-Loops (teils rückwärts) |
| 3 | **VIBRA TREM** | Warmes Vibraphon (+ Key-Off-Thump) mit Motor-Tremolo + Shimmer-Halo |
| 4 | **TAPE SWARM** | Breites, warm eierndes Analog-Tape-Pad + atmendes `DUST` + MPC-Pump |
| 5 | **CHOIR MIST** | Warme 2-Band Vocal-Formant-Fläche + seidiger FDN-Studio-Hall |
| 6 | **GLASS PLUCK** | Organische Harfen-/Glas-Resonanzen (+ Key-Off-Thump) + Reverse-Cloud & Shimmer |
| 7 | **DRONE FREEZE** | Langsam aufblühende harmonische Fläche für Endlos-Freeze & Morphing |
| 8 | **DEEP PULSE** | Gesättigter Tape-Sub/Bass mit beat-gesynctem Filter-Groove |

## 3. Die 4 Factory-Scenes (`SAVE` → `A–D`)
- **`A · INTIMATE`** (`FELT CLOUD`, weich, ohne Pump) · **`B · ROLLING`** (`VIBRA TREM` + `ARP ROLL` + Shimmer)
- **`C · DROP PUMP`** (`TAPE SWARM`, starker MPC-Pump) · **`D · MIST FRZ`** (`CHOIR MIST`, Cloud + Shimmer + Freeze)

---

## 4. Alle echten FM-1-Tasten, Combos & 27-LED-Guide
- **Regler:** `PRESETS` (Welt 1–8) · `ALGORITHM` (`CHORD` mit **Pianist-Voice-Leading + Velocity-Bloom** ohne Root-Shifting / `OCT+5` / `SINGLE`) · `SELECT` (Tonart C–B Maj/Min) · `K1–K4` (Blau/Terracotta/Charcoal/Sage) · `MASTER` (Poti).
- **Performance:** `FX` (**Freeze**) · `SEL` (**Reverse**) · `ENV` (**Shimmer**) · `LFO` (Hold = **Tape Stop**) · `SEQ` (Hold = **Build-Up-Riser** 2/4 Takte → 16-ms-Drop!).
- **Live-Flow & Dual-Loop (`A ↔ B`):**
  - `ARP`: Tap = Toggle; Hold / +`ALGORITHM` = **`ROLL` / `BROKEN` / `PULSE` / `DRIFT` / `EUCLID`** (3/16 + punktierte 8tel).
  - `REC`: Tap = taktsynchrone Rec/Overdub/Stop; Hold (~400 ms) = **nur aktiven Slot löschen**.
  - `PLAY`: Tap = Start/Stop; Hold (~400 ms) = **Loop Slot `A ↔ B` wechseln** (laufend quantisiert auf **Bar 1**, gestoppt sofort).
- **Smart Chord-Hold & Navigation:** **`OCT-` + `OCT+` zusammen** (60-ms-Combo) = **`HOLD` On/Off** (5 s zusammen halten = **UBOOT-Recovery**) · Einzel-Tap `OCT-`/`OCT+` = Oktave -2..+2 · **`HOME`** = `HOLD`/Build aus, Ebene schließen / Welt-Reset (inkl. `MUTATE` zurück).
- **27-LED-Guide (`F3..G5`, `Hold GLO` → `PRESETS`):** Stufe 1 (sanft) = **Skalentöne** · Stufe 2 (mittel) = **klingende Loop-Töne** · Stufe 3 (hell) = **gedrückte / per `HOLD` gehaltene Tasten**.
- **Tastatur (`F3..G5`):** Alle 27 Tasten mit **Velocity** (`<60` Dreiklang · `60..99` M7/m9/9 · `>=100` 9/11 + breiteres Strum); untere 20 (`F3..C5`) mit **Aftertouch** (öffnet `COLOR`, Layer B, Shimmer & Drift).
- **Atmendes `DUST`:** Prozedurales Band-/Vinyl-Flüstern über Audio-Envelope-Follower — atmet mit Klang & `PUMP` mit und fällt in Pausen exakt auf **0** ab.

---

## 5. MPC-Sample MIDI-CC-Tabelle (TRS 3,5 mm, RX-only)
| CC | Funktion | CC | Funktion |
|---|---|---|---|
| **12–15** | `COLOR` · `ALIVE` · `CLOUD` · `PUMP` | **26** | **Arp On/Off** (Rising-Edge) |
| **20** | Klangwelt `1..8` (nur bei Wechsel) | **27** | **Scene A–D Morph** (`0–31 / 32–63 / 64–95 / 96–127`) |
| **21–24** | `FREEZE` · `REVERSE` · `SHIMMER` · `TAPE STOP` | **28–31** | `SCULPT`: `LAYER` · `MALLET` · `HALL` · `TREM` |
| **25** | **Build-Up-Riser** (0–127 kontinuierlich) | **32 / 33** | **Smart Chord-Hold** / **Loop Slot `A ↔ B`** (Rising-Edge) |
| **64 / 123** | Sustain / All Notes Off | **34 / 35** | **`DUST`-Intensität** (0–127) / **Musical `MUTATE`** (Rising-Edge) |

**Web-Installer:** `build/site/webapp/installer/index.html` (Chrome/Edge, USB, Paket `build/milestones/TinyOS_3.4_Flow.fwsc`, Identity `FM-1_920`).
