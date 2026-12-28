# TinyOS 2.0 („Fred again.. Tiny Desk meets OP-1“) — Abschluss- & Build-Report

> **Arbeits-Branch:** `feat/tinydesk-op1-v2` (ab `a99a817`; `op1-studio` blieb **100 % unberührt**)  
> **Finaler Status:** **ALLE Meilensteine `M1a → M1b → M2 → M3 → M4a → M4 → M5` PASS (Dual-Core & Single-Core GREEN)**  
> **Finale Flash-Datei (Dual-Core):** `build/milestones/M5_tinyos-2.0.fwsc` (`TinyOS 2.0`, Hardware-ID `FM-1_920`, signiert & attestiert via GitHub Actions Run `52260966499`)

---

## 1. Meilenstein- & Commit-Log (`M1a` – `M5`)

| Meilenstein | Status | Commit | CI Run ID | Gesicherte Artefakte (`build/milestones/`) | Dual-Core `.fwsc` SHA-256 | 1-Core `.fwsc` SHA-256 |
| :--- | :---: | :---: | :---: | :--- | :--- | :--- |
| **Start (`a99a817`)** | BASE | `a99a817` | — | *(Branch `op1-studio`, unberührt)* | — | — |
| **M1a** — XIP-Reclaim | **PASS** | `96da4ee` | `52083004405` | `M1a_*` | `4e11ada4...` | `f6787d52...` |
| **M1b** — Low-Lat TRS UART, `cr_mclk_t`, ISR Endless/LFO, Omni/Vel & CC 20–24 | **PASS** | `abe837c` | `52083711535` | `M1b_*` | `92644263...` | `42f9ded4...` |
| **M2** — Warmth/Lo-Fi-DSP, Smoothing, Click-Free FX, Macro-Fixes, 1-Pol-AA & RAMTEXT | **PASS** | `754b065` | `52254610286` | `M2_*` + `M2_SHA256SUMS` | `e0934d9afd8f0f689d62847e05de085645aa06b03fb1420dfc7556e56cd9eb12` | `01d7b22b2a956e1d8d6ae39ab5d357c98343b7e2b5aca0085f0e45f0705d3c83` |
| **M3** — Tiny-Desk Harmony (`CLOSE/DROP2/OPEN/SHELL`, `sus2`, Global Humanize + Strum) & `cr_tx` | **PASS** | `ee481c1` | `52255775047` | `M3_*` + `M3_SHA256SUMS` | `c90d32bc95e6bffd8c46dde5a3dc6cb30bc5671bb491325bab71e3e2ac4639de` | `1046cea0a05edd23ab4a315cee44a70b9b49d8e4015fc4da0ee300c0e3c2be39` |
| **M4a** — Visual-Toy XIP-Reclaim (7 Toys → `MACRO` + `TAPE`) | **PASS** | `93065a4` | `52259340211` | `M4a_*` + `M4a_SHA256SUMS` | `2e5f0517227fd584f8208f8e655fa9ab08566d6a10982bf086180b8317f1136a` | `4df223d979c11678b33e7003469fe2617dd9cc2ba1e8d2fa3a6c05c0bbf74f0c` |
| **M4** — Zero-RAM Stereo-Stutter (`xd_buf`), `F3..B3` Punch-In-Pads, Button-Fixes & `EXT/INT`-Header | **PASS** | `7d16cce` | `52260155365` | `M4_*` + `M4_SHA256SUMS` | `d18df75c6983789180fb87f7c2f0570f2611384a981eee3a9645279fd545bdbf` | `02cee56a38906f4782a87ce2f808446e2f89d72f906d493abc8445d1cc978d75` |
| **M5** — **TinyOS 2.0**: 20 Tiny-Desk-Presets, `TINY-D`/`LO-FI`-Dice, vollständiges Rebrand & Handbuch | **PASS** ★ | `bc68fb1` *(amended)* | `52260966499` | `M5_tinyos-2.0.fwsc`<br>`M5_tinyos-2.0-app.bin`<br>`M5_tinyos-2.0-1core.fwsc`<br>`M5_tinyos-2.0-1core-app.bin`<br>`M5_SHA256SUMS` | `b1835da03ef301b3a1c0389aaad79a64bb93b16800a4de7b4d017ad15e80e63f` | `8a6aaa2a8e26fbb2b073292ee575401f2f4ddb23fb919d5d0ec5de98d0c8867b` |

