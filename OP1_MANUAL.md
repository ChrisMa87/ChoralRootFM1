# TinyOS 2.1.1 — Studio Cockpit Benutzerhandbuch (MPC Sample Master + FM-1)

> **Firmware:** `TinyOS 2.1.1` (`Warm-Studio Cockpit`, Hardware-ID `FM-1_920`)  
> **Workflow:** **Akai MPC Sample** als MIDI-Master (3,5-mm-TRS-MIDI & Audio) + **M-VAVE FM-1** als emotionales Tiny-Desk-/Lo-Fi-Live-Instrument.  
> **Audio/DSP/MIDI-Basis:** 100 % unveränderte `M1–M5`-Engine (`cr_mclk_t`, Low-Lat `UART1`, `RAMTEXT`-DSP, 20 verifizierte Tiny-Desk-Presets, konfliktfreie `CC 20–24`-Tabelle).

---

## 1. Das 3-Zonen „Warm-Studio Cockpit“ (240×240 RGB565)

- **Farbpalette:** Tiefes Anthrazit (`#0F1013`), Karten (`#1A1C22`), Trennlinien (`#2B2E38`), Papierweiß (`#F3EDE2`), warmes Grau (`#8D8A84`). Hardware-gematchte Encoder-Akzente: **`K1` Sky Blue (`#4EA8DE`) · `K2` Warm Amber (`#F48C06`) · `K3` Warm Cream (`#E9E4DA`) · `K4` Soft Mint (`#52B788`)**, aktive Tape-Pads in **Coral (`#E76F51`)**, `[EXT]`-Sync-Lock in **Grün (`#43AA8B`)**.
- **Zone 1 — Header (`y = 0..26`):** Farbiger Deck-Badge (`JAM`, `FEEL`, `FX`, `TAPE`, `ENV`, `LFO`, `DICE`) + Preset-Name + Clock-Pille (`92 EXT` / `120 INT`) inklusive **Beat-Indikator-Punkt** (leuchtet zur Viertelnote aus `cr_mclk_t`). Kritische Hinweise (`SAFE`, `REC`, `±o`) behalten Vorrang.
- **Zone 2 — Mittelbühne (`y = 30..168`):** Großer, ruhiger, aus Armlänge ablesbarer Fokus pro Deck (inkl. **dauerhaftem Modus-/Transpose-Badge** und **1:1 27-Tasten-`F3..G5`-Live-Klaviatur** in `JAM` sowie **7-Pad-Performance-HUD** in `TAPE`).
- **Zone 3 — Fixiertes 4-Knob-Dock (`y = 172..238`):** 4 gleich breite Kacheln passend zu `K1..K4` mit farbiger Top-Bar, Label, Wert, Fortschrittsleiste und **600-ms-Fokusrahmen** am zuletzt gedrehten Encoder.

---

## 2. 1-Tap-Bedienkarte (alle 7 Decks ohne Menü-Tauchen)

| Taste | Deck | `K1` (Blau) | `K2` (Orange) | `K3` (Weiß) | `K4` (Grün) | `PRESETS` | `ALGORITHM` |
| :--- | :---: | :--- | :--- | :--- | :--- | :--- | :--- |
| **`HOME`** | **`JAM`** *(Boot)* | `TONE` | `MORPH` | `DIRT` | `SPACE` | 20 Presets | **Voicing** (`CLOSE/DROP2/OPEN/SHELL`) |
| **`ARP`** | **`FEEL`** | **Voicing** *(`OPT`: Inv)* | **Strum** *(`OPT`: Mode)* | **Humanize** (`0–100 %`) | **Groove** (`WHOLE..FLOW`) | 20 Presets *(`OPT`: Transpose)* | Progressions / Dice |
| **`SEQ`** | **`TAPE`** *(1-Tap!)* | `HEAD` | `BRAKE` | `CRUSH` | `FREEZ` | 20 Presets | BPM (`20–300`) |
| **`FX`** | **`FX`** *(2×: ON/BYP)* | `FX K1` | `FX K2` | `FX K3` | `FX K4` | 20 Presets | **FX-Engine** (`CWO..ENSMB`) |
| **`ENV`** | **`ENV`** *(2×: Shape)* | `ATK` | `DEC` | `SUS` | `REL` | 20 Presets | Glide (`0–100 %`) |
| **`LFO`** | **`LFO`** *(2×: ON/OFF)* | `RATE` | `DEPTH` | `SHAPE` | `DEST` | 20 Presets | Voicing-Style |
| **`SCL`** | **`DICE`** *(2×: EXIT/KEY)* | **Mode** (`CHORDS/FULL/KEY/PROG`, *`OPT`: Voicing*) | **Key** *(`OPT`: Scale)* | **Genre** (`TINY-D`, `LO-FI` …) | **Roll / Spark / Undo** | Scale-Typ | Progressions / Dice |

