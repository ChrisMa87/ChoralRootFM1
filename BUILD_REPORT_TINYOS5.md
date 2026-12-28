# TinyOS 5.2 — Finaler Build-, Audit- & Flash-Report (`feat/tinyos-5-studio`)

> **Ziel-Hardware:** M-VAVE FM-1 (AC791N / WL82, `pi32v2` Dual-Core, reine Fixed-Point-DSP ohne FPU) · **Identity:** `FM-1_920` · **Branch:** `feat/tinyos-5-studio` (ab `68b50d1` / `TinyOS 4.2`).

---

## 1. Meilensteine & SHA-256-Archiv (`build/milestones/`)

| Meilenstein | Commit(s) | CI Run | Dual-Core `.fwsc` (SHA-256) | 1-Core `.fwsc` (SHA-256) |
|---|---|---|---|---|
| **M5.0** (`5.0` poliert) | `14d1439`, `f1a5d42` | `52348249805` (PASS, 48 s) | `TinyOS_5.0_VoxDelay.fwsc`<br>`292eb9ce7b072d7f37647e726e363f01c9f5112f9d96e691de5b60fa8d0c0394` | `TinyOS_5.0_VoxDelay-1core.fwsc`<br>`38e3822c03852c955c27ca6f475d57f72bbf9ef3dd6b9dc84e9e667b661d57fc` |
| **M5.1** (`5.1` poliert) | `a3dbec5` | `52348674803` (PASS, 45 s) | `TinyOS_5.1_SongMachine.fwsc`<br>`700bf2694df77a89d53852eac00f6a596ffc278204f1098d9bc13794a5c306e6` | `TinyOS_5.1_SongMachine-1core.fwsc`<br>`3fc34d70bb034eba0cde8bf76e7d8a4e376af8b141c1dfc12bef7ec7c678d863` |
| **M5.2** (`5.2` Ultimate) | `f620490`, `7aadbc7` | **`52349990417`** (PASS, 65 s) | `TinyOS_5.2_Ultimate.fwsc`<br>`0219ab3619dd9e94ae9cd26afbaad34249088d77a95f884d7149e7f7f9e2240d` | `TinyOS_5.2_Ultimate-1core.fwsc`<br>`1266554521641736ff94d8a7e940490b39875a333a7339833b8501b9acf6fa09` |

*Zusätzliche `5.2`-App-Binaries:* `TinyOS_5.2_Ultimate-app.bin` (`96,032 B`, `55dc64eb8a035dbd795bff6aa16e61c9d9d365207414f4d35498899d05911004`), `TinyOS_5.2_Ultimate-1core-app.bin` (`94,888 B`, `abf46dacd71f83289a7aa43a828c2f35686a46024646bcae909d15655c21a168`).

**Unveränderte Safety-/Flashing-Komponenten:**
- `stub.lock`: `2,268 B / 3,808 B (59.6%)`, Version `3`, SHA-256 `baee55ed142fe1cc`
- `ota.bin`: `7,707 B`, Identity `FM-1_920`
- Register-Isolation: `ok register access: hal/ only (src/, loader/ clean)` · `mmio_check(): []`
- `.ram_text`: `1,103 insns, no calls`
- `.rhot`: `2,917 insns from 0x1c00da4, 0 calls through a register, none direct out of RAMTEXT` (1-Core: `2,910 insns, 0 calls`)
- `usb.c` & `ota.c`: **0 Zeilen geändert!**
- Web-Installer & Studio Companion: unter `build/site/` für **`TinyOS 5.2`** neu generiert (`firmware/tinyos-5.2.fwsc` `676,628 B`, `webapp/installer/index.html` `258,316 B`, `webapp/studio/index.html` `50,072 B`).

---

## 2. Speicher-Entwicklung (`4.2 → 5.0 → 5.1 → 5.2`, Dual-Core)