### Verifizierte App-Binary-SHA-256 (`M5` / TinyOS 2.0)
- `M5_tinyos-2.0-app.bin`: `09452a738470d519fdec7a88e685408a19763fdf16b2545aa82919dc1ace8277` (`573.792 B`)
- `M5_tinyos-2.0-1core-app.bin`: `008ae495c47a1c9a7d72defced75657c91a126d7f27a5136d78ac7c047125085` (`570.176 B`)

---

## 2. Speicher-Entwicklungstabelle (Dual-Core & Single-Core)

**Build-Gates:** `XIP <= 573.440 B` · `RAM <= 98.304 B` · `POOL frei >= 8.192 B` (`<= 335.872 B`) · `RAMTEXT frei >= 512 B` (`<= 24.064 B`) · `RES <= 49.088 B` · `RES2 <= 16.320 B`.

### Dual-Core (Standard `./build.sh`)

| Stand | XIP (573.440) | XIP frei | RAM (98.304) | RAM frei | POOL (344.064) | POOL frei | RAMTEXT (24.576) | RAMTEXT frei | RES (49.088) | RES2 (16.320) |
| :--- | ---: | ---: | ---: | ---: | ---: | ---: | ---: | ---: | ---: | ---: |
| `a99a817` (Start) | 573.000 | 440 B | 96.796 | 1.508 B | 335.168 | 8.896 B | 22.092 | 2.484 B | 45.644 | 15.808 |
| **M1a** (`96da4ee`) | 570.024 | 3.416 B | 96.796 | 1.508 B | 335.168 | 8.896 B | 22.092 | 2.484 B | 48.372 | 16.156 |
| **M1b** (`abe837c`) | 572.284 | 1.156 B | 96.972 | 1.332 B | 335.168 | 8.896 B | 22.112 | 2.464 B | 48.372 | 16.156 |
| **M2** (`754b065`) | 573.392 | 48 B | 97.036 | 1.268 B | 335.168 | 8.896 B | 22.292 | 2.284 B | 48.960 | 16.156 |
| **M3** (`ee481c1`) | 573.312 | 128 B | 97.036 | 1.268 B | 335.168 | 8.896 B | 22.292 | 2.284 B | 48.960 | 16.156 |
| **M4a** (`93065a4`) | 568.128 | **5.312 B** | 97.036 | 1.268 B | 335.168 | 8.896 B | 22.292 | 2.284 B | 48.832 | 16.156 |
| **M4** (`7d16cce`) | 570.032 | 3.408 B | 97.052 | 1.252 B | 335.168 | 8.896 B | 22.292 | 2.284 B | 48.884 | 16.156 |
| **M5** (`TinyOS 2.0`) ★ | **569.984** | **3.456 B** | **97.052** | **1.252 B** | **335.168** | **8.896 B** | **22.292** | **2.284 B** | **48.884** | **16.156** |

### Single-Core (`CR_SINGLE_CORE=1 ./build.sh`)

