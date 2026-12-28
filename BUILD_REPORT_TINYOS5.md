# TinyOS 5.1 — Build-, Audit- & Flash-Report (`feat/tinyos-5-studio`)

> **Ziel-Hardware:** M-VAVE FM-1 (AC791N / WL82, `pi32v2` Dual-Core, reine Fixed-Point-DSP ohne FPU) · **Identity:** `FM-1_920` · **Branch:** `feat/tinyos-5-studio` (ab `68b50d1` / `TinyOS 4.2`).

---

## 1. Meilensteine & SHA-256-Archiv (`build/milestones/`)

| Meilenstein | Commit(s) | CI Run | Dual-Core `.fwsc` (SHA-256) | 1-Core `.fwsc` (SHA-256) |
|---|---|---|---|---|
| **M5.0** (`5.0`) | `26c24f8`, `432ea00` | `52345985542` (PASS, 70 s) | `TinyOS_5.0_VoxDelay.fwsc`<br>`3427d7ba7d41a88d9bb363cd0e2c102dc0114185327be5ed3a1898b2004547e7` | `TinyOS_5.0_VoxDelay-1core.fwsc`<br>`dd2896a0a9c94bb512248ba45f4d5e335661fbc8f1834a5027ceb37f61b284ed` |
| **M5.1** (`5.1`) | `694783d` | `52346585253` (PASS, 114 s) | `TinyOS_5.1_Masterpiece.fwsc`<br>`006e1c4bb1083e7a7a09b5189b7de10e9260eda1607fe059738eb77acfd4b50c` | `TinyOS_5.1_Masterpiece-1core.fwsc`<br>`8616c25734ea5e86b81400c549504c9a658f4ee7f43b44310e2bc57f9724db92` |

**Unveränderte Safety-/Flashing-Komponenten:**
- `stub.lock`: `2,268 B / 3,808 B (59.6%)`, Version `3`, SHA-256 `baee55ed142fe1cc`
- `ota.bin`: `7,707 B`, Identity `FM-1_920`
- Register-Isolation: `ok register access: hal/ only (src/, loader/ clean)` · `mmio_check(): []`
- `.rhot`: `2,469 insns from 0x1c00da4, 0 calls through a register, none direct out of RAMTEXT`
- Web-Installer: aktualisiert unter `build/site/` für **`TinyOS 5.1`** (`676,628 B`, `FM-1_920`).

---

## 2. Speicher-Entwicklung (`4.2 → 5.0 → 5.1`, Dual-Core)

| Region | Limit | M4.2 | M5.0 | M5.1 | Frei in M5.1 |
|---|---:|---:|---:|---:|---:|
| **XIP** | `573,440 B` | `80,576 B` (14.1%) | `82,860 B` (14.4%) | **`86,148 B`** (15.0%) | **`487,292 B`** |
| **RAM** | `98,304 B` | `38,524 B` (39.2%) | `38,540 B` (39.2%) | **`41,644 B`** (42.4%) | **`56,660 B`** |
| **POOL** | `344,064 B` | `319,488 B` (92.9%) | `319,488 B` (92.9%) | **`319,488 B`** (92.9%) | **`24,576 B`** *(+0 B!)* |
| **RAMTEXT** | `24,576 B` | `9,804 B` (39.9%) | `10,696 B` (43.5%) | **`10,696 B`** (43.5%) | **`13,880 B`** *(Ziel ≥ 8 KiB)* |
| **NOINIT** | `15,664 B` | `228 B` (1.5%) | `228 B` (1.5%) | **`228 B`** (1.5%) | `15,436 B` |
| **RES** | `49,088 B` | `15,296 B` (31.2%) | `15,296 B` (31.2%) | **`15,296 B`** (31.2%) | `33,792 B` |
| **RES2** | `16,320 B` | `1,640 B` (10.0%) | `1,640 B` (10.0%) | **`1,640 B`** (10.0%) | `14,680 B` |

**1-Core M5.1:** XIP `86,080 B` (15.0%), RAM `39,144 B` (39.8%), POOL `319,488 B` (92.9%), RAMTEXT `10,696 B` (43.5%).

---

## 3. Verifiziertes Flash-Layout für 4 Song-Projekte (`firmware/src/tinycloud/tc_song.c`)
Geprüft gegen `firmware/hal/fm1_flash_map.h` (`_Static_assert(FL_STORE_OK(0xC8000u, 0x10000u))`):
- `FL_RES`: `0x93000..0x9F000` (unangetastet)
- `FL_DATA` (App-Store, `FL_STORE_OK`): `0x9F000..0xDC000` (61 × 4-KiB-Sektoren)
  - **`Song 1`**: `0xC8000..0xCBFFF` (16 KiB)
  - **`Song 2`**: `0xCC000..0xCFFFF` (16 KiB)
  - **`Song 3`**: `0xD0000..0xD3FFF` (16 KiB)
  - **`Song 4`**: `0xD4000..0xD7FFF` (16 KiB)
  - Frei: `0xD8000..0xDBFFF` (16 KiB Reserve vor `FL_RES2`)
