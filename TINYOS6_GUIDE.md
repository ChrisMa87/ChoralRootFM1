# TinyOS 6.5 — Kurz-Bedienkarte (M-VAVE FM-1)

> **Pro Engines & DX7 Studio (`6.5`):** 6 echte Synthese-Engines (**`FM6`**, **`P5`**, **`FMT`**, **`VA`**, **`WHL`**, **`CZ1`**) · **40 Presets** (`01..32` Factory + `33..40` persistente User-**`DX7`**-Slots) · Blooper **`TAPE`**-Audio-Looper (`0 B` extra `.pool`) · **`PROG`** Song-Starter · Pocket Groove · SP-404 **`PERF`**-Deck · Offline-WebMIDI-Studio mit **`.syx`-Importer** · **Menüfrei!**

---

## 1. Ebenen & Bedienung (ausschließlich echte FM-1-Tasten)

| Ebene | Öffnen / Schließen | `K1` (Blau) | `K2` (Orange) | `K3` (Weiß) | `K4` (Grün) |
|---|---|---|---|---|---|
| **`JAM`** | Boot-Default / `HOME` | `COLOR` (Filter / Bright) | `ALIVE` (Drift / Wobble) | `CLOUD` (`0 %` = Dry!) | `PUMP` (Sidechain) |
| **`EDIT`** (`SCULPT`) | Tap `EDIT` (`Hold` = `MUTATE`) | `ENV` | `RES` | `HALL` | `MOTN` |
| **`GLO`** (`GROOVE`) | Kurz-Tap `GLO` (< 350 ms) | `BEAT` (`OFF/01..09`) | `BPM` (`60..145`) | `SWING` (`50..68 %`) | `LEVEL` (`0..100 %`) |
| **`PERF`** (`SP-404`) | Kurz-Tap `SEQ` (< 200 ms) | — (Split-Pads `F3..B3`) | — | — | — |
| **`SAVE`** (`SCENES`) | Tap `SAVE` | Scene `A` | Scene `B` | Scene `C` | Scene `D` |
| **`SYSTEM`** | **`Hold GLO`** (≥ 400 ms) | Int. BPM | AT-Kurve | Build (`2/4B`) | Loop (`AUTO/2/4/8B`) |

- **`Hold FX` (~400 ms) — Space Engine `CLOUD ↔ TAPE` (klickfreier Crossfade):**
  - Im **`CLOUD`**-Modus (Granular): `FX` = `FREEZE` · `SEL` = `REVERSE` · `ENV` = `SHIMMER` · `LFO` (Hold) = Tape Brake.
  - Im **`TAPE`**-Modus (Blooper-Micro-Looper, 0 B extra `.pool`): `FX` = **`REC → PLAY → DUB → PLAY`** · `SEL` = `REVERSE` · `ENV` = **`SPEED` (`1× / 0.5× / 2×`)** · `LFO` (Hold) = Tape Brake · `HOME` = Tape löschen.
  - `K2` (`ALIVE`) = Tape Stability / Wobble · `K3` (`CLOUD`) = Tape-Wet / im `DUB` Frippertronics-Feedback.
- **`EDIT` (`SCULPT`):** `ALGORITHM` = **`DELAY` (`OFF · DOT 1/8 · 1/4 · PING`)** (wirkt auch bei `CLOUD=0%`!) · `SELECT` = **`AUTO-SUB` (`OFF / -1 OCT`)**. `Hold EDIT` = musikalisches **`MUTATE`**.
- **`GLO` (`GROOVE`):** `ALGORITHM` = **`FILL: OFF / 4B / 8B`** · `FX/SEL/ENV/LFO` = **Live Stem-Mutes (`BASE / DUBS / DRMS / ARP`)**.
- **`SEQ`:** Kurz-Tap = **SP-404 7-Pad `PERF`-Deck (`F3..B3`: `1/8, 1/16, HLF, REV, ISO, LFI, BRK`)** · Halten = Momentary **`BUILD`**-Riser.
- **`SAVE` (`SCENES`):** `PRESETS` wählt Flash-Song `1..4` · `PLAY` lädt · `Hold SAVE` speichert dauerhaft in Flash (`0xC8000..0xD7FFF`).
- **`Hold GLO` (`SYSTEM`):** `FX` = `THEME: DAY/DUSK` · `SEL` = `TONE: WARM/STD/AIR` · `ENV` = `LOOP: MULTI/FOLLOW` · `ARP` = `SCALE LOCK: OFF/WHITE` · `PRESETS` = `LED GUIDE: ON/OFF` · `ALGORITHM` = Clock `AUTO/INT` · `SELECT` = MIDI-CH · **Letzte Zeile:** Live-CPU-Profiler (`CPU C0:__% C1:__% D:0`).
- **Tastenkombis:** `OCT- + OCT+` kurz = Smart Chord-`HOLD` · `OCT- + OCT+` **5 s halten** = USB-Update-Modus.

