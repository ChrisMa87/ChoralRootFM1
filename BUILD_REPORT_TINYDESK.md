# ChoralRoot FM-1 × OP-1 Studio v2 („Fred again.. Tiny Desk meets OP-1“) — Build & Status Report

> **Arbeits-Branch:** `feat/tinydesk-op1-v2` (ab `a99a817`; `op1-studio` blieb **100 % unberührt**)  
> **Letzter grüner Meilenstein-Commit (HEAD):** `ee481c1` (**`M3` — Dual-Core & Single-Core GREEN**)  
> **Abbruch-Punkt gemäß Regel (max. 3 gezielte Fix-Versuche):** **`M4`** (1-Core GREEN mit `1.616 B` freiem XIP, Dual-Core XIP-Überlauf um **`1.760 B`** → sauber zurück auf `ee481c1` gesetzt, **keine Features gelöscht**).

---

## 1. Meilenstein- & Commit-Log (`M1a` – `M5`)

| Meilenstein | Status | Commit | CI Run ID | Gesicherte Artefakte (`build/milestones/`) | Dual-Core `.fwsc` SHA-256 | 1-Core `.fwsc` SHA-256 |
| :--- | :---: | :---: | :---: | :--- | :--- | :--- |
| **Start (`a99a817`)** | BASE | `a99a817` | — | *(Branch `op1-studio`, unberührt)* | — | — |
| **M1a** — XIP-Reclaim | **PASS** | `96da4ee` | `52083004405` | `M1a_choralroot-0.47-m1a.fwsc`<br>`M1a_choralroot-0.47-m1a-app.bin`<br>`M1a_choralroot-0.47-m1a-1core.fwsc` | `4e11ada4...` | `f6787d52...` |
| **M1b** — Low-Lat TRS UART, `cr_mclk_t`, ISR Endless/LFO, Omni/Vel & CC 20–24 | **PASS** | `abe837c` | `52083711535` | `M1b_choralroot-0.47-m1b.fwsc`<br>`M1b_choralroot-0.47-m1b-app.bin`<br>`M1b_choralroot-0.47-m1b-1core.fwsc` | `92644263...` | `42f9ded4...` |
| **M2** — Warmth/Lo-Fi-DSP, Smoothing, Click-Free FX, Macro-Fixes, 1-Pol-AA & RAMTEXT | **PASS** | `754b065` | `52254610286` | `M2_choralroot-0.47-m2.fwsc`<br>`M2_choralroot-0.47-m2-app.bin`<br>`M2_choralroot-0.47-m2-1core.fwsc`<br>`M2_choralroot-0.47-m2-1core-app.bin`<br>`M2_SHA256SUMS` | `e0934d9afd8f0f689d62847e05de085645aa06b03fb1420dfc7556e56cd9eb12` | `01d7b22b2a956e1d8d6ae39ab5d357c98343b7e2b5aca0085f0e45f0705d3c83` |
| **M3** — Tiny-Desk Harmony (`CLOSE/DROP2/OPEN/SHELL`, `sus2`, Global Humanize + Strum) & `cr_tx` XIP-Reclaim | **PASS** | `ee481c1` | `52255775047` | `M3_choralroot-0.47-m3.fwsc`<br>`M3_choralroot-0.47-m3-app.bin`<br>`M3_choralroot-0.47-m3-1core.fwsc`<br>`M3_choralroot-0.47-m3-1core-app.bin`<br>`M3_SHA256SUMS` | `c90d32bc95e6bffd8c46dde5a3dc6cb30bc5671bb491325bab71e3e2ac4639de` | `1046cea0a05edd23ab4a315cee44a70b9b49d8e4015fc4da0ee300c0e3c2be39` |
| **M4** — Zero-RAM Stereo-Stutter (`xd_buf`), `F3..B3` Punch-In-Pads, Button-Fixes & `EXT/INT`-Header | **STOP** | *(reverted auf `ee481c1`; letzter Versuch `85c8c3f`)* | `52256627055` (Try 1)<br>`52256956529` (Try 2)<br>`52257729945` (Try 3) | *(nicht archiviert; 1-Core GREEN, Dual-Core XIP-Überlauf)* | — | — |
| **M5** — 20 verifizierte Tiny-Desk-Presets & Handbuch-Update | **OFFEN** | — | — | *(gestoppt nach M4-Blocker gemäß Abbruch-Regel; alle ROM-Preset-Indizes bereits verifiziert, siehe Abschnitt 5)* | — | — |

