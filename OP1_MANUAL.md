# ChoralRoot 0.46-OP1 ULTIMATE — Quick-Reference & MPC Studio Guide

Deine Custom-Firmware für den **M-VAVE FM-1** (Version `ChoralRoot 0.46-OP1`, Identity `FM-1_920`).

---

## 1. Alle OP-1 Shortcuts (100 % konfliktfrei mit ChoralRoot)

| Tastenkombination | Funktion |
| :--- | :--- |
| **`OPT + EDIT`** *(auf jedem Homescreen)* | **1-Klick** direkt in / aus dem **OP-1 Playground** |
| **`OPT + HOME`** *(auf jedem Homescreen)* | **1-Klick** Wechsel zwischen **`SCULPT`** und **`PLAY`** auf den 4 Knobs (auch auf dem Chord-Screen inkl. 4-Farben-Leiste unten!) |
| **`OPT + PLAY`** | Schaltet die 3 Playground-Knob-Bänke durch: **`SCULPT`** → **`PUNCH-IN FX`** → **`MOTION LFO`** |
| **`OPT + FX`** *(im Playground)* | Wechselt alle **8 OP-1 Visual Toys**: `TAPE` → `ORBIT` → `WAVE` → `COW` → `PRISM` → `SKIER` → `DNA` → `NITRO` |
| **`OPT + ARP`** *(Playground / Sculpt)* | **⚡ SPARK / MUTATE**: 10 kuratierte OP-1 × MPC Sample-Vibes mit musikalischer Variation |
| **`OPT + KEY (SEL)`** *(Playground / Sculpt)* | **🎲 DICE Roulette**: Zufällige Synth-Engine + Preset + frischer OP-1 Vibe in 1 Klick! |
| **`OPT + OCT-`** *(im Playground)* | **💾 Scene Save**: Speichert aktuellen Sculpt + Punch-In + Motion LFO + Toy in den aktiven Scene-Slot **`A–D`** |
| **`OPT + OCT+`** *(im Playground)* | **🎬 Scene Recall**: Springt direkt zur nächsten OP-1 Scene **`A → B → C → D`** (4 fertige Verse/Chorus/Glitch/Cloud-Szenen ab Boot!) |
| **`OPT + BASS`** *(Playground / Sculpt)* | **✨ Clean Reset**: Schaltet Punch-In FX & Motion LFO aus & setzt Sculpt sauber zurück (perfekt für den Drop!) |

---

## 2. Die 3 farbcodierten Playground Knob-Bänke

### Bank 1: **SCULPT** (`TONE · MORPH · DIRT · SPACE`)
- **KNOB 1 (Blau) `TONE`**: Engine-spezifischer Filter / Brightness + sanfter Master-Lo-Fi-Rolloff
- **KNOB 2 (Orange) `MORPH`**: Engine-Charakter (Detune, FM-Feedback, Grain-Morph A↔B, PWM, Rotary)
- **KNOB 3 (Weiß) `DIRT`**: Kontinuierlicher **Tape Wow & Flutter**, warme analoge **Tape-Sättigung**, Drive, Lo-Fi-Grit & **Vinyl-Dust-Knistern**
- **KNOB 4 (Grün) `SPACE`**: Ein-Knopf-Raum (Stereo-Chorus + Tape-Echo + Reverb + **dynamischer Mid/Side-Stereo-Widener**)

### Bank 2: **PUNCH-IN FX** (`STUT · BRAKE · CRUSH · FREEZ`)
- **KNOB 1 (Blau) `STUT`**: `off` · `1/8` · `1/16` · `1/32` · `1/64` Beat-Repeat · **`PUMP`** (BPM-gesynctes MPC-Sidechain-Pumpen!) · **`CHOP`** (1/16 OP-1 Gate-Chopper!)
- **KNOB 2 (Orange) `BRAKE`**: Echter **Tape-Stop / Vinyl-Motor-Brake** (`run` → `STOP`) — bremst Pitch, Sound und Display-Animationen synchron ab!
- **KNOB 3 (Weiß) `CRUSH`**: SP-1200 / OP-1 Sample-Rate- & Bit-Crusher + Vinyl-Knistern
- **KNOB 4 (Grün) `FREEZ`**: Schaltet den Reverb bis **`INF`** (endloser Ambient-Cloud-Freeze!)