- `FL_RES2`: `0xDC000..0xE0000` (unangetastet) · `FL_OTA`: `0xE0000..0xE5000` (unangetastet) · `OBJ_SETTINGS`: `0xFC000..0xFDFFF` (unangetastet).
- Pro Song max. `256 B (Hdr) + meta + 2 × 768 × 8 B (Loop A/B) = ~12.6 KiB <= 16 KiB`, atomarer 32-B-Commit-Header mit `CRC-32` wird **zuletzt** geschrieben; `tc_song_load()` prüft die komplette CRC vor dem Anfassen des Live-Zustands.

---

## 4. Echte Messwerte: Host-C DSP Audio Audit (`CI 52346585253`, `ALL PASS`)

- **24 Instrumente (`01..24`, inkl. 4 `VOX`):** RMS **`[-21.14 .. -20.95] dB`** (**Spread `0.19 dB`**!), Max-Peak `14,950` (`21 ACTUAL VOX`), `|DC| <= 2.9`.
- **Neue `VOX`-Kalibrierung:** `21 ACTUAL VOX` `peak=14950, dc=-0.0, -21.02 dB, trim=332` · `22 BREATH CHOP` `peak=10702, dc=+1.9, -20.96 dB, trim=218` · `23 BURIAL HUM` `peak=11150, dc=+2.9, -21.00 dB, trim=311` · `24 SKY FORMANT` `peak=13395, dc=-0.5, -21.01 dB, trim=336`.

| Audit-Test | Messwert (`TinyOS 5.1`) | Ziel | Status |
|---|---|---|---|
| **Dry-Gate Stille (`CLOUD=0, HALL=0, DLY=OFF`)** | Tail-Peak **`1`** | `< 16` | PASS |
| **`FREEZE 5s` Stabilität (`CLOUD=80%`)** | **`peak=6662`, `final_rms=-33.71 dB`, `drift=-3.56 dB`** | `-40..-12 dB`, `≤ +3.0 dB` | PASS |
| **A4-Stimmung (`KS` & `Modal`)** | `FELT +0.5 ct`, `HARP +0.1 ct`, `VIBRA +1.2 ct`, `HANG +1.9 ct` | `±15.0 ct` | PASS |
| **Multi-Timbral (`01` Loop + `16` Live)** | `peak=8432`, `dc=+4.7` | `< 32700` | PASS |
| **Groove `02 UK GARAGE` (70%) + 3-Ton-Akkord** | `peak=13406`, **`rms=-20.17 dB`**, `dc=+2.6` | ausgewogen | PASS |
| **Groove `03 HOUSE 4x4` (70%) + 3-Ton-Akkord** | `peak=12861`, **`rms=-21.40 dB`**, `dc=+2.6` | ausgewogen | PASS |
| **Master Tilt `WARM` / `AIR`** | `peak=4816` (`dc=-9.2`) / `peak=5028` (`dc=-4.7`) | `< 32700` | PASS |
| **Delay `DOT 1/8` (`CLOUD=0, HALL=0`)** | **`echo_tail_peak=1878`** | `> 64` | PASS |
| **Smart Auto-Sub (`TRIAD + -1 OCT`)** | **`peak=9471`, `dc=-19.8`** | `< 32700` | PASS |

---

## 5. Kurze 5-Minuten-Hardware-Test-Checkliste
1. **Install & Boot:** `build/site/webapp/installer/index.html` → `TinyOS_5.1_Masterpiece.fwsc` flashen → Splash `TINYOS / 5.1`.
2. **`VOX` & Delay:** `PRESETS` `21..24` spielen (`21 ACTUAL VOX` hat ab Werk `DOT 1/8`). `EDIT` → `ALGORITHM` (`DELAY`) / `SELECT` (`AUTO-SUB -1 OCT`).
3. **`FREEZE` Check:** Ton auf `15 DRONE GLASS` (`CLOUD 80%`) halten → `FX` (`FRZ`) drücken → schwebt stabil endlos weiter.
4. **Overdub-Undo & Stem-Mutes:** Akkord auf `REC` aufnehmen → Overdub drüberspielen → `1× Hold REC` = `UNDO TAKE` (Grundakkord bleibt!). `GLO` → `FX/SEL/ENV/LFO` muten `BASE / DUBS / DRMS / ARP`.
5. **Song Projects:** `SAVE` → `PRESETS` (`SNG 1..4`) → `Hold SAVE` speichert → neu booten → `SAVE` → `PLAY` lädt komplett inkl. Loops!