### Exakter M4-Blocker (nach 3 gezielten Fix-Versuchen)
- **Try 1 (`e5cb76a`, Run `52256627055`):** Compile-Fehler (`cr_txf` stand 20 Zeilen vor `cr_text_fit` in `cr_draw.c`). Behoben.
- **Try 2 (`db2cc3f`, Run `52256956529`):** **Alles kompiliert & Single-Core GREEN** (`XIP 571.904 / 573.440`, `1.536 B` frei; `RES 49.012 / 49.088`, `76 B` frei). **Dual-Core** lief über **`XIP` um `1.808 B`** (`575.248 / 573.440`).
- **Try 3 (`85c8c3f`, Run `52257729945`):** Nach `midi_uart.c` + 37 kalten Setup-/Orchestrierungs-Funktionen in `tools/size_fns.py` sowie `noinline` auf Multi-Caller-Helfern in `cr_op1.c` und Entfernung von `stut_base`/`pump_ph`: **Single-Core GREEN** (`XIP 571.824 / 573.440`, **`1.616 B` frei**), aber **Dual-Core `XIP` überlief weiterhin um `1.760 B`** (`575.200 / 573.440`).
- **Ursache:** JieLi Clang 4.0.1 (`pi32v2`) spart durch zusätzliches `minsize` auf bereits mit `-Os` kompaktierten Funktionen nur noch wenige Bytes (`~48–80 B`). Gleichzeitig enthält das Dual-Core-Image `~3,6 KB` mehr Code/Daten als 1-Core, sodass **M4 im Dual-Core-Build `~1,8 KB` mehr XIP benötigt, als ohne Feature-Streichung/größere Refaktorierung frei ist**.
- **Wichtig:** Auf `ee481c1` (`M3`) funktioniert alles, was in `M1a`, `M1b`, `M2` und `M3` gebaut wurde, inklusive Dual-Core + Single-Core grün. **Nichts wurde gelöscht.**

---

## 2. Speicher-Entwicklungstabelle (Dual-Core & Single-Core)

**Build-Gates:** `XIP <= 573.440 B` · `RAM <= 98.304 B` · `POOL frei >= 8.192 B` (d. h. `POOL <= 335.872 B`) · `RAMTEXT frei >= 512 B` (d. h. `<= 24.064 B`) · `RES <= 49.088 B` · `RES2 <= 16.320 B`.

### Dual-Core (Standard `./build.sh`)

| Stand | XIP (Limit 573.440) | XIP frei | RAM (Limit 98.304) | RAM frei | POOL (Limit 344.064) | POOL frei | RAMTEXT (Limit 24.576) | RAMTEXT frei | RES (Limit 49.088) | RES2 (Limit 16.320) |
| :--- | ---: | ---: | ---: | ---: | ---: | ---: | ---: | ---: | ---: | ---: |
| `a99a817` (Start) | 573.000 | 440 B | 96.796 | 1.508 B | 335.168 | 8.896 B | 22.092 | 2.484 B | 45.644 | 15.808 |
| **M1a** (`96da4ee`) | 570.024 | 3.416 B | 96.796 | 1.508 B | 335.168 | 8.896 B | 22.092 | 2.484 B | 48.372 | 16.156 |
| **M1b** (`abe837c`) | 572.284 | 1.156 B | 96.972 | 1.332 B | 335.168 | 8.896 B | 22.112 | 2.464 B | 48.372 | 16.156 |
| **M2** (`754b065`) | 573.392 | 48 B | 97.036 | 1.268 B | 335.168 | 8.896 B | 22.292 | 2.284 B | 48.960 | 16.156 |
| **M3** (`ee481c1`) ★ | **573.312** | **128 B** | **97.036** | **1.268 B** | **335.168** | **8.896 B** | **22.292** | **2.284 B** | **48.960** | **16.156** |
| *M4 Try 3 (STOP)* | *575.200* | *-1.760 B* | — | — | — | — | — | — | — | — |