- **`SELECT`:** Auf jedem Screen direkt **Scene `A / B / C / D` Smooth-Morph** (`~320 ms`).
- **`OPT + SELECT`:** Zyklisch durch alle 7 Decks blättern.
- **`OPT + ALGORITHM`:** Rohe Synth-Engine umschalten (alle 7 Synths).
- **`OPT + K1..K4`:** Grobe Reglerschritte (*Coarse-Snap*) bzw. die oben markierten Zweitfunktionen.
- **`SEQ`-LED:** Leuchtet dauerhaft, solange `TAPE` aktiv ist (`OPT + PLAY` bleibt als Zweit-Shortcut erhalten).
- **`SCL`-LED:** Leuchtet dauerhaft, solange `DICE` aktiv ist.
- **Halten von `GLO/OPT` oder `EDIT` / `SCL` / `SEQ` / `FX` / `ENV` / `ARP`:** Öffnet weiterhin alle tiefen System-, MIDI-, Calib- und Engine-Layer!

---

## 3. Die 7 Decks im Überblick

1. **`JAM` (Default-Screen):** Permanentes **Keyboard-Modus-Badge** (`CHORDS` · `FULL` · `<Key Scale>` · `P:<Prog>`) plus gelbes **Transpose-Badge** (bei `Transpose != 0`), große Live-Akkord-Anzeige (bleibt nach Loslassen ruhig stehen), Engine-Label darunter und **1:1 27-Tasten-`F3..G5`-Live-Klaviatur**: echte Grundton-Oktaven (`root_pc`) leuchten in **Warm Amber**, Voicing-Töne in **Sky Blue**; in `CHORDS`/`KEY`/`PROG` ist die linke `F3..B3`-Modifier-Zone optisch abgesetzt, in **`FULL`** sind alle 27 Tasten frei. Scene-Pips `A–D`, FX-Punkt & Voicing-Pille bleiben dauerhaft sichtbar.
2. **`FEEL`:** 3 klare Grafikkarten für **Voicing-Spread**, **Strum-Fächer** und **Global-Humanize-Streuung** + 8-Step-Endless-Leiste. **`PLAY`** startet/stoppt den MPC-gesyncten Endless Sequencer und stellt beim Stoppen den vorherigen Keyboard-Modus sauber wieder her (kein Hängenbleiben in `PROG`). **`OPT + PRESETS`** transponiert live; **`PRESETS`** allein wählt die 20 Presets.
3. **`TAPE` (Performance-Deck über `SEQ`):** Großes, kontrastreiches **7-Pad-Performance-HUD** exakt für die linken Gummi-Tasten **`F3..B3`**:  
   - Reihe 1: `F3` **`1/8`** · `F#3` **`1/16`** · `G3` **`BRK`** · `G#3` **`HLF`**  
   - Reihe 2: `A3` **`REV`** · `A#3` **`OCT`** · `B3` **`FRZ`** *(inkl. temporärem Reverb-Send-Boost & Restore)*  
   Gehaltene Pads leuchten vollflächig in **Coral (`#E76F51`)**. `SAVE` = **Tape Panic Clear**.