---

## 2. Spielmodi (`ALGORITHM` auf `JAM`) & Looper

- **`SINGLE`** *(Boot-Default)* · **`TRIAD`** (saubere diatonische Dreiklänge) · **`OCT+5`** · **`WIDE`** (`maj7`/`min9`/`11` + Pianist-Voice-Leading + Velocity-Bloom) · **`PROG`** (Song-Starter: 8 4-Akkord-Progressionen auf den weißen Tasten `C, D, E, F`; **`Hold ALGORITHM`** blättert durch alle 8 Progressionen!).
- **`REC`:** Tap = Aufnahme/Overdub/Play · `Hold REC` 1× = **Overdub-Undo** · 2× binnen 1,5 s = Slot löschen.
- **`PLAY`:** Tap = Start/Stop · `Hold PLAY` = Wechsel `Slot A ↔ B` auf Bar 1.
- **`ARP`:** Tap = On/Off · Hold = `ROLL · BROKEN · PULSE · DRIFT · EUCLID` (mit Swing).

---

## 3. Alle 40 Presets (`PRESETS`) & Engine-Badges

Die Header-Zeile zeigt zu jedem Preset das farbige Engine-Badge (**`FM6`** Blau · **`P5`** Terracotta · **`FMT`** Gold · **`VA`** Emerald · **`WHL`** Salbei · **`CZ1`** Anthrazit · **`DX7`** Vermilion).

| Gruppe | # | Name | Badge | # | Name | Badge |
|---|---:|---|---|---:|---|---|
| **KEYS (01–08)** | `01` | `TINE EP` | `FM6` | `05` | `FMT EP` | `FMT` |
| | `02` | `PIANO` | `FM6` | `06` | `FOREVR KEYS` | `P5` |
| | `03` | `REED EP` | `P5` | `07` | `JAZZ PERC` | `WHL` |
| | `04` | `VINT WURLI` | `P5` | `08` | `GOSPEL` | `WHL` |
| **PLUCK (09–14)** | `09` | `MARIMBA` | `FM6` | `12` | `BELLS` | `FM6` |
| | `10` | `HARP` | `FM6` | `13` | `FMT PLUCK` | `FMT` |
| | `11` | `KALIMBA` | `FM6` | `14` | `STICKY PLK` | `P5` |
| **PADS (15–22)** | `15` | `ITS PROPHET` | `P5` | `19` | `REVRB STRGS` | `P5` |
| | `16` | `REEDY STRPD` | `P5` | `20` | `CLOUD PAD` | `VA` |
| | `17` | `VOCAL PAD` | `P5` | `21` | `LUSH PAD` | `VA` |
| | `18` | `SOFT SWELL` | `P5` | `22` | `GLASS PAD` | `FM6` |
| **BASS (23–27)** | `23` | `FAT POLYBS` | `P5` | `26` | `DEEP SUB` | `VA` |
| | `24` | `BASS FACE` | `P5` | `27` | `PUNCH BASS` | `VA` |
| | `25` | `SOLID BASS` | `FM6` | | | |
| **LEADS (28–32)** | `28` | `ICONC BRASS` | `P5` | `31` | `CZ VOICE 1` | `CZ1` |
| | `29` | `SOFT LEAD` | `VA` | `32` | `FMT DRONE` | `FMT` |
| | `30` | `FLUTE` | `FM6` | | | |
| **USER DX7 (33–40)** | `33` | `TINE EP` *(Werk)* | `DX7` | `37` | `STRINGS` *(Werk)* | `DX7` |
| | `34` | `TINE EP` *(Werk)* | `DX7` | `38` | `BELLS` *(Werk)* | `DX7` |
| | `35` | `ROUND BASS` *(Werk)* | `DX7` | `39` | `FLUTE` *(Werk)* | `DX7` |
| | `36` | `MARIMBA` *(Werk)* | `DX7` | `40` | `NYLON PICK` *(Werk)* | `DX7` |