### Single-Core (`CR_SINGLE_CORE=1 ./build.sh`)

| Stand | XIP (Limit 573.440) | XIP frei | RAM (Limit 98.304) | RAM frei | POOL (Limit 344.064) | POOL frei | RAMTEXT (Limit 24.576) | RAMTEXT frei |
| :--- | ---: | ---: | ---: | ---: | ---: | ---: | ---: | ---: |
| `a99a817` (Start) | 569.832 | 3.608 B | — | — | — | — | — | — |
| **M1a** (`96da4ee`) | 566.840 | 6.600 B | 93.688 | 4.616 B | 335.040 | 9.024 B | 21.840 | 2.736 B |
| **M1b** (`abe837c`) | 568.492 | 4.948 B | 93.864 | 4.440 B | 335.040 | 9.024 B | 21.860 | 2.716 B |
| **M2** (`754b065`) | 569.728 | 3.712 B | 93.928 | 4.376 B | 335.040 | 9.024 B | 22.040 | 2.536 B |
| **M3** (`ee481c1`) ★ | **569.600** | **3.840 B** | **93.928** | **4.376 B** | **335.040** | **9.024 B** | **22.040** | **2.536 B** |
| *M4 Try 3 (1-Core ok)* | *571.824* | *1.616 B* | *93.944* | *4.360 B* | *335.040* | *9.024 B* | *22.040* | *2.536 B* |

> ★ **Aktuell empfehlenswerte Flash-Datei:** `build/milestones/M3_choralroot-0.47-m3.fwsc` (Dual-Core, `c90d32bc...`).  
> Alle **Build-Gates** (`XIP`, `RAM`, `POOL >= 8.192 B frei`, `RAMTEXT >= 512 B frei`, `RES`, `RES2`) sind bestanden!

---

## 3. Finale MIDI-CC- & Tasten-Referenz (Stand `M3` / `ee481c1`)

### Conflict-Free MPC Sample → FM-1 MIDI-CC-Tabelle
*(Coalesced, Memory-Barrier via `RING_PUBLISH()`, steigende Flankenerkennung bei Trigger-CCs; **`CC 102–113` sind komplett frei für den Editor-LFO!**)*

| CC | Funktion | Werte / Verhalten |
| :--- | :--- | :--- |
| **`CC 3`** | OP-1 Signature Preset wählen | `0–127` (skaliert über 20 Presets) |
| **`CC 8`** | **Global Humanize** (Live, Progs, Endless, MPC `MIDI Keys/Roots`) | `0–127` → `0–100 %` (Micro-Timing-Roll + Velocity-Varianz) |
| **`CC 9`** | OP-1 Scene `A–D` (320 ms Morph) | `0–31` A · `32–63` B · `64–95` C · `96–127` D |
| **`CC 12 – 15`** | Sculpt Makros: `TONE` · `MORPH` · `DIRT` · `SPACE` | `0–127` (mit Block-Smoothing gegen Zipper-Noise) |
| **`CC 20`** | **OP-1 FX-Engine wählen** | `0–127` (`OFF`, `CWO`, `NITRO`, `PHONE`, `PUNCH`, `SPRNG`, `PHASE`, `FRMNT`, `ENSMB`) |
| **`CC 21 – 24`** | **OP-1 FX-Engine Knobs `K1–K4`** | `0–127` (geglättet, inkl. klickfreiem Crossfade) |
| **`CC 78`** | **Voicing Style** (`CRE_VSTYLE`) | `0–31` `CLOSE` · `32–63` `DROP2` · `64–95` `OPEN` · `96–127` `SHELL` |
| **`CC 95`** | Endless Chord-Sequencer Play/Stop *(Trigger)* | Steigende Flanke (`>= 64`) |
| **`CC 96`** | Smart Chord-Dice nächstes Genre *(Trigger)* | Steigende Flanke (`>= 64`) |
| **`CC 97`** | OP-1 FX On / Bypass *(Trigger)* | Steigende Flanke (`>= 64`) |
| **`CC 114`** | Tape `HEAD` Effekt wählen | `0–127` (`off`, `1/8..1/64`, `PUMP`, `CHOP`, `HALF`, `REV`, `OCT+`, `PHONE`, `SWIRL`) |
| **`CC 115 – 117`** | Tape `BRAKE` · `CRUSH` · `FREEZ` | `0–127` |
| **`CC 118`** | `SPARK` Variation *(Trigger)* | Steigende Flanke (`>= 64`) |
| **`CC 119`** | `DICE` Engine/Patch-Roulette *(Trigger)* | Steigende Flanke (`>= 64`) |

