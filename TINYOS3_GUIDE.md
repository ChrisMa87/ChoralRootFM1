# TinyOS 3.3 — Sound-World Machine (1-Seiten-Bedienkarte)

> **Design:** Daylight Ceramic Studio (`#F4F0E8`) · **Hardware:** M-VAVE FM-1 · **Setup:** Akai MPC Sample (MIDI-Clock-Master über 3,5 mm TRS) → FM-1.

---

## 1. Flache 3-Ebenen-Architektur (Null Menü-Labyrinth!)
1. **Ebene 1 — `JAM` (Default & `HOME`):** Statusleiste (Welt + Looper-Pille + `EXT/INT` Sync-Pille), **Living Sound Aura** (3 atmende Ringe mit `CLOUD`/`ALIVE`/`PUMP`/Aftertouch, Akkordname, Status-Chips `FRZ · REV · SHM · STP`, Vermilion-Bogen bei `SEQ`/`BUILD`) + 4 taktile Keramik-Regler **`K1` COLOR · `K2` ALIVE · `K3` CLOUD · `K4` PUMP**.
2. **Ebene 2a — `EDIT` (`SCULPT`):** `K1` **`LAYER`** (Modal ↔ Bed) · `K2` **`MALLET`** (Filz ↔ Glas) · `K3` **`HALL`** (22-kHz FDN Studio-Hall) · `K4` **`TREM`** (Vibraphon-Motor). 2. Tap `EDIT` oder `HOME` schließt.
3. **Ebene 2b — `SAVE` (`SCENES A–D`):** 2×2-Kacheln mit **1-Takt-MPC-Smooth-Morph** (Auswahl via `SELECT`, `K1..K4` oder Tasten **`C4 / D4 / E4 / F4`**). `Hold SAVE` (~400 ms) sichert klickfrei in Flash.
4. **Ebene 3 — `Hold GLO` (~400 ms, `SYSTEM`):** `SELECT` = MIDI-Kanal (`OMNI / 1..16`), `ALGORITHM` = Clock (`AUTO / INT`), `K1` = BPM (`60..180`), `K2` = AT-Kurve (`SOFT/MED/DEEP`), `K3` = Build (`2/4 BAR`), `K4` = Loop (`AUTO/2/4/8B`).

---

## 2. Die 8 Klangwelten (`PRESETS`-Regler)
| # | Welt | Charakter |
|---|---|---|
| 1 | **FELT CLOUD** | Filz-Hammer-Piano + warmes Pad-Bed + weite Stereo-Wolke & Hall |
| 2 | **MICRO MOSAIC** | Holz-Mallet + beat-gesyncte 1/8- & 1/16-Stereo-Micro-Loops (teils rückwärts) |
| 3 | **VIBRA TREM** | Warmes Vibraphon mit echtem Motor-Tremolo + Shimmer-Halo |
| 4 | **TAPE SWARM** | Breites, warm eierndes Analog-Tape-Pad + Hiss + MPC-Pump |
| 5 | **CHOIR MIST** | Warme 2-Band Vocal-Formant-Fläche + seidiger FDN-Studio-Hall |
| 6 | **GLASS PLUCK** | Organische Harfen-/Glas-Resonanzen + Reverse-Cloud & Shimmer |
| 7 | **DRONE FREEZE** | Langsam aufblühende harmonische Fläche für Endlos-Freeze & Morphing |
| 8 | **DEEP PULSE** | Gesättigter Tape-Sub/Bass mit beat-gesynctem Filter-Groove |

## 3. Die 4 Factory-Scenes (`SAVE` → `A–D`)
- **`A · INTIMATE`** (`FELT CLOUD`, weich, ohne Pump) · **`B · ROLLING`** (`VIBRA TREM` + `ARP ROLL` + Shimmer)
- **`C · DROP PUMP`** (`TAPE SWARM`, starker MPC-Pump) · **`D · MIST FRZ`** (`CHOIR MIST`, Cloud + Shimmer + Freeze)

---

## 4. Alle echten FM-1-Tasten & Regler
- **Regler:** `PRESETS` (Welt 1–8) · `ALGORITHM` (`CHORD` ohne Root-Shifting / `OCT+5` / `SINGLE`) · `SELECT` (Tonart C–B Maj/Min) · `K1–K4` (Blau/Terracotta/Charcoal/Sage) · `MASTER` (Poti).
- **Performance:** `FX` (**Freeze**) · `SEL` (**Reverse**) · `ENV` (**Shimmer**) · `LFO` (Hold = **Tape Stop**) · `SEQ` (Hold = **Build-Up-Riser** 2/4 Takte → 16-ms-Drop!).
- **Live-Flow:** `ARP` (Tap = Toggle; Hold / +`ALGORITHM` = **`ROLL` / `BROKEN` / `PULSE` / `DRIFT`**) · `REC` (Tap = taktsynchrone Rec/Overdub/Stop; Hold = Clear) · `PLAY` (Tap = Start/Stop; Hold = Auto/2/4/8B).
- **Navigation:** `HOME` (Ebene schließen / Welt-Reset) · `OCT-` / `OCT+` (Oktave -2..+2; zusammen 5 s halten = **UBOOT-Recovery**).
- **Tastatur (`F3..G5`):** Alle 27 Tasten mit **Velocity**; untere 20 (`F3..C5`) mit **Aftertouch** (öffnet `COLOR`, Layer B, Shimmer & Drift).

---

## 5. MPC-Sample MIDI-CC-Tabelle (TRS 3,5 mm, RX-only)
| CC | Funktion | CC | Funktion |
|---|---|---|---|
| **12–15** | `COLOR` · `ALIVE` · `CLOUD` · `PUMP` | **25** | **Build-Up-Riser** (0–127 kontinuierlich) |
| **20** | Klangwelt `1..8` (nur bei Wechsel) | **26** | **Arp On/Off** (Rising-Edge) |
| **21–24** | `FREEZE` · `REVERSE` · `SHIMMER` · `TAPE STOP` | **27** | **Scene A–D Morph** (`0–31 / 32–63 / 64–95 / 96–127`) |
| **64 / 123** | Sustain / All Notes Off | **28–31** | `SCULPT`: `LAYER` · `MALLET` · `HALL` · `TREM` |

**Web-Installer:** `build/site/webapp/installer/index.html` (Chrome/Edge, USB, Paket `build/milestones/TinyOS_3.3_Studio.fwsc`, Identity `FM-1_920`).