| Stand | XIP (573.440) | XIP frei | RAM (98.304) | RAM frei | POOL (344.064) | POOL frei | RAMTEXT (24.576) | RAMTEXT frei |
| :--- | ---: | ---: | ---: | ---: | ---: | ---: | ---: | ---: |
| `a99a817` (Start) | 569.832 | 3.608 B | — | — | — | — | — | — |
| **M1a** (`96da4ee`) | 566.840 | 6.600 B | 93.688 | 4.616 B | 335.040 | 9.024 B | 21.840 | 2.736 B |
| **M1b** (`abe837c`) | 568.492 | 4.948 B | 93.864 | 4.440 B | 335.040 | 9.024 B | 21.860 | 2.716 B |
| **M2** (`754b065`) | 569.728 | 3.712 B | 93.928 | 4.376 B | 335.040 | 9.024 B | 22.040 | 2.536 B |
| **M3** (`ee481c1`) | 569.600 | 3.840 B | 93.928 | 4.376 B | 335.040 | 9.024 B | 22.040 | 2.536 B |
| **M4a** (`93065a4`) | 564.480 | 8.960 B | 93.928 | 4.376 B | 335.040 | 9.024 B | 22.040 | 2.536 B |
| **M4** (`7d16cce`) | 566.464 | 6.976 B | 93.944 | 4.360 B | 335.040 | 9.024 B | 22.040 | 2.536 B |
| **M5** (`TinyOS 2.0`) ★ | **566.368** | **7.072 B** | **93.944** | **4.360 B** | **335.040** | **9.024 B** | **22.040** | **2.536 B** |

> Alle **Build-Gates** sind mit komfortabler Reserve bestanden (**`3.456 B` Dual-Core XIP frei**, **`204 B` RES frei**, **`164 B` RES2 frei**, **`8.896 B` POOL frei**, **`2.284 B` RAMTEXT frei**).  
> **Zero-Extra-RAM für neue FX:** Stereo-Stutter nutzt `xd_buf` (Capture-on-Press); `M4` benötigte lediglich `+16 B` `.bss` für Zustandsvariablen.

---

## 3. Finale MIDI-CC-, Tasten- & Pad-Referenz (`TinyOS 2.0`)

### Konfliktfreie MPC Sample → FM-1 MIDI-CC-Tabelle
*(Coalesced, Memory-Barrier via `RING_PUBLISH()`, Block-Smoothing, steigende Flankenerkennung bei Trigger-CCs; **`CC 102–113` bleiben frei für den Editor-LFO!**)*

| CC | Funktion | Werte / Verhalten |
| :--- | :--- | :--- |
| **`CC 3`** | Tiny-Desk Preset wählen | `0–127` (20 Presets) |
| **`CC 8`** | **Global Humanize** | `0–127` → `0–100 %` (Micro-Timing + Velocity) |
| **`CC 9`** | Scene `A–D` (320 ms Morph) | `0–31` A · `32–63` B · `64–95` C · `96–127` D |
| **`CC 12 – 15`** | Sculpt Makros (`TONE · MORPH · DIRT · SPACE`) | `0–127` (geglättet) |
| **`CC 20`** | **FX-Engine wählen** | `0–127` (`OFF`, `CWO`, `NITRO`, `PHONE`, `PUNCH`, `SPRNG`, `PHASE`, `FRMNT`, `ENSMB`) |
| **`CC 21 – 24`** | **FX-Engine Knobs `K1–K4`** | `0–127` (geglättet, klickfreies Crossfade) |
| **`CC 78`** | **Voicing Style** | `0–31` `CLOSE` · `32–63` `DROP2` · `64–95` `OPEN` · `96–127` `SHELL` |
| **`CC 95`** | Endless Sequencer Play/Stop *(Trigger)* | Steigende Flanke `>= 64` |
| **`CC 96`** | Smart Chord-Dice nächstes Genre *(Trigger)* | Steigende Flanke `>= 64` |
| **`CC 97`** | FX-Engine On / Bypass *(Trigger)* | Steigende Flanke `>= 64` |
| **`CC 114`** | Tape `HEAD` Effekt | `0–127` (`off` … `SWIRL`) |
| **`CC 115 – 117`** | Tape `BRAKE` · `CRUSH` · `FREEZ` | `0–127` |
| **`CC 118`** | `SPARK` Variation *(Trigger)* | Steigende Flanke `>= 64` |
| **`CC 119`** | `DICE` Engine/Patch-Roulette *(Trigger)* | Steigende Flanke `>= 64` |