| Region | Limit | M4.2 | M5.0 | M5.1 | M5.2 (Final) | Frei in M5.2 |
|---|---:|---:|---:|---:|---:|---:|
| **XIP** | `573,440 B` | `80,576 B` (14.1%) | `86,648 B` (15.1%) | `88,188 B` (15.4%) | **`92,224 B`** (16.1%) | **`481,216 B`** |
| **RAM** | `98,304 B` | `38,524 B` (39.2%) | `41,660 B` (42.4%) | `41,748 B` (42.5%) | **`75,108 B`** (76.4%) | **`23,196 B`** |
| **POOL** | `344,064 B` | `319,488 B` (92.9%) | `319,488 B` (92.9%) | `319,488 B` (92.9%) | **`319,488 B`** (92.9%) | **`24,576 B`** *(+0 B!)* |
| **RAMTEXT** | `24,576 B` | `9,804 B` (39.9%) | `11,084 B` (45.1%) | `11,032 B` (44.9%) | **`12,076 B`** (49.1%) | **`12,500 B`** *(Gate ≥ 6 KiB)* |
| **NOINIT** | `15,664 B` | `228 B` (1.5%) | `228 B` (1.5%) | `228 B` (1.5%) | **`228 B`** (1.5%) | `15,436 B` |
| **RES** | `49,088 B` | `15,296 B` (31.2%) | `15,296 B` (31.2%) | `15,296 B` (31.2%) | **`15,296 B`** (31.2%) | `33,792 B` |
| **RES2** | `16,320 B` | `1,640 B` (10.0%) | `1,640 B` (10.0%) | `1,640 B` (10.0%) | **`1,640 B`** (10.0%) | `14,680 B` |

*Hinweis RAM M5.2:* Das Plus von `+33,360 B` stammt fast vollständig vom neuen **SP-404 Stereo-Ringpuffer** `tc_perf_buf[2][8192]` (`32,768 B` in `.bss`), wodurch **`.pool` komplett unberührt** bleibt (`24,576 B` frei).

**1-Core M5.2:** XIP `91,080 B` (15.9%), RAM `72,624 B` (73.9%), POOL `319,488 B` (92.9%), RAMTEXT `12,060 B` (49.1%).

---

## 3. Verifiziertes Flash-Layout & Isoliertes Studio-SysEx-Protokoll

**Flash-Song-Slots (`firmware/src/tinycloud/tc_song.c`, geprüft gegen `firmware/hal/fm1_flash_map.h`):**
- `FL_DATA` (App-Store, `_Static_assert(FL_STORE_OK(0xC8000u, 0x10000u))`): `0x9F000..0xDC000`
  - `Song 1`: `0xC8000..0xCBFFF` (16 KiB) · `Song 2`: `0xCC000..0xCFFFF` (16 KiB)
  - `Song 3`: `0xD0000..0xD3FFF` (16 KiB) · `Song 4`: `0xD4000..0xD7FFF` (16 KiB)
  - Reserve: `0xD8000..0xDBFFF` (16 KiB frei vor `FL_RES2`).
- `FL_RES` (`0x93000..0x9F000`), `FL_RES2` (`0xDC000..0xE0000`), `FL_OTA` (`0xE0000..0xE5000`), `OBJ_SETTINGS` (`0xFC000..0xFDFFF`) bleiben unangetastet.

**Studio-SysEx (`firmware/src/tinycloud/tc_studio.c`, vor `ota_service()` abgezweigt):**
- Rahmen: `F0 00 54 43 <cmd> <body...> <xor7> F7` (8→7-LSB-Packung identisch zu `ota_pack7`/`ota_unpack7`).
- M-UPGRADE OTA (`0x00 0x59 ...`), `0x7F` und `0x7D` werden **nicht** angefasst.
- Befehle: `0x01/0x41 GET_STATE` (32 B), `0x02/0x42 GET_USER_GROOVE` (48 Steps), `0x03/0x43 SET_USER_GROOVE` (RAM/Flash), `0x04/0x44 GET_SONG_INFO` (4×5 B), `0x05/0x45 GET_SONG_CHUNK` (64 B/Chunk), `0x06/0x46 SET_SONG_BEGIN` (Fade-Safe Erase), `0x07/0x47 SET_SONG_CHUNK`, `0x08/0x48 SET_SONG_END` (CRC32 + `tc_song_scan()`).

---

## 4. Echte Messwerte: Host-C DSP Audio Audit (`CI 52349990417`, `8/8 ALL PASS`)

