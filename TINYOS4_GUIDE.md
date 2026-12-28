# TinyOS 4.2 — Kurz-Bedienkarte (M-VAVE FM-1)

> **Design:** *Daylight Ceramic Studio* (`DAY`, Default) & *Warm Dusk* (`DUSK`, Nacht-Session) · **Audio:** 8 Stimmen Dual-Layer, 5 Fixed-Point-Topologien, 3-s-Stereo-Cloud, 22-kHz-FDN-Hall, Pocket Groove Companion & Master-Tilt · **Menüfrei!**

---

## 1. Ebenen & Navigation (echte FM-1-Tasten)

| Ebene | Öffnen / Schließen | `K1` (Blau) | `K2` (Orange) | `K3` (Weiß) | `K4` (Grün) |
|---|---|---|---|---|---|
| **`JAM`** (Hauptscreen) | Boot-Default / `HOME` | **`COLOR`** (Filter / Morph) | **`ALIVE`** (Drift / Bewegung) | **`CLOUD`** (`0 %` = 100 % Dry!) | **`PUMP`** (MPC-Sidechain) |
| **`EDIT`** (`SCULPT`) | Tap `EDIT` (2× / `HOME` zu) | **`LAYER`** (Bed / Sub) | **`CHAR`** (Mallet / Bark / Drive) | **`HALL`** (FDN-Studio-Hall) | **`MOTION`** (Tremolo / Chorus) |
| **`GLO`** (`GROOVE`) | Kurz-Tap `GLO` (< 350 ms) | **`BEAT`** (`OFF` / `01..08`) | **`BPM`** (`60..145`) | **`SWING`** (`50..68 %`, Groove+Arp) | **`LEVEL`** (`0..100 %`) |
| **`SAVE`** (`SCENES A–D`) | Tap `SAVE` (`C4/D4/E4/F4` oder `K1–K4`) | Scene **`A`** | Scene **`B`** | Scene **`C`** | Scene **`D`** |
| **`SYSTEM`** | **`Hold GLO`** (≥ 400 ms) | Int. BPM | AT-Kurve (`SOFT/MED/DEEP`) | Build (`2/4` Bars) | Loop (`AUTO/2/4/8B`) |

**Toggles in `Hold GLO`:** `FX` = **`THEME: DAY / DUSK`** · `SEL` = **`TONE: WARM / STUDIO / AIR`** · `ENV` = **`LOOP: MULTI / FOLLOW`** · `PRESETS` = **`LED GUIDE: ON/OFF`** · `ALGORITHM` = **Clock `AUTO/INT`** · `SELECT` = **MIDI-CH (`OMNI/1..16`)** · **`Hold SAVE`** = Defaults + Scenes in Flash speichern.

**Header-Anzeigen:** Links `01..20` Instrument + Familien-Badge (`KEYS/PLUCK/ATMOS/BASS/LEAD`) · Mitte Dual-Loop-Pille (`A 2/4` / `B 1/4`, blinkt bei Bar-1-Wechsel) · Rechts Sync-Pille (`120 INT` / `92 EXT` mit Beat-/Groove-Punkt) + 4-Balken-Akku-Symbol (rot unter ~15 %).

---

## 2. Feste Encoder & Performance-Tasten

- **`PRESETS`:** Instrument `01..20` (kurzes Familien-Banner; laufende Stimmen klingen sauber im alten Instrument aus).
- **`ALGORITHM`:** 4 Spielmodi: **`SINGLE`** *(Boot-Default, 27 Tasten chromatisch)* · **`TRIAD`** *(saubere diatonische 3-Klänge, kein 7/9/11, verminderte Stufe als `sus2`)* · **`OCT+5`** *(Grundton + Oktave + Quinte)* · **`WIDE`** *(Maj7/Min9/11 + Voice-Leading + Velocity-Extensions)*.
- **`SELECT`:** Tonart (`C..B`, `M`/`m`) — steuert den 27-LED-Wegweiser (`Gedimmt` = Skala, `Mittel` = Loop-Töne, `Hell` = aktiv).
- **`OCT-` / `OCT+`:** Oktave `-2..+2`. **Beide kurz zusammen** = **Smart Chord-`HOLD`** (`HLD`-Pille; `HOME` löst). **5 s halten** = USB-UBOOT.
- **`FX`** = Toggle `FREEZE` · **`SEL`** = Toggle `REVERSE` · **`ENV`** = Toggle `SHIMMER` · **`LFO`** = Momentary `TAPE STOP`.
- **`ARP`:** Tap = On/Off · Hold (~400 ms) oder `ARP + ALGORITHM` = **`ROLL` · `BROKEN` · `PULSE` · `DRIFT` · `EUCLID`** (mit Swing).
- **`SEQ`:** Halten = **Build-Up-Riser** (HPF + Cloud + Hall → Drop beim Loslassen).
- **`HOME`:** Overlay schließen; auf `JAM`: `HOLD`/`BUILD` abräumen & Reset der aktuellen Klangwelt.

---

## 3. Multi-Timbraler Dual-Looper (`Part A ↔ Part B`)

1. **`REC` (Tap):** Taktsynchron aufnehmen → Overdub → Playback. **`Hold REC` (~400 ms):** Löscht nur den aktiven Slot.
2. **`PLAY` (Tap):** Start/Stop von Looper **und** aktivem Pocket-Groove zusammen (ohne Loop startet einfach der Beat!).
3. **`Hold PLAY` (~400 ms):** Wechselt zwischen **Slot `A` ↔ Slot `B`** (im Lauf quantisiert auf die nächste **Bar 1**).
4. **Multi-Timbral-Workflow (`LOOP: MULTI`, Default):**
   - Nimm Akkorde mit **`01 FELT PIANO`** auf Slot `A` auf.
   - Drehe `PRESETS` auf **`16 DEEP PULSE`** oder **`19 FLUTE LEAD`**.
   - Die aufgenommenen Akkorde bleiben exakt auf `FELT PIANO`, während du live (oder als Overdub) das neue Instrument spielst!