### Verifizierte Tasten-, Combo- & Punch-In-Mapping
- **`HOME`** → `1 · SYN` (2×: `MACRO` ↔ `TAPE`) · **`ENV`** → `2 · ENV` (2×: ADSR-Shape) · **`FX`** → `3 · FX` (2×: On/Bypass) · **`LFO`** → `5 · LFO` (2×: On/Off) · **`ARP`** → `7 · PLAY` (2×: Perform On/Off) · **`SEL`** → Scale Wheel · **`SAVE`** → Kontext-Aktion.
- **`OPT + K1`:** In **`7 · PLAY`** → Voicing-Style (`CLOSE/DROP2/OPEN/SHELL`); in allen anderen Welten → **Coarse-Snap**.
- **`OPT + K3`:** In **`7 · PLAY`** → **Global Humanize** (`0–100 %`).
- **`OPT + PRESETS`:** Synth-Engine-Picker (in `7 · PLAY`: 6 Grooves).
- **`OPT + PLAY` / `OPT + HOME`:** Zyklischer Weltwechsel / Sculpt-Play-Toggle.
- **In `4 · TAPE` — Momentary Punch-In-Pads (`F3..B3`):**  
  `F3` **`1/8`** (Stereo-Stutter) · `F#3` **`16`** (Stereo-Stutter) · `G3` **`BRK`** (Tape-Brake) · `G#3` **`HLF`** (Half-Speed) · `A3` **`REV`** (Reverse) · `A#3` **`OCT`** (Oct+) · `B3` **`FRZ`** (Freeze/Wash inkl. Reverb-Send-Boost & Restore).

### Vollständiges Rebrand auf `TinyOS 2.0`
- **Firmware:** Boot-Splash (`TINYOS`), Crash-Screen (`TINYOS CRASH`), Stripes-Titel (`TinyOS`), Versionsstring (`TinyOS 2.0`), USB (`TinyOS` / `TinyOS FM-1` / `TinyOS In`), Bluetooth-MIDI (`TinyOS XXXX`), Move-Interface (`TinyOS`), Fehlermeldungen (`install TinyOS again`, `forget TinyOS on the peer`).
- **Build & CI:** Paketnamen `tinyos-2.0.fwsc` / `tinyos-2.0-1core.fwsc` (Hardware-ID `FM-1_920` bleibt kompatibel für reibungsloses Update).
- **Web & Docs:** `web/index_pkg.html`, `web/fm1ota.js` (akzeptiert Updates von bestehenden Geräten und `TinyOS`), `web/fm1backup.js`, `web/fm1manager.js`, `web/make_site.py`, `op1_preview.html`, `OP1_MANUAL.md` und `BUILD_REPORT_TINYDESK.md`.
- **Verifikation:** 0 verbleibende aktive Laufzeit-Strings mit dem alten Namen in `firmware/src/*.c|*.h`, `OP1_MANUAL.md` und `BUILD_REPORT_TINYDESK.md`.

---

## 4. 10-Minuten-Hardware-Test-Checkliste (FM-1 + Akai MPC Sample)

Flashe **`build/milestones/M5_tinyos-2.0.fwsc`** (Dual-Core, Standard).

- [ ] **Min 0–1 (Boot & Rebrand):** Einschalten → Boot-Logo zeigt **`TINYOS`** / **`TinyOS 2.0`** → USB-Name am Rechner = **`TinyOS FM-1`** / **`TinyOS In`**, BLE-Name = **`TinyOS XXXX`**. `1 · SYN` zeigt die minimalistische **`MACRO`**-Bühne mit 4 Farbbalken & Live-Scope.
- [ ] **Min 1–3 (MPC TRS-MIDI-Sync & `[EXT]/[INT]`):**
  - FM-1: `OPT` → `MIDI Clock = In`, `MIDI Channel = Omni`.
  - MPC startet bei **92 BPM** → Kopfzeile springt stabil auf **`92 EXT`** (kein ±1-BPM-Flackern).
  - MPC **Stop (`0xFC`)** → Drums/Arp/Endless stoppen sofort; 3 s warten → **kein Auto-Restart** bei Rückfall auf `INT`!
  - MPC **Continue (`0xFB`)** → setzt sauber fort.
  - Leise vs. laute MPC-Velocity senden (auch bei `Key Touch = Fixed`) → Dynamik folgt exakt der MPC.