*(Hinweis: Slots `33..40` zeigen stets den aktuellen 10-Zeichen-ASCII-Namen aus Flash-Sektor `0xD8000`.)*

---

## 4. DX7-Library & `.syx`-Importer (Offline WebMIDI Studio)

Öffne `build/site/webapp/studio/index.html` in Chrome/Edge (100 % offline, 0 CDNs, USB-Verbindung zum FM-1):

1. **40-Preset Sound Wall:** Alle Presets `01..40` mit farbigen Engine-Badges direkt umschalten (`CC 20`).
2. **2 eingebettete DX7-Starter-Bänke (64 verifizierte Voices):** Direkt offline durchstöbern.
3. **Drag-&-Drop `.syx`-Importer:** Unterstützt **VMEM 32-Voice-Bänke (`4,104 B` oder raw `4,096 B`)** sowie einzelne **VCED-Patches (`163 B`, automatische VMEM-Konvertierung)**.
4. **1-Klick Live-Audition (`DX7 LIVE`):** Sendet den gewählten Patch sofort ins RAM (`SysEx 0x09`, **0 Flash-Writes!**). Im FM-1-Header erscheint das Badge **`DX7 LIVE`**.
5. **Dauerhaft speichern:** Wähle Slot `33..40` und klicke **Save to Slot** (`SysEx 0x0A`, CRC32-geschützt in Flash `0xD8000`).
6. **Export:** Alle 8 User-Slots (`33..40`) jederzeit als standardisierte `4,104-Byte`-`.syx`-Bank exportieren (`SysEx 0x0B`).

---

## 5. MIDI-CCs (`12–47`) & Isoliertes Studio-SysEx

| CC / SysEx | Funktion | Bereich / Details |
|---|---|---|
| `CC 12–15` | `COLOR` · `ALIVE` · `CLOUD` · `PUMP` | `0–127` |
| `CC 20` | Preset `01..40` | `(cc × 40) >> 7` (inkl. DX7-Slots `33..40`) |
| `CC 21–24` | `FREEZE` · `REVERSE` · `SHIMMER` · `TAPE STOP` | Flanke / Hold |
| `CC 25–31` | `BUILD` · Arp · Scene `A–D` · `SCULPT` (`ENV/RES/HALL/MOTN`) | `0–127` |
| `CC 32–35` | `HOLD` · Loop `A↔B` · `DUST` · `MUTATE` | Edge / `0–127` |
| `CC 36–38` | Groove Pattern · Level · Swing | `OFF/01..09` · `0–127` · `50–68 %` |
| `CC 39–40` | Delay (`OFF/DOT 1/8/1/4/PING`) · Auto-Sub | `0–127` / Edge |
| `CC 41–44` | Undo · Stem-Mutes · Song `1..4` · `PERF` Pad `0..7` | Edge / Bitmask |
| `CC 45–47` | `CLOUD↔TAPE` · Tape `REC/DUB/PLAY` · Tape Speed | `1× / 0.5× / 2×` |
| `F0 00 54 43 09 ... F7` | **`DX7_AUDITION`** | Live-VMEM ins RAM (0 Flash-Writes) |
| `F0 00 54 43 0A ... F7` | **`DX7_SAVE_SLOT`** | 128 B VMEM → Flash-Slot `33..40` (CRC32) |
| `F0 00 54 43 0B ... F7` | **`DX7_GET_SLOTS`** | Liest Slots `33..40` + Namen zurück |