### Was in `M3` (`ee481c1`) aktiv ist (Hardware-Tasten)
- **Harmonie:**
  - **`sus2` (`[0, 2, 7]`) direkt greifbar:** `G#3+A#3` (`SUS`) + `B3` (`9`) ohne `6/m7/M7` spielt & zeigt sauber **`sus2`** (ohne `MIN4`, `AUG` oder `POW` zu stören).
  - **Voicing Styles (`CLOSE · DROP2 · OPEN · SHELL`):** Aktuell per **`CC 78`** von der MPC schaltbar *(Hardware-Shortcut `OPT + K1` in `7 · PLAY` war Teil von `M4`)*.
  - **Global Humanize:** Aktuell per **`CC 8`** von der MPC steuerbar *(Hardware-Shortcut `OPT + K3` in `7 · PLAY` war Teil von `M4`)*.
- **MIDI Clock & Transport (3,5 mm TRS RX-only, `UART1 RX`):**
  - Low-Latency `RXCNT = 1u`, `OTCNT = 18000u` (~375 µs @ 48 MHz, kein IRQ-Sturm).
  - Zentrale 96-PPQN `cr_mclk_t` PLL mit `±0,69 BPM`-Hysterese & nahtlosem 1-s-Fallback auf interne Clock (startet nach `0xFC` gestoppte Drums/Arp/Endless **niemals** automatisch neu).
  - `0xFA` (Bar-1-Kick + Reset), `0xFB` (echtes Continue), `0xFC` (sauberer Stopp von Drums, Arp/Pattern & Endless).
  - **OP-1 Endless Sequencer & Element LFO** laufen direkt in der Audio-ISR (kein Einfrieren off-screen; korrigierte Q24-LFO-Raten ohne `>>13`-Fehler!).
  - **`Omni` (`17`)** als Empfangskanal wählbar für `Perform`, `MIDI Keys` und `MIDI Roots`; externe Velocity wird **immer** beachtet (auch bei `Key Touch = Fixed`).
- **Sound- & FX-Fixes (`M2`):**
  - **`FM6` ADSR** steuert nur noch **Carrier** (1× `fm6_put_patch` statt 6×).
  - **`GRAIN` `TONE`/`MORPH`** nutzt Echtzeit-SVF `GQ_CUT` & `GQ_SIZE` (kein 32-KiB-Buffer-Rerender mehr!).
  - **`QUAD` `TONE`** steuert Filter-Cutoff `QP_FREQ` + dezentes `HARM`.
  - **`OP_FX_SPRING`**: `K2 DCAY` → Feedback, `K3 SHKE` → Shake-LFO.
  - **`OP_FX_FORMNT`**: `K2 SHFT` → Formant-Frequenzverschiebung (~0,66×–1,45×), `K3 RESO` → Filter-Q.
  - **Glättung & Crossfades:** Block-IIR-Smoothing (`sm_p[4]`, `sm_dirt`), klickfreie FX-Engine-Wechsel & `PUMP/CHOP/PHONE/SWIRL`-Blends, kein `DIRT 20→21 %`-Klick mehr, 1-Pol-AA-Filter vor 3:1 `op_tape_buf`, warme Analog-Tilt-Sättigung.
  - **`op_tape_sat` & `op_svf_step`** laufen in zero-wait-state **`RAMTEXT`** (`-Oz`).
