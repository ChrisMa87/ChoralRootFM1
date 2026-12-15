# ChoralRoot 0.46-OP1 — OP-1 Studio OS × Akai MPC Handbuch

Deine Custom-Firmware für den **M-VAVE FM-1** (`ChoralRoot 0.46-OP1`, Identity `FM-1_920`).  
**Kein Menü-Tauchen, keine 10 versteckten Shift-Kombos mehr:** Beim Einschalten landet dein FM-1 **direkt im 5-Welten OP-1 Studio OS** — ein einziger Dreh am großen **`SELECT`**-Regler schaltet live zwischen allen 5 kreativen OP-1-Welten um!

---

## 1. Das neue 5-Welten OP-1 Studio OS (1 Dreh an `SELECT`!)

Oben auf dem 240×240 IPS-Display siehst du permanent die **5 leuchtenden OP-1 Tabs (`SYN · TAPE · LFO · LAB · PLAY`)**, rechts daneben das **Dual-Stereo 8-LED VU-Meter** und unten die **4 farbcodierten OP-1 Regler (`BLAU · ORANGE · WEISS · GRÜN`)**.

| Welt (`SELECT`) | Eigene OP-1 Bühne | KNOB 1 (Blau) | KNOB 2 (Orange) | KNOB 3 (Weiß) | KNOB 4 (Grün) |
| :--- | :--- | :--- | :--- | :--- | :--- |
| **`1 · SYN`** | Dein gewähltes OP-1 Visual Toy (`TAPE..NITRO`) + Scene-LEDs `A–D` | **`TONE`** *(Filter / Brightness aller 7 Engines)* | **`MORPH`** *(Charakter aller 7 Engines inkl. CZ-1!)* | **`DIRT`** *(Stereo Tape Wow & Flutter + Sat + Vinyl)* | **`SPACE`** *(Chorus + Echo + Reverb + Stereo-Widener)* |
| **`2 · TAPE`** | **OP-1 4-Track Tape Machine** *(Spulen bremsen, laufen rückwärts in `REV`, halb in `HALF`, doppelt in `OCT+`!)* | **`HEAD`**: `off`, `1/8..1/64`, `PUMP`, `CHOP`, **`HALF`** *(-1 Oct)*, **`REV`** *(Rückwärts)*, **`OCT+`** *(+1 Oct Shimmer)* | **`BRAKE`** *(Echter Vinyl-/Tape-Stop `run → STOP`)* | **`CRUSH`** *(SP-1200 / OP-1 Bit- & SR-Crusher)* | **`FREEZ`** *(Ambient Reverb Cloud → `INF`)* |
| **`3 · LFO`** | **OP-1 Element LFO Oszilloskop** *(Live-Wellenform + gleitender Playhead + Ziel-Badge)* | **`RATE`** *(BPM-Sync `off · 8bar .. 1/16`)* | **`DEPTH`** *(`0..100 %`)* | **`SHAPE`** *(`SINE · DRIFT · STEP · BRTH · PULS`)* | **`DEST`** *(`TONE · MORPH · DIRT · SPACE · T+M · ALL`)* |
| **`4 · LAB`** | **OP-1 Sound Lab Matrix** *(4 leuchtende Scene-Pads `A–D`, Toy- & Vibe-Cards, 🎲 Dice-Bar)* | **`SCENE`** *(Smooth 300ms Morph `A ↔ B ↔ C ↔ D`!)* | **`TOY`** *(Direkt durch alle 8 Visual Toys!)* | **`VIBE`** *(Direkt durch alle 10 MPC Vibes!)* | **`DICE`** *(Rechts = 🎲 Roulette, Links = ✨ Reset!)* |
| **`5 · PLAY`** | Dein gewähltes OP-1 Visual Toy live zu Akkorden & Arpeggios | **`VOIC`** *(Voicing `-12..+12`)* | **`BASS`** *(Bass-Register)* | **`PERF`** *(Strum / Arp / Pattern)* | **`FX`** *(Master FX Send)* |