### Bank 3: **MOTION LFO** (`RATE · DEPTH · SHAPE · DEST`)
Der lebende **OP-1 Element-LFO**, der gehaltene/gelatchte Akkorde beim Sampeln in die MPC von selbst atmen, driften und morphen lässt:
- **KNOB 1 (Blau) `RATE`**: `off`, `8bar`, `4bar`, `2bar`, `1bar`, `1/2`, `1/4`, `1/8`, `1/16` (BPM-gesynct!)
- **KNOB 2 (Orange) `DEPTH`**: Modulationstiefe `0..100 %`
- **KNOB 3 (Weiß) `SHAPE`**: `SINE`, **`DRIFT`** *(organischer Boards-of-Canada Random Walk!)*, `STEP` *(Sample & Hold)*, `BRTH` *(Swell)*, `PULS`
- **KNOB 4 (Grün) `DEST`**: `TONE`, `MORPH`, `DIRT`, `SPACE`, `T+M`, `ALL`

---

## 3. Bidirektionale MPC Q-Link MIDI-CC-Steuerung
Unter *Options > MIDI CC* (`In` oder `In + Out`) lässt sich dein FM-1 direkt über die **MPC Q-Links** und die **MPC-Automation** steuern (und zeichnet FM-1-Reglerbewegungen in deiner MPC-Sequenz auf!):

| MIDI CC (Chord-Kanal) | FM-1 OP-1 Funktion |
| :--- | :--- |
| **CC 9** | **🎬 OP-1 Scene A–D** (`0–31` = A, `32–63` = B, `64–95` = C, `96–127` = D — automatisierbar in der MPC!) |
| **CC 12** | `TONE` (0..100 %) |
| **CC 13** | `MORPH` (0..100 %) |
| **CC 14** | `DIRT` (Tape Flutter + Sat + Vinyl) |
| **CC 15** | `SPACE` (Stereo + Echo + Reverb) |
| **CC 114** | `STUT` (`off` .. `1/64` .. `PUMP` .. `CHOP`) |
| **CC 115** | `BRAKE` (Tape-Stop-Automation direkt aus der MPC!) |
| **CC 116** | `CRUSH` (Bit- & Sample-Rate-Crush) |
| **CC 117** | `FREEZ` (Reverb Cloud Freeze → `INF`) |
| **CC 118** *(Wert ≥ 64)* | **⚡ SPARK** auslösen |
| **CC 119** *(Wert ≥ 64)* | **🎲 DICE** (Engine+Preset+Vibe Roulette) auslösen |

---

## 4. 4 neue MPC Factory-Akkord-Progressionen (`KEY > Keyboard: Prog`)
Zusätzlich zu den 6 Original-Progressionen sind jetzt 4 neue MPC-Sample-Packs direkt an Bord (Slots 7–10 in `cr_prog.c`):
- **7. `Lo-Fi Tape`** — Jazz-Hop 9th & 11th Voicings
- **8. `Dilla Soul`** — Fette Neo-Soul / J-Dilla Akkorde
- **9. `Deep House`** — Klassische Minor-9th/11th Stabs
- **10. `Ambient Cin`** — Breite schwebende sus2 / add9 Cinema-Pads

---

## 5. Fertige Firmware direkt flashen (lokaler Web-Installer)
Die verifizierten `.fwsc`-Pakete liegen bereits fertig in `build/release-0.46-op1/`:
- **`choralroot-0.46-op1.fwsc`** *(Dual-Core — Standard, empfohlen)*
- **`choralroot-0.46-op1-1core.fwsc`** *(Single-Core — Fallback)*

Lokalen Web-Installer starten (PowerShell):
```powershell
.\venv\Scripts\python.exe -m http.server 8000 --directory ChoralRootFM1\build\site
```
Dann in **Chrome oder Edge** `http://localhost:8000/webapp/installer/` öffnen, FM-1 per USB-C anschließen, zuerst ein **Backup** speichern und **Install** klicken! *(Boot-Stub `baee55ed` bleibt 100 % unverändert, SAFE MODE & Rückweg zur Original-Firmware bleiben vollständig erhalten.)*