- [ ] **Min 3–5 (CC-Automation & Sound-Hygiene):**
  - `CC 12–15` sweepen (besonders `DIRT` 20→21 %: **kein Klick**).
  - `CC 20` + `CC 21–24` testen → weiche FX-Crossfades, `SPRNG DCAY/SHKE` & `FRMNT SHFT/RESO` prüfen.
  - `FM6` (`Fred Tine EP` / `Tiny Marimba`): `2 · ENV` `REL` drehen → Transienten bleiben knackig!
  - `GRAIN` (`Grain Shimmr`): `TONE` & `MORPH` drehen → kein Stottern/Buffer-Rerender!
- [ ] **Min 5–7 (Harmonie, `sus2`, `OPT+K1`/`K3` & `TINY-D`):**
  - `G#3+A#3` (`SUS`) + `B3` (`9`) halten → Display & Klang = **`sus2`**.
  - In **`7 · PLAY`**: **`OPT + K1`** schaltet `CLOSE → DROP2 → OPEN → SHELL`; **`OPT + K3`** regelt Humanize (auch über `CC 78` & `CC 8`).
  - In **`1 · SYN`** prüfen: `OPT + K1` bleibt dort **Coarse-Snap**!
  - In **`7 · PLAY`** `ALGORITHM` auf **`TINY-D`** & **`LO-FI`** drehen → Akkord #1 erklingt sofort, `PLAY` startet den Endless Sequencer.
- [ ] **Min 7–9 (`4 · TAPE` Momentary Punch-In-Pads):**
  - In **`4 · TAPE`** die 7 linken Tasten **`F3..B3`** testen (Mini-Leiste unten leuchtet orange):
    - `F3` (`1/8`) & `F#3` (`16`) auch bei **`SPACE = 0`** → sofortiger Stereo-Stutter, beim Loslassen **kein** Nachhall-Fetzen!
    - `G3` (`BRK`), `G#3` (`HLF`), `A3` (`REV`), `A#3` (`OCT`) sauber beim Halten & Loslassen.
    - `B3` (`FRZ`) auch auf trockenem Preset (`Tiny Marimba`) → sofortiger Freeze/Wash, beim Loslassen zurück auf Ursprungswert!
- [ ] **Min 9–10 (20 Tiny-Desk-Presets & Off-Screen LFO):**
  - Alle 20 Presets kurz durchzappen (`Tiny Felt EP` bis `Breath Choir`) → alle polyphon spielbar.
  - `5 · LFO` auf `1/4` + `FX K1` stellen → zurück zu `1 · SYN` → LFO läuft hörbar weiter!

### Ehrliche Hörpunkte & Rest-Risiken
1. **Erster Hörtest `F3`/`F#3` (`xd_buf` Stereo-Stutter):** Achte beim schnellen Wechsel zwischen aktivem Delay (`SPACE > 50 %`) und `F3`/`F#3`-Stutter darauf, wie weich der Delay-Übergang beim Loslassen klingt (`xd_buf` wird beim Entkoppeln geleert).
2. **`B3 FREEZ` auf sehr perkussiven Patches:** Hebt den Reverb-Send temporär an – für maximalen Wash am besten `B3` kurz **während** des Anschlags/Ausklingens drücken.
3. **`RES` Reserve (`204 B` frei):** Alle 6 Build-Gates sind grün; für größere zukünftige Ressourcen-Tabellen müsste `.res` entsprechend gepflegt werden (`RES2` hat `164 B` frei).
