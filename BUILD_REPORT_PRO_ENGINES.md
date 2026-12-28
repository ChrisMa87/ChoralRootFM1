# TinyOS 6.5 — Build Report (`feat/tinyos-pro-engines`)

**Status:** GREEN (Host-C DSP Audit 9/9 PASS, Dual-Core & Single-Core CI GREEN)  
**CI Run:** [`52373059013`](https://github.com/ChrisMa87/ChoralRootFM1/actions/runs/52373059013)  
**Build Commit:** `0c32c40` (on `feat/tinyos-pro-engines`, branched from `ba13dd3`)  
**Identity:** `FM-1_920` (unverändert; Boot-Stub, `ota.bin`, `usb.c` / USB-OTA-SysEx `0x7F` & `0x7D` 100 % unangetastet)

---

## 1. Architektur-Zusammenfassung

- **Echte Synthese-Engines (6 Engines, geteilter Workspace in `.pool`):**
  - **`FM6`** (6-Op DX7), **`P5`** (Prophet-5, 1-Core mit 4 Stimmen auf Core 0, `P5_RAM=1`), **`FMT`** (4-Op FM), **`VA`** (Virtual Analog), **`WHL`** (Tonewheel Organ), **`CZ1`** (Casio CZ-1).
  - Die früheren Eigenbau-Oszillatoren, Karplus-Strong-Puffer und `tc_tables.h` wurden vollständig durch den schlanken Bridge-Adapter `firmware/src/tinycloud/tc_synth.c` ersetzt.
  - Die gesamte TinyOS-Bedien- und Spiel-Logik (`SINGLE`, `TRIAD`, `OCT+5`, `WIDE`, `PROG`, Pianist-Voice-Leading, Velocity-Bloom, `SCALE LOCK`, `HOLD`, Auto-Sub, 6-ms-Preset-Crossfade, Blooper-Tape `CLOUD ↔ TAPE`, Pocket Groove, SP-404 `PERF`-Deck, MIDI-Looper, 4 Flash-Songs, CPU-Profiler und Daylight/Dusk-UI) bleibt zu 100 % erhalten.
- **40 Presets auf `PRESETS`:**
  - `01..32`: 32 echte Factory-Patches aus `FM6`, `P5`, `FMT`, `VA`, `WHL` und `CZ1`.
  - `33..40`: 8 dauerhafte **User-DX7-Slots** (Badge `DX7`), RAM-Cache `8 × 128 B = 1,024 B`, persistiert im dedizierten, CRC32-geschützten 4-KiB-Flash-Sektor **`0xD8000`** (kollisionsfrei oberhalb Songs `0xC8000..0xD7FFF` und unterhalb `FL_RES2` `0xDC000`). Werkseitig mit 8 klassischen DX7-Patches vorbefüllt (`fm6_slot_get`).
- **Isolierte TinyOS-Studio-SysEx-Befehle (`F0 00 54 43 <cmd> ... <xor7> F7`):**
  - `0x09` `DX7_AUDITION` — lädt einen 128-Byte-VMEM-Patch nur ins RAM (0 Flash-Writes, `DX7 LIVE`-Badge im Header).
  - `0x0A` `DX7_SAVE_SLOT` — schreibt einen Patch CRC32-geschützt in Flash-Slot `33..40`.
  - `0x0B` `DX7_GET_SLOTS` — liest die 8 Slots samt 10-Zeichen-ASCII-Namen zurück.
- **WebMIDI Studio Companion (`web/webapp/studio/index.html`, 100 % offline, 0 CDNs):**
  - 40-Preset Sound Wall mit Engine-Badges, 2 eingebettete verifizierte 32-Voice-DX7-Starter-Bänke (64 Voices), Drag-&-Drop-`.syx`-Importer (VMEM `4,104 B` / raw `4,096 B` & VCED `163 B` → VMEM), 1-Klick-Audition, Speichern in Slots `33..40` sowie Export als `4,104 B`-`.syx`.
- **Schlüssel-Fixes auf dem Weg zu GREEN:**
  - `688b273`: Engine-Transplantation, 8 User-DX7-Slots, Studio-SysEx, `.syx`-Importer.
  - `d4230dc`: Kalibrierung aller 40 `trim_q8`-Werte gegen reales Engine-Pegelprofil (`VOICE_FS=24000`).
  - `3c5d3ad`: `pi32v2`-Fix (`rng()` aus `libc.c`, `#define cr_dualcore_active() 0` für `P5` auf Core 0, Loop-LED-Guide über `tc_src_notes[TC_SRC_LOOP]`).
  - `0c32c40`: `ENG_POOL_AUX` zurück nach `.pool` (RAM-Entlastung ~7,5 KiB) + ungenutztes FDN-Padding `TC_FDN_N: 3072 → 2848` (max. Tap `2807 < 2848`, bit-identischer Hall).

---

## 2. Speicher-Gates: Baseline `TinyOS 6.1` vs. `TinyOS 6.5`

| Region | Limit | `6.1` Dual-Core (`ba13dd3`) | `6.5` Single-Core (`0c32c40`) | `6.5` Dual-Core (`0c32c40`) | Frei (`6.5` Dual) | Gate |
|---|---:|---:|---:|---:|---:|---|
| **`XIP`** | `573,440 B` | `97,616 B` (17.0 %) | `275,028 B` (48.0 %) | **`276,288 B` (48.2 %)** | `297,152 B` | PASS |
| **`RAM`** (`.data+.bss`) | `98,304 B` | `75,204 B` (76.5 %) | `89,096 B` (90.6 %) | **`91,596 B` (93.2 %)** | `6,708 B` | PASS |
| **`POOL`** | `344,064 B` | `319,488 B` (92.9 %) | `333,084 B` (96.8 %) | **`333,084 B` (96.8 %)** | `10,980 B` | PASS (`>= 8 KiB`) |
| **`RAMTEXT`** | `24,576 B` | `12,964 B` (52.7 %) | `12,036 B` (49.0 %) | **`11,984 B` (48.8 %)** | `12,592 B` | PASS (`>= 4 KiB`) |
| **`NOINIT`** | `15,664 B` | — | `228 B` (1.5 %) | **`228 B` (1.5 %)** | `15,436 B` | PASS |
| **`RES`** | `49,088 B` | `15,296 B` (31.2 %) | `11,764 B` (24.0 %) | **`11,764 B` (24.0 %)** | `37,324 B` | PASS |
| **`RES2`** | `16,320 B` | `1,640 B` (10.0 %) | `11,572 B` (70.9 %) | **`11,572 B` (70.9 %)** | `4,748 B` | PASS |
| **`.ram_text`** | 0 Calls | ok | `2408 insns, no calls` | **`2408 insns, no calls`** | — | PASS |
| **`.rhot`** | 0 Calls | ok | `1545 insns, 0 calls` | **`1536 insns, 0 calls`** | — | PASS |
| **`mmio_check`** | `hal/` only | ok | `hal/ only` | **`hal/ only`** | — | PASS |

**Firmware-Image-Größen:**
- Dual-Core `app.bin`: `280,096 B` (`stub 3,808 B + app 276,288 B`), `.fwsc`: `676,628 B`
- Single-Core `app.bin`: `278,836 B` (`stub 3,808 B + app 275,028 B`), `.fwsc`: `676,628 B`
- Boot-Stub: `2,268 B / 3,808 B` (`59.6 %`), `version 3`, `ota.bin`: `7,707 B`, `sector 0x4000 sha256 0f33c838a23961d8`

---

## 3. Host-C DSP-Audit (`tools/tc_dsp_audit.c` — CI Run `52373059013`)

**Ergebnis:** `=== RESULT: ALL PASS ===` (9/9 Checks)

| Check | Messwert | Ergebnis |
|---|---|---|
| `[1]` Alle 40 Presets RMS / Peak / DC | RMS **`[-21.07 .. -14.45] dB`** (Spread `6.61 dB`), Peak `<= 32,205`, `|DC| <= 8.9` | PASS |
| `[2]` `DX7_AUDITION` (`GLASS BELL` aus `P5`) | `rc=0`, `peak=16,707`, `rms=-21.37 dB`, `dx7_live=1` | PASS |
| `[3]` Dry-Gate (`CLOUD=0, HALL=0, DLY=OFF`) | `tail peak = 1` (Limit `<= 4`) | PASS |
| `[4]` `FREEZE 5s` (`CLOUD=80%`) | `peak=13,918`, `final_rms=-23.99 dB` (Ziel `-34..-14`), `drift=-0.97 dB` | PASS |
| `[5]` Delay `DOT 1/8` (`CLOUD=0, HALL=0`) | `echo_tail_peak=8,643` (Ziel `> 64`) | PASS |
| `[5]` Auto-Sub Energie | `off=-12.46 dB` → `on=-10.44 dB`, `peak=26,793` | PASS |
| `[6]` Macro-Sweep Zipper (`P5`) | `max_diff=4,199` (Limit `< 8,000`), `peak=7,746` | PASS |
| `[7]` Groove `UK GARAGE` (70 %) + Akkord | `TINE EP`: `peak=23,359`, `rms=-17.29 dB`, `dc=+2.4` · `ITS PROPHET`: `peak=12,523`, `rms=-18.82 dB`, `dc=+2.5` | PASS |
| `[8]` SP-404 `PERF`-Pads (`OFF..BRK`) | Alle 8 Pads: Peak `6,939..16,662`, `|DC| <= 33.9` | PASS |
| `[9]` `TAPE` Blooper-Looper | `play_rms=-18.08 dB`, `peak=17,524`, `dc=-2.3`, `clear_tail=1` | PASS |

### Alle 40 Presets im Detail (`[1]`)

| # | Preset | Eng | Peak | DC | RMS (dB) | Trim | # | Preset | Eng | Peak | DC | RMS (dB) | Trim |
|---:|---|---|---:|---:|---:|---:|---:|---|---|---:|---:|---:|---:|
| 01 | `TINE EP` | `FM6` | 26894 | +2.2 | -15.53 | 90 | 21 | `LUSH PAD` | `VA` | 17259 | +0.7 | -17.53 | 82 |
| 02 | `PIANO` | `FM6` | 27250 | +1.9 | -15.56 | 102 | 22 | `GLASS PAD` | `FM6` | 19025 | +2.5 | -18.29 | 140 |
| 03 | `REED EP` | `P5` | 20721 | +2.1 | -18.84 | 179 | 23 | `FAT POLYBS` | `P5` | 11979 | +1.3 | -18.22 | 71 |
| 04 | `VINT WURLI` | `P5` | 14925 | +1.4 | -18.96 | 202 | 24 | `BASS FACE` | `P5` | 14791 | +1.1 | -18.14 | 70 |
| 05 | `FMT EP` | `FMT` | 19134 | +2.3 | -18.31 | 114 | 25 | `SOLID BASS` | `FM6` | 19092 | +1.5 | -18.94 | 205 |
| 06 | `FOREVR KEYS` | `P5` | 13924 | +1.8 | -18.31 | 94 | 26 | `DEEP SUB` | `VA` | 25470 | +1.2 | -14.45 | 47 |
| 07 | `JAZZ PERC` | `WHL` | 18692 | +6.7 | -15.64 | 55 | 27 | `PUNCH BASS` | `VA` | 25044 | +0.4 | -16.13 | 57 |
| 08 | `GOSPEL` | `WHL` | 20319 | +8.9 | -15.07 | 54 | 28 | `ICONC BRASS` | `P5` | 12055 | +1.5 | -18.65 | 96 |
| 09 | `MARIMBA` | `FM6` | 31848 | +1.4 | -19.71 | 433 | 29 | `SOFT LEAD` | `VA` | 12885 | +1.1 | -17.58 | 71 |
| 10 | `HARP` | `FM6` | 31637 | +3.2 | -18.73 | 295 | 30 | `FLUTE` | `FM6` | 11835 | +1.8 | -17.97 | 91 |
| 11 | `KALIMBA` | `FM6` | 31145 | +1.9 | -20.37 | 513 | 31 | `CZ VOICE 1` | `CZ1` | 14902 | +1.6 | -18.35 | 101 |
| 12 | `BELLS` | `FM6` | 24789 | +2.3 | -17.76 | 133 | 32 | `FMT DRONE` | `FMT` | 15581 | +0.5 | -17.19 | 79 |
| 13 | `FMT PLUCK` | `FMT` | 32205 | +0.3 | -19.99 | 373 | 33 | `TINE EP` | `DX7` | 30678 | +1.4 | -16.52 | 135 |
| 14 | `STICKY PLK` | `P5` | 15935 | +2.0 | -18.78 | 122 | 34 | `TINE EP` | `DX7` | 24286 | +1.7 | -15.77 | 92 |
| 15 | `ITS PROPHET` | `P5` | 13539 | +1.7 | -18.52 | 91 | 35 | `ROUND BASS` | `DX7` | 25948 | +1.3 | -17.73 | 138 |
| 16 | `REEDY STRPD` | `P5` | 14708 | +1.4 | -18.83 | 127 | 36 | `MARIMBA` | `DX7` | 31769 | +1.5 | -21.07 | 587 |
| 17 | `VOCAL PAD` | `P5` | 12870 | +1.9 | -18.82 | 142 | 37 | `STRINGS` | `DX7` | 15077 | +3.0 | -18.54 | 128 |
| 18 | `SOFT SWELL` | `P5` | 12544 | +1.1 | -18.76 | 123 | 38 | `BELLS` | `DX7` | 22341 | +2.0 | -17.88 | 128 |
| 19 | `REVRB STRGS` | `P5` | 14904 | +1.7 | -18.50 | 89 | 39 | `FLUTE` | `DX7` | 11915 | +1.9 | -18.06 | 89 |
| 20 | `CLOUD PAD` | `VA` | 21519 | +0.1 | -17.53 | 107 | 40 | `NYLON PICK` | `DX7` | 30795 | +1.0 | -18.79 | 291 |

---

## 4. Archivierte Artefakte & SHA-256

| Datei | Größe | SHA-256 |
|---|---:|---|
| `build/milestones/TinyOS_6.5_ProEngines_DX7.fwsc` | `676,628 B` | `b31370f0bd53d1d7095a8bf2ceb0997890ee069b5af7a390be6b425fe6f13f5d` |
| `build/milestones/TinyOS_6.5_ProEngines_DX7-app.bin` | `280,096 B` | `07725c382233343745c2fd31ecac584cad5c1afe28ae1ec8bbd1b7d31cfe7e28` |
| `build/milestones/TinyOS_6.5_ProEngines_DX7-1core.fwsc` | `676,628 B` | `aee8b11a357fe78bce8f46e0d71ff73e1dfc3d4886f5a91037799fee685a19ae` |
| `build/milestones/TinyOS_6.5_ProEngines_DX7-1core-app.bin` | `278,836 B` | `33e9aa116d43fee4c800e37f5cf48c3fc2bdff977363d4a74e4a1858405af11d` |
| `build/site/firmware/tinyos-6.5.fwsc` | `676,628 B` | `b31370f0bd53d1d7095a8bf2ceb0997890ee069b5af7a390be6b425fe6f13f5d` |

---

## 5. Hardware-Test-Checkliste (nur echte FM-1-Tasten)

1. **Flashen:** `build/site/index.html` über Chrome/Edge öffnen (Web Installer → `tinyos-6.5.fwsc`, Identität `FM-1_920`). Boot-Splash **`TinyOS 6.5`**.
2. **Engine-Wechsel & Crossfade:** Mit `PRESETS` durch `01..40` drehen (Badges `FM6`, `P5`, `FMT`, `VA`, `WHL`, `CZ1`, `DX7`). Prüfen, dass gehaltene Akkorde beim Umschalten klickfrei ausblenden.
3. **CPU-Deadline unter Volllast:** `Hold GLO` → letzte Zeile `CPU C0:__% C1:__% D:0` beobachten während `15 ITS PROPHET` (`P5`, 4 Stimmen) + `GLO` Beat + `CLOUD`/`TAPE` + `HALL`. Drop-Counter `D:` muss `0` bleiben!
4. **DX7-Slots & `.syx` Importer:** `build/site/webapp/studio/index.html` öffnen → Patch aus einer der 2 eingebetteten Starter-Bänke oder per Drag-&-Drop-`.syx` mit 1 Klick vorhören (**`DX7 LIVE`**-Badge, 0 Flash-Writes) → auf Slot `33` speichern → Gerät neu starten → Slot `33` zeigt den neuen 10-Zeichen-Namen.
5. **Blooper Tape (`Hold FX`):** Von `CLOUD` nach `TAPE` umschalten → `FX` (`REC/PLAY/DUB`), `SEL` (`REV`), `ENV` (`SPEED 1x/0.5x/2x`), `LFO` (Brake), `HOME` (Clear).
6. **Spielmodi & `PROG`:** `ALGORITHM` schaltet `SINGLE / TRIAD / OCT+5 / WIDE / PROG`. In `PROG` testen: weiße Tasten `C–F` spielen die 4 Akkorde, `Hold ALGORITHM` wechselt die 8 Progressionen.
7. **Dry-Check:** `K3` (`CLOUD`) = `0 %`, `EDIT → K3` (`HALL`) = `0 %`, `EDIT → ALGORITHM` (`DELAY`) = `OFF` → reines, trockenes Signal ohne Hall-/Cloud-Fahne.
8. **Recovery-Test (optional):** `OCT- + OCT+` 5 s halten → USB-Update-Modus; `HOLD` (`OCT- + OCT+` kurz) schaltet Akkord-Hold sauber ein/aus.