- **Tasten im `M3`-Stand (unverändert ggü. v5):**
  - `HOME` → `1 · SYN` (2×: Toy) · `ENV` → `2 · ENV` (2×: ADSR-Shape) · `FX` → `3 · FX` (2×: On/Bypass) · `LFO` → `5 · LFO` (2×: On/Off) · `ARP` → `7 · PLAY` (2×: Perform On/Off) · `SEL` → Key/Scale Wheel · `SAVE` → Kontext-Aktion · `PLAY` → Endless Seq / Looper · `REC` → Step-Capture / Looper-Rec · `OPT + PLAY` → zyklischer Weltwechsel · `OPT + HOME` → Sculpt/Play Toggle.

---

## 4. 10-Minuten-Hardware-Test-Checkliste (FM-1 + Akai MPC Sample)

Flashe zunächst **`build/milestones/M3_choralroot-0.47-m3.fwsc`** (über den lokalen Web-Installer, ggf. `Strg + Shift + R` bei Cache-Warnung).

- [ ] **Min 0–1 (Boot & Stabilität):** Einschalten → OP-1-Logo erscheint → kein Safe-Mode → Sound testen auf `C4–G5` (Polyphonie & Dual-Core aktiv).
- [ ] **Min 1–3 (MPC TRS MIDI-Clock & Transport):**
  - FM-1: `OPT` → `Options > MIDI Clock` auf `In`/`TRS`; `MIDI Channel` auf **`Omni`** testen.
  - MPC auf **92 BPM**, MIDI Clock Send + Start/Stop senden → **Play** an MPC → Endless/Arp/Drums laufen tight & ohne Drift.
  - **Stop (`0xFC`)** an MPC → alles stoppt sofort. **Warte 3 Sekunden** → *prüfen: nichts startet von allein neu!*
  - **Continue (`0xFB`)** testen → setzt sauber fort.
  - MPC-Pad mit leiser + harter Velocity senden (auch bei `Key Touch = Fixed`!) → *prüfen: Lautstärke/Dynamik folgt exakt der MPC-Velocity.*
- [ ] **Min 3–5 (CC-Automation & Zipper-Freiheit):**
  - `CC 12–15` (`TONE`/`MORPH`/`DIRT`/`SPACE`) langsam von `0 → 127` sweepen → *besonders `DIRT` um 20 % prüfen: kein Klick!*
  - `CC 20` durchschalten (`CWO..ENSMB`) & `CC 21–24` sweepen → *prüfen: weiche Crossfades, kein Knacken, `SPRNG DCAY/SHKE` & `FRMNT SHFT/RESO` tun exakt, was das Label sagt.*
  - `CC 102–113` im Editor-LFO testen → *keine Kollision mehr mit OP-1-FX.*
- [ ] **Min 5–7 (M2 Sound-/Macro-Fixes):**
  - `FM6` `TINE EP` / `MARIMBA` laden → `2 · ENV` `REL` drehen → *Anschlag-Transienten bleiben knackig (nur Carrier ändern sich!).*
  - `GRAIN` laden → `TONE` & `MORPH` drehen → *kein Aussetzer / kein Buffer-Rerender-Stottern!*
  - `QUAD` laden → `TONE` drehen → *hörbare Filter-Fahrt statt nur metallischem Harm-Sprung.*
- [ ] **Min 7–9 (M3 Tiny-Desk Harmony):**
  - `G#3+A#3` (`SUS`) + `B3` (`9`) halten → Display zeigt **`sus2`**, Klang ist offen `[0, 2, 7]`.
  - Von der MPC **`CC 78`** auf `0 / 40 / 80 / 120` setzen → hörbarer Unterschied **`CLOSE` / `DROP2` / `OPEN` / `SHELL`**.
  - **`CC 8`** auf `0` vs `64` vs `110` → Akkorde auf Live-Tasten **und** von der MPC rollen leicht organisch (micro-timing + Velocity-Varianz).
