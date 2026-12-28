# TinyOS 2.0 — M-VAVE FM-1 × Akai MPC Benutzerhandbuch

> **Firmware:** `TinyOS 2.0` (`OP-1 Studio × Fred again.. Tiny Desk Edition`, Hardware-ID `FM-1_920`)  
> **Hardware:** M-VAVE FM-1 (optimiert als **MIDI-Slave** Sound-, Akkord- & Performance-Engine für deine **Akai MPC Sample** über 3,5-mm-TRS-MIDI & Audio)

Dieses Handbuch führt dich in **60 Sekunden** ins Jammen und beschreibt alle **7 Studio-Welten**, **8 Stereo-FX-Engines**, **Momentary Punch-In-Pads (`F3–B3`)**, **Erweiterte Harmonie (`CLOSE/DROP2/OPEN/SHELL`, `sus2`, Global Humanize)**, **20 kuratierten Tiny-Desk-Presets**, **MPC-MIDI-Sync** und die komplette **konfliktfreie CC-Tabelle (`CC 20–24` u. a.)**.

---

## Inhaltsverzeichnis

1. [Schnellstart in 60 Sekunden](#1-schnellstart-in-60-sekunden)
2. [Display, `[EXT]/[INT]`-Sync-Anzeige & LEDs](#2-display-extint-sync-anzeige--leds)
3. [Hardware-Tasten, Drehregler & Tastatur (1:1 Silkscreen)](#3-hardware-tasten-drehregler--tastatur-11-silkscreen)
4. [Die 7 Studio-Welten im Detail](#4-die-7-studio-welten-im-detail)
5. [Die 8 Echtzeit-Stereo FX-Engines (`3 · FX`)](#5-die-8-echtzeit-stereo-fx-engines-3--fx)
6. [Tape-Maschine & Momentary Punch-In-Pads (`4 · TAPE`)](#6-tape-maschine--momentary-punch-in-pads-4--tape)
7. [Harmonie, Voicing-Styles, `sus2`, Humanize & Endless Sequencer](#7-harmonie-voicing-styles-sus2-humanize--endless-sequencer)
8. [Alle 20 Tiny-Desk Signature Presets](#8-alle-20-tiny-desk-signature-presets)
9. [Akai MPC Sample Setup & konfliktfreie MIDI-CC-Tabelle](#9-akai-mpc-sample-setup--konfliktfreie-midi-cc-tabelle)
10. [Installation, Backup, Safe Mode & Troubleshooting](#10-installation-backup-safe-mode--troubleshooting)

---

## 1. Schnellstart in 60 Sekunden

1. **Einschalten & Tiny-Desk-Sound laden:**  
   Nach dem Startlogo (`TinyOS`) landest du in **`1 · SYN`** auf der minimalistischen **OP-1-`MACRO`-Bühne** (4 vertikale Makrobalken + Live-Oszilloskop). Drehe **`ALGORITHM`**, um sofort durch die **20 kuratierten Tiny-Desk-Presets** zu blättern (z. B. `Tiny Felt EP`, `Reed Rhodes`, `Tiny Marimba`, `DX Vibraphon`, `Kalimba Rain`, `Dusty Piano`).
2. **MPC Sample synchronisieren:**  
   Verbinde den **MIDI-OUT der MPC Sample** mit dem **3,5-mm-TRS-MIDI-IN des FM-1**. Stelle am FM-1 unter **`OPT` → `Options > MIDI Clock`** auf `In` und `MIDI Channel` auf **`Omni`** (optional fester Kanal `1–16`). Sobald die MPC läuft, zeigt die Kopfzeile **`92 EXT`** (statt `INT`) – Arpeggiator, Strum, Endless Sequencer, LFO und Stereo-Stutter laufen exakt zur MPC-Clock.
3. **Emotionale Akkordfolge wählen (`7 · PLAY`):**  
   Drücke **`ARP`** *(Aufdruck `PERF`)* → du landest in **`7 · PLAY`**. Drehe **`ALGORITHM`**, um nach `Keys: Chords` in die **10 Factory-Progressions** oder **8 Smart Chord-Dice Genres** (`NEO-SL · DILLA · HOUSE · JAZZ · GOSPEL · LO-FI · TINY-D · UKG`) zu wechseln. Akkord #1 erklingt sofort als Vorschau.
4. **Live-Voicing & Feel formen:**  
   - In **`7 · PLAY`** schaltet **`OPT + K1`** den **Voicing-Style** (`CLOSE · DROP2 · OPEN · SHELL`), **`OPT + K3`** regelt **Global Humanize** (Micro-Timing-Roll + Velocity-Varianz für Live-Tasten **und** eingehende MPC-Noten).  
   - In jeder anderen Welt bleibt **`OPT + K1`** wie gewohnt **Coarse-Snap** (grobe Reglerschritte).  
   - **`G#3 + A#3` (`SUS`) + `B3` (`9`)** ohne `6/m7/M7` greift direkt **`sus2` (`[0, 2, 7]`)**.
5. **Momentary Punch-In-FX (`4 · TAPE`):**  
   Wechsle mit **`SELECT`** auf **`4 · TAPE`**. Die **7 linken Tasten (`F3..B3`)** werden zu sofortigen Momentary-Performance-Pads:  
   **`1/8` · `1/16` · `BRAKE` · `HALF` · `REV` · `OCT+` · `FREEZ`** – gedrückt halten = Effekt an (inkl. Capture-on-Press Stereo-Stutter & automatischem Reverb-Boost bei `FREEZ`), loslassen = sauber zurück!

---

## 2. Display, `[EXT]/[INT]`-Sync-Anzeige & LEDs

### Display-Aufbau
- **Kopfzeile (oben):** Links **Tonart/Skala** bzw. **Engine/Preset-Name** und Status-Badges, rechts das aktuelle Tempo mit fester Sync-Anzeige:  
  - **`92 EXT`** (grün/hervorgehoben): Externe MIDI-Clock (`0xF8`) der MPC Sample ist aktiv & stabil (mit `±0,69 BPM`-Hysterese gegen Flackern).  
  - **`120 INT`**: Interne Clock läuft (automatischer, nahtloser Fallback nach 1 s ohne `0xF8` – nach einem `0xFC` Stop werden Drums/Arp/Endless **niemals** von allein neu gestartet!).  
  - Kritische Hinweise (Safe Mode, Oktave, aktiver Looper) behalten immer Vorrang vor der normalen Anzeige.
- **7-Tab-Leiste:** `1 SYN · 2 ENV · 3 FX · 4 TAPE · 5 LFO · 6 LAB · 7 PLAY`
- **Hauptbühne (Mitte):**  
  - `1 · SYN`: Minimalistische **`MACRO`**-Bühne (aktiver Akkord, Preset-Name, 4 farbcodierte vertikale Makrobalken, Pegelbalken, Live-Oszilloskop) oder die **`TAPE`**-Ansicht (`HOME` 2× tippen schaltet zwischen `MACRO` und `TAPE` um).  
  - `4 · TAPE`: 4-Track-Tape-Maschine inklusive **7-Pad-Mini-Leiste** (`1/8 · 16 · BRK · HLF · REV · OCT · FRZ`), die gedrückte `F3..B3`-Tasten live orange beleuchtet.
- **4 Farbbalken (unten):** **Blau (`K1`) · Orange (`K2`) · Weiß (`K3`) · Grün (`K4`)**.

### Hardware-LEDs & Badges
| Anzeige / LED | Bedeutung |
| :--- | :--- |
| **`EXT` / `INT`** | Externe MPC-MIDI-Clock eingerastet (`EXT`) vs. interne Clock (`INT`) |
| **`FX`** (Badge + **orange FX-LED**) | Eine Stereo-FX-Engine ist aktiv (`FX` 2× tippen für `ON / BYPASS`) |
| **`SEQ`** (Badge + **grüne PLAY-LED**) | Der **Endless Chord-Sequencer** läuft (oder `REC` bei Step-Capture) |
| **`REC`-LED (rot blinkend)** | Im `PLAY`-Tab: **Endless Step-Capture** ist scharf |
| **`H`** / **`L`** | Hold (`H`) bzw. Latch/Lock (`L`) aktiv |

---

## 3. Hardware-Tasten, Drehregler & Tastatur (1:1 Silkscreen)

### Tasten-Referenz in TinyOS 2.0

| FM-1 Taste | 1. Tap | 2. Tap (wenn schon dort) | Gedrückt halten / `OPT`-Combo |
| :--- | :--- | :--- | :--- |
| **`HOME`** | → **`1 · SYN`**-Welt | Visual umschalten (**`MACRO` ↔ `TAPE`**) | Ansichten-Menü (`Studio / Chord / Keyboard`) |
| **`ENV`** *(Aufdruck `BASS`)* | → **`2 · ENV`**-Welt | 6 ADSR-Shapes (`PLUCK…DRONE`) | Deep Bass-Layer |
| **`FX`** | → **`3 · FX`**-Welt | OP-1 FX-Engine **`ON / BYPASS`** | Deep FX-Layer |
| **`LFO`** *(Aufdruck `LATCH/LOCK`)* | → **`5 · LFO`**-Welt | Element LFO **`ON / OFF`** | Latch / Lock-Layer |
| **`ARP`** *(Aufdruck `PERF`)* | → **`7 · PLAY`**-Welt | Perform **`ON / OFF`** | Deep Perform-Layer |
| **`SEL`** *(Aufdruck `KEY`)* | **Chromatic Scale Wheel** (`L_KEY`) | Skala / freier Modus | Key-Layer |
| **`SAVE`** | **Kontext-Aktion der aktuellen Welt:**<br>• `SYN`: Sound speichern<br>• `ENV`: ADSR Shape weiterschalten<br>• `FX`: FX `ON / BYPASS`<br>• `TAPE`: **Tape Panic Clear** (setzt `HEAD`, `BRAKE`, `CRUSH`, `FREEZ` auf `0`)<br>• `LFO`: LFO `ON / OFF`<br>• `LAB`: Zustand in Scene `A–D` speichern<br>• `PLAY`: **Endless Sequencer Play / Stop** | — | — |
| **`PLAY`** | Startet/stoppt **Endless Sequencer** *(wenn Looper leer, in `PLAY` oder bei aktivem `PROG`)*; sonst 4-Track-Looper | — | — |
| **`REC`** | In `PLAY` *(bei leerem Looper)*: **Step-Capture** scharf/aus; sonst Looper-Rec | — | — |
| **`OPT`** *(Aufdruck `GLO`)* | Öffnet **Options-Menü** (`MIDI Clock`, `MIDI Channel` inkl. **`Omni`**, `USB`, `BLE`, `Dual-Core`, `Kalibrierung`) | — | **`SHIFT`-Taste für Combos:**<br>• **`OPT + PRESETS`**: Synth-Engine-Picker (in `PLAY`: 6 Grooves)<br>• **`OPT + K1`**: **In `7 · PLAY` = Voicing-Style (`CLOSE/DROP2/OPEN/SHELL`)**, **in allen anderen Welten = Coarse-Snap!**<br>• **`OPT + K3`**: In `7 · PLAY` = **Global Humanize** (`0–100 %`)<br>• **`OPT + PLAY`**: Zyklischer Weltwechsel<br>• **`OPT + HOME`**: Sculpt / Play Toggle |
| **`OCT+` / `OCT-`** | Oktav-Umschaltung *(im Step-Capture: `OCT+` = `REST`, `OCT-` = Undo)* | — | — |
| **`EDIT`** | Tiefer Synth-Parameter-Editor *(im Looper: Loop-Editor)* | — | — |

### Drehregler je nach Welt
| Welt | `SELECT` | `PRESETS` (links) | `ALGORITHM` (rechts) |
| :--- | :--- | :--- | :--- |
| **`1 · SYN`** | Welt wählen (`1–7`) | Sound-Pool der aktuellen Engine | **20 Tiny-Desk-Presets** |
| **`2 · ENV`** | Welt wählen | Sound-Pool der aktuellen Engine | **Glide / Portamento** (`0–100 %`) |
| **`3 · FX`** | Welt wählen | **8 Stereo-FX-Engines** (`+ OFF`) | **20 Tiny-Desk-Presets** |
| **`4 · TAPE`** | Welt wählen | Sound-Pool der aktuellen Engine | **BPM** (`20–300`) |
| **`5 · LFO`** | Welt wählen | Sound-Pool der aktuellen Engine | Bass-Sound-Pool |
| **`6 · LAB`** | Welt wählen | **Synth-Engine direkt wählen** (alle 7 Synths) | **BPM** (`20–300`) |
| **`7 · PLAY`** | Welt wählen | **Live Transpose** (`-12..+12`) / **`OPT+PRESETS`**: 6 Grooves | `Keys: Chords` → 10 Progressions → **8 Chord-Dice Genres** |

### Tastatur-Belegung (`F3–B3` links vs. `C4–G5` rechts)
- **In `1 · SYN`, `2 · ENV`, `3 · FX`, `5 · LFO`, `6 · LAB`, `7 · PLAY`:**  
  - **`F3–B3` (links):** Voicing / Akkordqualität (`DIM · MIN · MAJ · SUS · 6 · m7 · M7 · 9`, **`G#3+A#3 + B3` = `sus2`**).  
  - **`C4–G5` (rechts):** Stufenakkorde deiner Skala bzw. die **8 Akkorde** der aktiven Progression / Dice.
- **In `4 · TAPE`:**  
  - **`F3–B3` (links):** **7 Momentary Punch-In-FX-Pads** (siehe [Kapitel 6](#6-tape-maschine--momentary-punch-in-pads-4--tape)) – beim Loslassen sofort wieder sauber trocken!  
  - **`C4–G5` (rechts):** Frei spielbar für Akkorde & Hits während du live effektest.

---

## 4. Die 7 Studio-Welten im Detail

1. **`1 · SYN` (Macro-Bühne):** 4 farbcodierte Makros (`TONE` Blau · `MORPH` Orange · `DIRT` Weiß · `SPACE` Grün) + Aftertouch-Bloom. Bei `FM6` steuert die Hüllkurve **nur die Carrier** (Transienten von E-Pianos & Marimbas bleiben knackig!). Bei `GRAIN` fahren `TONE`/`MORPH` den Echtzeit-SVF `GQ_CUT` / `GQ_SIZE` (kein Buffer-Rerender-Stottern!), bei `QUAD` fährt `TONE` den Filter-Cutoff `QP_FREQ`.
2. **`2 · ENV` (ADSR & Glide):** `ATK · DEC · SUS · REL` mit Live-Tracer. `ENV` 2× tippen oder `SAVE` schaltet 6 Grundformen (`PLUCK · STAB · KEYS · PAD · SWELL · DRONE`). `ALGORITHM` = Glide.
3. **`3 · FX` (8 Stereo-FX-Engines):** Klickfreie Crossfades beim Engine-Wechsel und Bypass. Siehe [Kapitel 5](#5-die-8-echtzeit-stereo-fx-engines-3--fx).
4. **`4 · TAPE` (Tape & Momentary Pads):** Siehe [Kapitel 6](#6-tape-maschine--momentary-punch-in-pads-4--tape).
5. **`5 · LFO` (Audio-ISR BPM-LFO):** Läuft **direkt in der Audio-ISR** – friert niemals off-screen ein! Korrigierte Q24-Raten (`off · 8bar · 4bar · 2bar · 1bar · 1/2 · 1/4 · 1/8 · 1/16`), Formen `SINE · DRIFT · STEP · BRTH · PULS`, Ziele `TONE · MORPH · DIRT · SPACE · T+M · ALL · FX K1`.
6. **`6 · LAB` (Sound Lab & Scenes `A–D`):** 4 morphbare Szenen (`~320 ms`), Umschaltung **`MACRO` ↔ `TAPE`** (`K2`), Preset (`K3`), **`DICE` / `UNDO` / `SPARK`** (`K4`).
7. **`7 · PLAY` (Harmony & Endless Seq):** 8-Pad Chord-Strip, `VOIC` (`K1`, **`OPT+K1` = Voicing-Style**), `MODE` (`K2`), `RATE` (`K3`, **`OPT+K3` = Global Humanize**), `BASS` (`K4`).

---

## 5. Die 8 Echtzeit-Stereo FX-Engines (`3 · FX`)

Alle Engines arbeiten mit Parameter-Smoothing (kein Zipper-Noise) und klickfreiem Crossfade (`fx_xfade`). `op_tape_sat` und `op_svf_step` laufen zero-wait-state in `RAMTEXT`.

| Nr. | Engine | `K1` (Blau) | `K2` (Orange) | `K3` (Weiß) | `K4` (Grün) | Charakter |
| :--- | :--- | :--- | :--- | :--- | :--- | :--- |
| **1** | **`CWO`** | `FREQ` | `DLY` | `FDBK` | `MIX` | Frequency-Shift Comb-/Cow-Delay |
| **2** | **`NITRO`** | `CUT` | `RES` | `ENV` | `TYPE` | 2× Oversampled Acid-/Envelope-SVF |
| **3** | **`PHONE`** | `TONE` | `GLCH` | `CRSH` | `MIX` | Retro-Bandpass + Glitch/Crush |
| **4** | **`PUNCH`** | `PNCH` | `SUB` | `GLUE` | `MIX` | Transient-Punch, Sub & MPC-Glue |
| **5** | **`SPRNG`** | `TENS` | `DCAY` *(Feedback)* | `SHKE` *(Wobble)* | `MIX` | Federhall mit korrigierten `DCAY`/`SHKE`-Reglern |
| **6** | **`PHASE`** | `RATE` | `DPTH` | `FDBK` | `MIX` | Stereo-Quadrature-Phaser |
| **7** | **`FRMNT`** | `VOWL` | `SHFT` *(Shift)* | `RESO` *(Q)* | `MIX` | Vokal-Formantfilter mit echtem Shift & Q |
| **8** | **`ENSMB`** | `RATE` | `DPTH` | `SPRD` | `MIX` | Breiter 3-Phasen BBD-Chorus |

---

## 6. Tape-Maschine & Momentary Punch-In-Pads (`4 · TAPE`)

### Drehregler in `4 · TAPE`
- **`K1` (`HEAD`):** `off · 1/8 · 1/16 · 1/32 · 1/64 · PUMP · CHOP · HALF · REV · OCT+ · PHONE · SWIRL` (Stereo-Stutter nutzt `xd_buf` **Zero-Extra-RAM** im Capture-on-Press-Modus!)
- **`K2` (`BRAKE`):** Stufenloses Tape-Stop (`run` → `STOP`)
- **`K3` (`CRUSH`):** Bitcrusher / Downsampling
- **`K4` (`FREEZ`):** Sustain-/Hall-Freeze (`off` → `INF`)
- **`SAVE`:** **Tape Panic Clear** (alles sofort auf `0`)

### Die 7 Momentary Punch-In-Pads (`F3..B3` in `4 · TAPE`)
Halte eine der 7 linken Tasten gedrückt, während du mit rechts spielst oder die MPC läuft – beim Loslassen werden alle Originalwerte klickfrei wiederhergestellt:

| Taste | Anzeige | Effekt (solange gedrückt) | Besonderheit |
| :--- | :---: | :--- | :--- |
| **`F3`** | **`1/8`** | **Stereo-Stutter 1/8** | Capture-on-Press über `xd_buf` (funktioniert auch bei `SPACE/Delay = 0`!), beim Loslassen sauber entkoppelt & geleert |
| **`F#3`** | **`16`** | **Stereo-Stutter 1/16** | Wie `F3`, doppeltes Tempo, exakt `phase96`-gesynct |
| **`G3`** | **`BRK`** | **Tape-Brake Stop** | Stufenweiser Vinyl-/Band-Pitch-Drop |
| **`G#3`** | **`HLF`** | **Half-Speed (`HALF`)** | 0,5× Geschwindigkeit & -1 Oktave |
| **`A3`** | **`REV`** | **Reverse-Tape (`REV`)** | Rückwärts-Puffer (1-Pol-AA-gefiltert) |
| **`A#3`** | **`OCT`** | **Double-Speed (`OCT+`)** | 2× Geschwindigkeit & +1 Oktave |
| **`B3`** | **`FRZ`** | **Freeze / Wash** | Setzt `XP_RDECAY = 127` **und** hebt den Reverb-Send temporär auf einen musikalischen Mindestwert an (wirkt auch auf trockenen Presets!) |

---

## 7. Harmonie, Voicing-Styles, `sus2`, Humanize & Endless Sequencer

- **Voicing-Styles (`OPT + K1` in `7 · PLAY` oder `CC 78`):**
  - **`CLOSE`** (`CC 0–31`): Geschlossene Akkordlage
  - **`DROP2`** (`CC 32–63`): Zweithöchster Ton eine Oktave tiefer – klassischer Jazz-/Neo-Soul-/Tiny-Desk-Open-Sound
  - **`OPEN`** (`CC 64–95`): Weiter Spread über zwei Oktaven für intime Pads & E-Pianos
  - **`SHELL`** (`CC 96–127`): Reduziertes Terz/Sept-Voicing (viel Platz für Bass & Vocals)
- **Direktes `sus2` (`[0, 2, 7]`):** Halte **`G#3 + A#3` (`SUS`) + `B3` (`9`)** ohne `6/m7/M7` – klingt und zeigt sauber **`sus2`**.
- **Global Humanize (`OPT + K3` in `7 · PLAY` oder `CC 8`):** Wirkt **überall** (Live-Tasten, Progressions, Endless Sequencer und eingehende MPC `MIDI Keys`/`MIDI Roots`) mit leichtem Micro-Timing-Roll und natürlicher Velocity-Varianz.
- **Smart Chord-Dice (8 Genres in `7 · PLAY` → `ALGORITHM`):**  
  `NEO-SL · DILLA · HOUSE · JAZZ · GOSPEL · LO-FI · TINY-D · UKG`  
  - **`LO-FI`** wurde auf warme `maj7/m9/sus2`-Voicings optimiert.  
  - **`TINY-D`** liefert emotionale `Cmaj9 · Em11 · Fmaj9 · Am11 · Fadd9 · Csus2 · Dm9 · Gsus2`-Folgen.
- **Endless Chord-Sequencer:** Läuft jitterfrei **direkt in der Audio-ISR** (syncbar zur MPC!). Start/Stop mit **`PLAY`** (oder `SAVE` in `PLAY`); Step-Capture mit **`REC`** (bis 16 Steps, `OCT+` = `REST`, `OCT-` = Undo).

---

## 8. Alle 20 Tiny-Desk Signature Presets

Alle 20 Presets sind polyphon und exakt gegen die internen ROM-Tabellen verifiziert (`pool_entry` 1-basiert):

| # | Preset-Name | Engine | ROM-Patch | FX-Engine | Klangcharakter |
| :-: | :--- | :--- | :--- | :--- | :--- |
| 1 | **`Tiny Felt EP`** | `PROPHET` | #16 `VINTAGE WRLY` | `PUNCH` | Warmes Felt-/Wurlitzer-E-Piano |
| 2 | **`Reed Rhodes`** | `PROPHET` | #12 `REED EP` | `PHASE` | Intimes Rhodes mit zartem Phaser |
| 3 | **`Tiny Marimba`** | `FM6` | #6 `MARIMBA` | `SPRNG` | Holzige Tiny-Desk-Marimba |
| 4 | **`DX Vibraphon`** | `FM6` | #13 `DX MARIMBA` | `ENSMB` | Warm schimmerndes Vibraphon |
| 5 | **`Fred Tine EP`** | `FM6` | #1 `TINE EP` | `PUNCH` | Emotionales FM-Tine-E-Piano |
| 6 | **`Toy Celesta`** | `PROPHET` | #25 `TOY PIANO` | `SPRNG` | Zerbrechliches Toy Piano |
| 7 | **`Kalimba Rain`** | `FM6` | #20 `KALIMBA` | `CWO` | Feine gezupfte Kalimba mit Halo |
| 8 | **`Perc Wurly`** | `PROPHET` | #24 `PERC E PIANO` | `PUNCH` | Druckvolles perkussives Wurly |
| 9 | **`Dusty Piano`** | `FM6` | #25 `PIANO` | `PHONE` | Staubiges Lo-Fi-Piano |
| 10 | **`Vinyl Keys`** | `VA` | #22 `VINYL KEYS` | `PHONE` | Leicht verstimmte Vinyl-Tasten |
| 11 | **`Forever Keys`** | `PROPHET` | #2 `FOREVER KEYS` | `ENSMB` | Nostalgische analoge Keys |
| 12 | **`Quad Marimba`** | `QUAD` | #13 `MARIMBA` | `SPRNG` | Funkelnde Quad-Marimba |
| 13 | **`Quad Felt EP`** | `QUAD` | #1 `EP` | `PHASE` | Seidiges Quad-E-Piano |
| 14 | **`Tiny Harp`** | `FM6` | #19 `HARP` | `SPRNG` | Organische Finger-Harfe |
| 15 | **`Elec Piano I`** | `PROPHET` | #26 `ELEC PIANO I` | `PHASE` | Klassisches Vintage-E-Piano |
| 16 | **`Drift Cloud`** | `VA` | #24 `CLOUD PAD` | `ENSMB` | Leicht verstimmter Ambient-Pad |
| 17 | **`Soft Swell`** | `PROPHET` | #20 `SOFT SWELL` | `PHASE` | Weiches atmendes Swell-Pad |
| 18 | **`Grain Shimmr`** | `GRAIN` | #2 `SHIMMER` | `SPRNG` | Granularer Shimmer-Teppich |
| 19 | **`Glass Pad`** | `QUAD` | #6 `GLASS PAD` | `ENSMB` | Kristallines Glas-Pad |
| 20 | **`Breath Choir`** | `GRAIN` | #3 `BREATH PAD` | `CWO` | Luftige Atem-Chor-Textur |

---

## 9. Akai MPC Sample Setup & konfliktfreie MIDI-CC-Tabelle

### Empfohlenes Setup
1. **3,5-mm-TRS-MIDI:** MPC Sample MIDI-OUT → FM-1 MIDI-IN (Low-Latency `UART1`: `RXCNT=1u`, `OTCNT=18000u`).
2. **FM-1 Optionen (`OPT`):**
   - `MIDI Clock`: **`In`**
   - `MIDI Channel`: **`Omni`** *(Standard-Empfehlung für schnelles Jammen, oder Kanal `1–16`)*
3. **Velocity:** Eingehende MPC-Velocity wird **immer** exakt ausgewertet – auch dann, wenn `Key Touch = Fixed` für die internen Gummi-Tasten aktiv ist!
4. **Transport:** `0xFA` (Start mit Bar-1-Kick & Reset), `0xFB` (echtes Continue), `0xFC` (sofortiger sauberer Stopp von Drums, Arp/Pattern & Endless ohne Auto-Restart beim Clock-Fallback).

### Konfliktfreie MIDI-CC-Tabelle (MPC → FM-1)
*(Alle CCs sind coalesced mit Memory-Barrier und Block-Smoothing; Trigger-CCs reagieren auf steigende Flanken `>= 64`. **`CC 102–113` bleiben vollständig frei für den Editor-LFO!**)*

| CC | Parameter | Werte / Verhalten |
| :--- | :--- | :--- |
| **`CC 3`** | **Tiny-Desk Preset** | `0–127` (skaliert über 20 Presets) |
| **`CC 8`** | **Global Humanize** | `0–127` → `0–100 %` (Micro-Timing + Velocity) |
| **`CC 9`** | **Scene `A–D` (320 ms Morph)** | `0–31` A · `32–63` B · `64–95` C · `96–127` D |
| **`CC 12 – 15`** | **Sculpt Makros** (`TONE · MORPH · DIRT · SPACE`) | `0–127` (geglättet, kein `DIRT 20→21 %`-Klick) |
| **`CC 20`** | **FX-Engine wählen** | `0–127` (`OFF`, `CWO`, `NITRO`, `PHONE`, `PUNCH`, `SPRNG`, `PHASE`, `FRMNT`, `ENSMB`) |
| **`CC 21 – 24`** | **FX-Engine Knobs `K1–K4`** | `0–127` (geglättet, klickfreies Crossfade) |
| **`CC 78`** | **Voicing-Style** | `0–31` `CLOSE` · `32–63` `DROP2` · `64–95` `OPEN` · `96–127` `SHELL` |
| **`CC 95`** | **Endless Sequencer Play/Stop** *(Trigger)* | Steigende Flanke `>= 64` |
| **`CC 96`** | **Smart Chord-Dice nächstes Genre** *(Trigger)* | Steigende Flanke `>= 64` |
| **`CC 97`** | **FX-Engine On / Bypass** *(Trigger)* | Steigende Flanke `>= 64` |
| **`CC 114`** | **Tape `HEAD` Effekt** | `0–127` (`off` … `SWIRL`) |
| **`CC 115 – 117`** | **Tape `BRAKE` · `CRUSH` · `FREEZ`** | `0–127` |
| **`CC 118`** | **`SPARK` Variation** *(Trigger)* | Steigende Flanke `>= 64` |
| **`CC 119`** | **`DICE` Engine/Patch-Roulette** *(Trigger)* | Steigende Flanke `>= 64` |

---

## 10. Installation, Backup, Safe Mode & Troubleshooting

### Firmware flashen (`tinyos-2.0.fwsc`)
1. **Lokalen Web-Installer starten** (Google Chrome oder Microsoft Edge):
   - Datei **`build/milestones/M5_tinyos-2.0.fwsc`** (Dual-Core, Standard) oder **`build/milestones/M5_tinyos-2.0-1core.fwsc`** (Single-Core-Fallback).
   - Oder über den lokalen Web-Installer (`build/site/webapp/installer/`) bzw. per CLI:
     ```powershell
     python tools/fm1_install.py build/milestones/M5_tinyos-2.0.fwsc
     ```
2. **USB- & Bluetooth-Name:** Nach dem Update meldet sich der FM-1 als **`TinyOS FM-1`** (Audio-In: **`TinyOS In`**, Bluetooth-MIDI: **`TinyOS XXXX`**).
3. **Browser-Cache-Warnung (`SHA-256 does not match`):** **`Strg + Shift + R`** drücken (Hard-Reload) oder die Installer-Seite in einem Inkognito-Tab öffnen.
4. **Update-Modus:** `OCT-` beim Einschalten gedrückt halten (3× kurzes Blinken, schwarzer Bildschirm) oder im laufenden Betrieb `OCT- + OCT+ + HOME` 5 Sekunden halten.
5. **Safe Mode:** Bei zweifachem Crash innerhalb von 30 s nach dem Boot startet TinyOS automatisch im Safe Mode (gelber Bildschirm, Daten bleiben unangetastet).

### Schnelle FAQ
| Problem | Lösung |
| :--- | :--- |
| **Stutter (`F3`/`F#3`) oder `FREEZ` (`B3`) in `4 · TAPE` ist nicht hörbar.** | Prüfe, ob du wirklich im **`4 · TAPE`**-Tab bist (die 7-Pad-Leiste `1/8 · 16 · BRK · HLF · REV · OCT · FRZ` muss unten sichtbar sein). Beide funktionieren auch auf trockenen Patches (`SPACE = 0`). |
| **Die Kopfzeile zeigt `INT` statt `EXT`.** | Prüfe das 3,5-mm-TRS-MIDI-Kabel (MPC MIDI-OUT → FM-1 MIDI-IN), `OPT > MIDI Clock = In` und ob die MPC aktiv MIDI-Clock (`0xF8`) sendet. |
| **Nach `OPT + K1` ändert sich nicht das Voicing.** | `OPT + K1` schaltet den Voicing-Style (`CLOSE/DROP2/OPEN/SHELL`) **nur in `7 · PLAY`**; in allen anderen Welten bleibt es Coarse-Snap. |
| **Klang ist extrem verzerrt, gestoppt oder eingefroren.** | In **`4 · TAPE`** die Taste **`SAVE`** drücken (*Tape Panic Clear*). |