| Check | Messwert (`TinyOS 5.2`) | Ziel | Status |
|---|---|---|---|
| **`[1]` 24 Instrumente Loudness** | RMS **`[-21.14 .. -20.94] dB`** (**Spread `0.20 dB`**, max. Peak `14,844`, `\|DC\| ≤ 3.0`) | `-21.0 ±0.8 dB`, `< 32700`, `\|DC\| < 32` | PASS |
| **`[2]` Stimmung (`A3 / A4`)** | `FELT +1.1 / +0.1 ct` · `VIBRA +0.7 / -0.7 ct` · `VOX -0.4 / +3.8 ct` | `±10.0 ct` | PASS |
| **`[3]` Dry-Gate Stille** | Tail-Peak **`1`** (`CLOUD=0, HALL=0, DELAY=OFF`) | `≤ 2` | PASS |
| **`[4]` `FREEZE 5s` Stabilität** | **`peak=8006`, `final_rms=-28.28 dB`, `drift=-1.88 dB`** | `-34..-14 dB` | PASS |
| **`[5]` Delay & Auto-Sub** | `DOT 1/8` (`CLOUD=0, HALL=0`): `echo_tail_peak=3204` · Sub: `-20.01 → -18.17 dB` (`peak=8856`) | `> 64`, ohne Clip | PASS |
| **`[6]` Macro-Sweep Zipper** | `max_diff=1615`, `peak=9349` (`COLOR/CLOUD 0→100 %`) | `< 5000` | PASS |
| **`[7]` Groove (70%) + Akkord** | `02 UK GARAGE`: `peak=12543, -20.66 dB, dc=+1.7` · `03 HOUSE 4x4`: `peak=12606, -20.15 dB, dc=+1.6` | `-24..-16 dB` | PASS |
| **`[8]` SP-404 `PERF` (alle 7 Pads)** | `OFF 9037/-6.0` · `1/8 9051/+12.8` · `1/16 8244/-22.6` · `HLF 6139/+25.3` · `REV 8928/-8.6` · `ISO 12017/+11.5` · `LFI 13983/+1.1` · `BRK 6495/-11.2` | `< 32700`, `\|DC\| < 64` | PASS |

*`VOX`-Einzelwerte (Check `[1]`):* `21 ACTUAL VOX` `12859 / +0.8 / -20.97 dB / trim=253` · `22 BREATH CHOP` `11286 / +1.7 / -21.01 dB / trim=212` · `23 BURIAL HUM` `10869 / +3.0 / -20.98 dB / trim=291` · `24 SKY FORMANT` `11275 / +1.3 / -20.94 dB / trim=213`.

---

## 5. 5-Minuten-Hardware-Test-Checkliste

1. **Install & Boot:** `build/site/webapp/installer/index.html` → `TinyOS_5.2_Ultimate.fwsc` flashen → Splash zeigt `TINYOS / 5.2`.
2. **Sound & `SCALE LOCK`:** `PRESETS` `21..24` (`ACTUAL VOX` mit `DOT 1/8`) testen; `Hold GLO → ARP` schaltet `SCALE LOCK: WHITE` (weiße Tasten = `I..vii`, LEDs zeigen Grundton hell).
3. **Groove, Fills & Stem-Mutes:** `GLO` → `K1` auf `01..09 USER`, `ALGORITHM` = `FILL:4B` → `PLAY` → auf Bar 4 kommt der Turnaround-Fill; `FX/SEL/ENV/LFO` muten `BASE/DUBS/DRMS/ARP` klickfrei.
4. **SP-404 `PERF`-Deck:** `SEQ` kurz antippen → `F3..B3` gedrückt halten (`1/8`, `1/16`, `HLF`, `REV`, `ISO`, `LFI`, `BRK`). `SEQ` halten = `BUILD`-Riser.
5. **Studio Companion:** `build/site/webapp/studio/index.html` in Chrome/Edge öffnen → `Sync State` liest FW `5.2`, Batterie, BPM & 4 Flash-Songs; `09 USER` Pattern editieren → `Save to Flash` → Song `1` als `.tinyos.json` exportieren & verifizieren.