- [ ] **Min 9–10 (LFO off-screen & Preset-Hörtest):**
  - In `5 · LFO`: `RATE = 1/4`, `DEST = FX K1` → zurück zu `1 · SYN` oder `3 · FX` wechseln → *LFO moduliert hörbar weiter (friert off-screen nicht mehr ein!).*

### Ehrliche Rest-Risiken & Hörpunkte
1. **XIP-Limit im Dual-Core-Build:** `M3` (`ee481c1`) liegt bei **`128 B` freiem XIP** und `RES` bei **`128 B` frei**. Das ist stabil und besteht alle Gates, lässt aber im Dual-Core-Build **keinen Platz für `M4` ohne größere XIP-Einsparung**.
2. **Noch nicht umgesetzt (wegen M4-Abbruch):**
   - Zero-RAM Capture-on-Press Stereo-Stutter über `xd_buf` (in `M3` läuft der bisherige Mono-Micro-Tape-Stutter mit 1-Pol-AA-Filterung).
   - Momentary Punch-In-Pads `F3..B3` in `4 · TAPE` inkl. `B3 FREEZ` Reverb-Boost.
   - `OPT + K1` / `OPT + K3` / `OPT + PRESETS` Hardware-Umrouting in `7 · PLAY` (`CC 78` & `CC 8` funktionieren bereits!).
   - Top-Bar `[EXT]`/`[INT]` + BPM-Badge im `cu_op_screen()`.
   - Die 20 Tiny-Desk-Presets in `OP_PRESETS[20]` (`M5`) sind bereits gegen alle ROM-Tabellen verifiziert, aber noch nicht in `cr_op1.c` eingetragen.
3. **Empfohlener nächster Schritt nach deiner Rückkehr (2 Optionen für `M4 + M5`):**
   - **Option A (Single-Core für `M4 + M5`):** Im Single-Core-Build hat `M4` bereits **`1.616 B` freies XIP** (GREEN!).
   - **Option B (Dual-Core behalten + ~2,5 KB XIP freigeben):** Entweder ~2–3 selten genutzte Visual Toys (z. B. `OP_TOY_SKIER`, `OP_TOY_DNA`, `OP_TOY_COW`) durch kompakte Varianten ersetzen oder eine dedizierte ungenutzte `cr_draw`/`cr_ui`-Ansicht konsolidieren — **nur mit deiner ausdrücklichen Freigabe**, weil die Abbruch-Regel jedes Löschen von Features untersagt.

---

## 5. Bereits verifizierte 1-basierte ROM-Preset-Indizes für `M5`
*(Alle polyphon, `mono == 0`, direkt gegen die Quelltabellen geprüft — `pool_entry` ist 1-basiert: `1` = erstes Factory-Preset.)*

- **`PROPHET` (`16`, `assets/prophet5-factory/shipped.txt`):** `2` `FOREVER KEYS` · `12` `REED EP` · `16` `VINTAGE WRLY` · `20` `SOFT SWELL` · `24` `PERC E PIANO` · `25` `TOY PIANO` · `26` `ELEC PIANO I`
- **`FM6` (`12`, `eng_fm6.c:1123–1155`):** `1` `TINE EP` · `5` `FM PAD` · `6` `MARIMBA` · `9` `DX TINE` · `13` `DX MARIMBA` · `17` `GLASS PAD` · `19` `HARP` · `20` `KALIMBA` · `25` `PIANO`
- **`QUAD` (`15`, `eng_quad.c:762–778`):** `1` `EP` · `6` `GLASS PAD` · `13` `MARIMBA`
- **`VA` (`13`, `eng_va.c:465–491`):** `2` `WARM PAD` · `5` `ENSEMBLE STR` · `8` `POLY KEYS` · `22` `VINYL KEYS` · `24` `CLOUD PAD` · `25` `SHIMMER`
- **`GRAIN` (`8`, `eng_grain.c:434–444`):** `1` `CLOUD PAD` · `2` `SHIMMER` · `3` `BREATH PAD` · `5` `STRUM`
- **`WHEEL` (`7`, `eng_wheel.c:281–288`):** `2` `JAZZ PERC` · `4` `SOFT FLUTE`