4. **`FX`:** Großer aktiver Engine-Name (`OFF / CWO / NITRO / PHONE / PUNCH / SPRNG / PHASE / FRMNT / ENSMB`), `ON`/`BYP`-Badge, 8 Engine-Indikatoren und einheitliche Live-Modulationskurve + Meter.
5. **`ENV` / `LFO`:** Ruhige Warm-Studio-Karten mit klarer ADSR-Kurve inkl. Tracer bzw. Beat-gesyncter LFO-Welle.
6. **`DICE`:** Zwei große Karten für **aktiven Keyboard-Modus (`CHORDS/FULL/KEY/PROG`)** sowie **Genre** (`NEO-SL · DILLA · HOUSE · JAZZ · GOSPEL · LO-FI · TINY-D · UKG`) + Scene-`A–D`-Leiste. **`K1`** wechselt direkt den Modus, **`2× SCL`** verlässt `PROG`/`FULL` sofort zurück auf `CHORDS` bzw. schaltet zwischen `CHORDS` und `KEY`.

---

## 4. MPC Sample MIDI-CC-Referenz (unverändert)

| CC | Funktion | Werte / Verhalten |
| :--- | :--- | :--- |
| **`CC 3`** | Tiny-Desk Preset wählen | `0–127` (20 Presets) |
| **`CC 8`** | Global Humanize | `0–127` → `0–100 %` |
| **`CC 9`** | Scene `A–D` (320 ms Morph) | `0–31` A · `32–63` B · `64–95` C · `96–127` D |
| **`CC 12 – 15`** | `TONE · MORPH · DIRT · SPACE` | `0–127` |
| **`CC 20`** | FX-Engine wählen | `0–127` (`OFF..ENSMB`) |
| **`CC 21 – 24`** | FX-Engine Knobs `K1–K4` | `0–127` |
| **`CC 78`** | Voicing-Style | `0–31` `CLOSE` · `32–63` `DROP2` · `64–95` `OPEN` · `96–127` `SHELL` |
| **`CC 95 / 96 / 97`** | Endless Play/Stop · Dice Next Genre · FX Toggle | Steigende Flanke `>= 64` |
| **`CC 114 – 117`** | Tape `HEAD · BRAKE · CRUSH · FREEZ` | `0–127` |
| **`CC 118 / 119`** | `SPARK` · `DICE` Roulette | Steigende Flanke `>= 64` |

*(`CC 102–113` bleiben frei für den Editor-LFO. **`G#3+A#3 + B3`** greift direkt **`sus2`**.)*

---

## 5. Die 20 Tiny-Desk Presets (unverändert)

`1 Tiny Felt EP` · `2 Reed Rhodes` · `3 Tiny Marimba` · `4 DX Vibraphon` · `5 Fred Tine EP` · `6 Toy Celesta` · `7 Kalimba Rain` · `8 Perc Wurly` · `9 Dusty Piano` · `10 Vinyl Keys` · `11 Forever Keys` · `12 Quad Marimba` · `13 Quad Felt EP` · `14 Tiny Harp` · `15 Elec Piano I` · `16 Drift Cloud` · `17 Soft Swell` · `18 Grain Shimmr` · `19 Glass Pad` · `20 Breath Choir`.

---

## 6. Installation (`TinyOS 2.1.1`)

1. **PowerShell:**
   ```powershell
   cd c:\Users\chris\Documents\Antigravity
   .\venv\Scripts\python.exe -m http.server 8000 --directory ChoralRootFM1\build\site
   ```
2. **Chrome / Edge:** `http://localhost:8000/webapp/installer/` öffnen (`Strg + Shift + R` bei Cache-Warnung) und **„Install TinyOS 2.1.1“** klicken.
3. **Oder direkt per CLI:**
   ```powershell
   .\venv\Scripts\python.exe ChoralRootFM1\tools\fm1_install.py ChoralRootFM1\build\milestones\TinyOS_2.1.1.fwsc
   ```
4. **Update-Modus (Notfall):** `OCT-` beim Einschalten gedrückt halten (3× Blinken, schwarzer Bildschirm).