---

## 4. Alle 20 Studio-Instrumente (`PRESETS`)

| Familie | # | Instrument | Charakter / Topologie |
|---|---|---|---|
| **KEYS** | `01` | **FELT PIANO** | Karplus-Strong Filz-Saite + Key-Off-Thump (trockener Boot-Default) |
| | `02` | **REED RHODES** | Tine-EP + Velocity-Röhren-Bark + Stereo-Autopan |
| | `03` | **WARM WURLI** | Wurlitzer-200A-Reed + kerniger warmer Bark |
| | `04` | **MELLO FLUTE** | Luftige Tape-Flöte + Aftertouch-Vibrato |
| | `05` | **PUMP ORGAN** | Harmonium-Reed + Blasebalg-Aftertouch |
| **PLUCK** | `06` | **NYLON HARP** | Gezupfte KS-Saite + Reverse-Shimmer-Echo |
| | `07` | **KALIMBA BOX** | Intime Daumenklavier-Holzresonanz |
| | `08` | **MICRO MOSAIC** | 4-Moden-Holz-Mallet + beat-gesyncte 1/8- & 1/16-Micro-Loops |
| | `09` | **VIBRA TREM** | Vibraphon mit Motor-Tremolo + Shimmer-Halo |
| | `10` | **HANG DRUM** | Authentische Handpan (`1 : 2 : 3 : 4.2`) |
| **ATMOS** | `11` | **TAPE SWARM** | Detuned PolyBLEP-Tape-Pad + Chorus + MPC-Pump |
| | `12` | **CHOIR MIST** | Morphing `OOH ↔ AAH` Chor + weiter FDN-Hall |
| | `13` | **TAPE STRINGS** | Warme Tape-Strings + starker Stereo-Chorus |
| | `14` | **VINYL ORGAN** | Leicht eierndes Dusty-Combo-Organ-Pad |
| | `15` | **DRONE GLASS** | Langsam aufblühendes Glas-Bow-Endlos-Pad |
| **BASS / LEAD** | `16` | **DEEP PULSE** | Gesättigter PolyBLEP-Sub/Bass + beat-gesyncter Filter-Groove |
| | `17` | **REESE WARM** | 3-Osc-Detuned-Reese-Bass + Glide & Chorus |
| | `18` | **LOFI LEAD** | Warmer Solo-Lead mit Glide & AT-Vibrato |
| | `19` | **FLUTE LEAD** | Luftiger Solo-Flöten-Lead mit Glide & AT-Vibrato |
| | `20` | **BOWED CELLO** | Gestrichenes Cello mit Bogen-Druck (AT) & Glide |

**8 Pocket Grooves (`GLO`):** `01 LOFI DUST` · `02 UK GARAGE` · `03 HOUSE 4x4` · `04 TINY BRUSH` · `05 BREAKBEAT` · `06 AMBIENT PLS` · `07 AFRO SHAKER` · `08 HALF-TIME`. *(Auto-Mute bei ankommender `EXT`-MPC-Clock!)*

**4 Factory-Scenes (`SAVE`):** **`A · CLN TRIAD`** (`01 FELT PIANO`, `TRIAD`, trocken, Beat `OFF`) · **`B · TINY GRV`** (`09 VIBRA TREM`, `ARP ROLL`, `04 TINY BRUSH` @ 92) · **`C · GRG DROP`** (`11 TAPE SWARM`, `WIDE`, `PUMP 65%`, `02 UK GARAGE` @ 128) · **`D · NGHT MST`** (`12 CHOIR MIST`, `WIDE`, Cloud+Hall, Beat `OFF`).

---

## 5. MPC-Sample MIDI-CC-Tabelle (TRS RX & USB-MIDI)

| CC | Parameter | Bereich / Auslösung |
|---|---|---|
| `12–15` | `COLOR` · `ALIVE` · `CLOUD` · `PUMP` | `0–127` kontinuierlich |
| `20` | Instrument `01..20` | `(cc × 20) >> 7`, nur bei Wechsel |
| `21–24` | `FREEZE` · `REVERSE` · `SHIMMER` · `TAPE STOP` | Flanke (`21–23`) / Hold (`24`) |
| `25` | Build-Up-Riser | `0–127` kontinuierlich |
| `26` | Arp On/Off | Rising-Edge |
| `27` | Scene `A–D` (1-Bar Smooth-Morph) | `0–31` A · `32–63` B · `64–95` C · `96–127` D |
| `28–31` | `SCULPT`: `LAYER` · `CHAR` · `HALL` · `MOTION` | `0–127` kontinuierlich |
| `32` | Smart Chord-`HOLD` Toggle | Rising-Edge |
| `33` | Loop Slot `A ↔ B` (Bar-1-Switch) | Rising-Edge |
| `34` | Atmendes `DUST` (nur bei aktivem Signal) | `0–127` geglättet |
| `35` | Musical `MUTATE` | Rising-Edge |
| `36` | Pocket Groove Pattern | `OFF` / `01..08` |
| `37` | Pocket Groove Level | `0–127` |
| `38` | MPC Swing (Groove + Arp) | `50–68 %` |