> **Automatische Flash-Speicherung:** Dein aktives OP-1 Toy, Sculpt-Vibe, Motion-LFO, Crush/Freeze und Scene-Slot werden sauber im ChoralRoot-Session-Block gespeichert — nach Aus- & Einschalten startet dein FM-1 genau dort wieder!

---

## 2. Alle ChoralRoot-Tasten & Power-User-Shortcuts
Alle vertrauten ChoralRoot-Funktionen bleiben 100 % direkt erreichbar:
- **`PRESETS`**: Nächster Sound (`OPT + PRESETS`: Synth-Engine wechseln — alle 7 Engines: VA, Prophet-5, FM TONE, GRAIN, FM6, WHEEL, CZ-1)
- **`ALGORITHM`**: Bass-Sound · **`BASS`**: Bass an/aus · **`ARP`**: Strum/Arpeggio an/aus · **`LFO`**: Chord-Lock · **`REC` / `PLAY`**: Chord-Looper · **`SEQ`**: 6 Drum-Kits · **`EDIT`**: Deep Sound Editor · **`HOME`**: Wechsel zu klassischen ChoralRoot-Ansichten (`Chord`, `Keyboard`, `Notes`, `Scope`) und zurück
- **`OPT + SELECT`**: Internes BPM verstellen (wenn kein MPC MIDI-Clock anliegt)
- **`OPT + OCT-`** *(im OP-1 Studio)*: Aktuellen Sound + Tape-FX + LFO + Toy in den aktiven **Scene-Slot `A–D`** speichern
- **`OPT + OCT+`** *(im OP-1 Studio)*: Weich (300 ms Morph) zur nächsten Scene `A → B → C → D` wechseln
- **`OPT + HOME`**: 1-Klick Sculpt-Knobs auch auf dem klassischen Chord-Screen aktivieren

---

## 3. Bidirektionale Akai MPC Integration (MIDI CC + `.progression` + `.xpm`)
Aktiviere am FM-1 unter *Options > MIDI CC* **`In`** oder **`In + Out`**:

| MIDI CC (Chord-Kanal) | FM-1 OP-1 Funktion |
| :--- | :--- |
| **CC 9** | **🎬 Scene A–D (300ms Smooth Morph)**: `0–31` A · `32–63` B · `64–95` C · `96–127` D |
| **CC 12 – 15** | **`TONE` · `MORPH` · `DIRT` · `SPACE`** *(MPC Q-Links 1–4!)* |
| **CC 114** | **`HEAD`**: `off · 1/8..1/64 · PUMP · CHOP · HALF · REV · OCT+` |
| **CC 115 – 117** | **`BRAKE` · `CRUSH` · `FREEZ`** |
| **CC 118 / 119** *(≥ 64)* | **⚡ SPARK** / **🎲 DICE Roulette** |

### Mitgelieferte Akai MPC Extras im Ordner `mpc_packs/` & `op1_preview.html`
- **4 native Akai MPC `.progression`-Dateien** in `mpc_packs/` (identisch zu Slots 7–10 auf dem FM-1: `Lo-Fi Tape`, `Dilla Soul`, `Deep House`, `Ambient Cin`) — einfach auf die MPC SD-Karte in `/MPC Documents/Progressions/` kopieren!
- **`op1_preview.html`**: 1:1 Desktop-Controller per **Web MIDI IN/OUT (`📡 SEND TO FM-1`)** + **1-Klick `📦 MPC KIT (.WAV+.XPM)` Exporter** (erstellt direkt ein vorgeslicetes 8-Pad Akai-MPC-Programm!).

---

## 4. Direkt flashen (lokaler Web-Installer)
```powershell
cd c:\Users\chris\Documents\Antigravity
.\venv\Scripts\python.exe -m http.server 8000 --directory ChoralRootFM1\build\site
```
Dann in **Chrome / Edge** `http://localhost:8000/webapp/installer/` öffnen, Backup sichern und **`0.46-op1`** installieren!
