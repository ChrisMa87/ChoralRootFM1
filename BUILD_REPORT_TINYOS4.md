# TinyOS 4.2 — Build-, Audit- & Meilenstein-Report (`feat/tinyos-4-studio`)

> **Ziel-Hardware:** M-VAVE FM-1 (JieLi AC791N / WL82, `pi32v2` Dual-Core, reine Fixed-Point-DSP ohne FPU) · **Identity:** `FM-1_920` · **Branch:** `feat/tinyos-4-studio` (ab `4ea80aa` / `TinyOS 3.5.1`).

---

## 1. Commit- & Meilenstein-Log (`build/milestones/`)

| Meilenstein | Commit(s) | CI Run | Dual-Core `.fwsc` (SHA-256) | 1-Core `.fwsc` (SHA-256) |
|---|---|---|---|---|
| **M4.0** (`4.0`) | `034b0e0`, `6642ae9` | `52332211371` (PASS, 75 s) | `TinyOS_4.0_MultiTimbral.fwsc`<br>`22cbfceb6eeaba9ff92fd8a3eee9fa1f4ee395d1ee0f9ef886fde10db370d7d5` | `TinyOS_4.0_MultiTimbral-1core.fwsc`<br>`276741b34211e71343d86ea2c85e7c170691a8e01f653c468615eeb9296af3c7` |
| **M4.1** (`4.1`) | `6bf74c8`, `8c86d92` | `52333208580` (PASS, 60 s) | `TinyOS_4.1_Groove.fwsc`<br>`dbe11766308183f4e04eb4303f6b1d4b47132aec2141aec034b118da8ffca8fe` | `TinyOS_4.1_Groove-1core.fwsc`<br>`6b2dbc6f7b21c28a553b4b27860ac7c1045d5b03167e69ef9213ee9d7acd98c0` |
| **M4.2** (`4.2`) | `d2d335d` | `52333964289` (PASS, 48 s) | `TinyOS_4.2_Ultimate.fwsc`<br>`5ed4321b787740b707cfb68d272c777717e3f8a626386e47381a25fb593a94ee` | `TinyOS_4.2_Ultimate-1core.fwsc`<br>`11727d610eae5d6ff4cb605d78cce88c69c5276769d2e21c5d46fceda7b64a25` |

**Weitere SHA-256 (`TinyOS 4.2` app.bin):**
- `TinyOS_4.2_Ultimate-app.bin`: `48eefbafeeeb2467c180163928c589d20931545e49898dc5fff64ef423279fb4`
- `TinyOS_4.2_Ultimate-1core-app.bin`: `c726f1cef1fa96d557e02e649288b4ce358e4f36886f57a74dac806b1139871e`

**Unveränderte Safety-/Flashing-Komponenten (alle Runs):**
- Boot-Stub (`stub.lock`): `2,268 B / 3,808 B (59.6%)`, Version `3`, SHA-256 `baee55ed142fe1cc`
- Update-Loader (`ota.bin`): `7,707 B`, Identity `FM-1_920`
- Register-Isolation: `ok register access: hal/ only (src/, loader/ clean)`
- `mmio_check()`: `[]` (0 Verstöße)
- `.rhot` (`4.2`): `2,154 insns from 0x1c00da4, 0 calls through a register, none direct out of RAMTEXT`
- Branding-Check: `0` Treffer für `OP-1|OP1|ChoralRoot` in UI/Code/Doku/`web/site/index.html` (einzige Ausnahme: GitHub-Repo-URL `ChrisMa87/ChoralRootFM1`)
- Lokaler Web-Installer: neu gebaut unter `build/site/` mit `firmware/tinyos-4.2.fwsc` (`676,628 B`, `FM-1_920`).

---

## 2. Speicher-Entwicklung (`3.5.1 → 4.2`, Dual-Core)

| Region | Limit | M3.5.1 | M4.0 | M4.1 | M4.2 | Frei in M4.2 |
|---|---:|---:|---:|---:|---:|---:|
| **XIP** | `573,440 B` | `73,760 B` (12.9%) | `74,916 B` (13.1%) | `79,096 B` (13.8%) | **`80,576 B`** (14.1%) | **`492,864 B`** |
| **RAM** | `98,304 B` | `38,012 B` (38.7%) | `38,284 B` (38.9%) | `38,476 B` (39.1%) | **`38,524 B`** (39.2%) | **`59,780 B`** |
| **POOL** | `344,064 B` | `319,488 B` (92.9%) | `319,488 B` (92.9%) | `319,488 B` (92.9%) | **`319,488 B`** (92.9%) | **`24,576 B`** *(+0 B!)* |
| **RAMTEXT** | `24,576 B` | `9,040 B` (36.8%) | `9,284 B` (37.8%) | `9,804 B` (39.9%) | **`9,804 B`** (39.9%) | **`14,772 B`** *(Ziel ≥ 8 KiB)* |
| **NOINIT** | `15,664 B` | `228 B` (1.5%) | `228 B` (1.5%) | `228 B` (1.5%) | **`228 B`** (1.5%) | `15,436 B` |
| **RES** | `49,088 B` | `13,248 B` (27.0%) | `15,296 B` (31.2%) | `15,296 B` (31.2%) | **`15,296 B`** (31.2%) | **`33,792 B`** *(16 WTs + Hann)* |
| **RES2** | `16,320 B` | `1,640 B` (10.0%) | `1,640 B` (10.0%) | `1,640 B` (10.0%) | **`1,640 B`** (10.0%) | `14,680 B` |

**1-Core M4.2:** `.text 69,672 B`, `.ram_text 9,684 B`, `.c1_text 120 B` (`RAMTEXT 9,804/24,576`), `.data 36 B`, `.bss 35,972 B`; **XIP `79,512 B` (13.9%)**, **RAM `36,008 B` (36.6%)**, **POOL `319,488 B` (92.9%)**, **RES `15,296 B` (31.2%)**.

---

## 3. Echte Messwerte: Host-C DSP Audio Audit (`CI 52333964289`, `ALL PASS`)

`tools/tc_dsp_audit.c` kompiliert die echten Produktionsmodule (`tc_tables.h`, `tc_worlds.h`, `tc_clock.c`, `tc_synth.c`, `tc_looper.c`, `tc_arp.c`, `tc_groove.c`, `tc_cloud.c`) mit `gcc -O2`:

| # | Instrument | PEAK | DC | RMS (dB) | `trim_q8` |
|---|---|---:|---:|---:|---:|
| 01 | FELT PIANO | `2055` | `+1.3` | `-33.19` | `362` |
| 02 | REED RHODES | `2404` | `+1.4` | `-33.02` | `157` |
| 03 | WARM WURLI | `2312` | `+1.4` | `-33.03` | `174` |
| 04 | MELLO FLUTE | `2650` | `+1.3` | `-33.01` | `225` |
| 05 | PUMP ORGAN | `3306` | `+1.4` | `-33.00` | `263` |
| 06 | NYLON HARP | `2241` | `+1.2` | `-33.17` | `392` |
| 07 | KALIMBA BOX | `3045` | `+1.3` | `-33.00` | `408` |
| 08 | MICRO MOSAIC | `2239` | `+1.4` | `-33.01` | `433` |
| 09 | VIBRA TREM | `2431` | `+1.3` | `-32.99` | `439` |
| 10 | HANG DRUM | `2944` | `+1.4` | `-33.00` | `433` |
| 11 | TAPE SWARM | `3534` | `+1.4` | `-33.02` | `342` |
| 12 | CHOIR MIST | `3156` | `+1.3` | `-33.01` | `364` |
| 13 | TAPE STRINGS | `3630` | `+1.4` | `-33.01` | `531` |
| 14 | VINYL ORGAN | `3720` | `+1.3` | `-33.01` | `291` |
| 15 | DRONE GLASS | `2731` | `+1.3` | `-33.04` | `212` |
| 16 | DEEP PULSE | `2939` | `+1.3` | `-33.04` | `201` |
| 17 | REESE WARM | `3010` | `+1.4` | `-33.03` | `346` |
| 18 | LOFI LEAD | `3031` | `+1.3` | `-33.02` | `385` |
| 19 | FLUTE LEAD | `2652` | `+1.3` | `-33.01` | `234` |
| 20 | BOWED CELLO | `3186` | `+1.3` | `-33.03` | `271` |

| Audit-Kriterium | Messwert (`TinyOS 4.2`) | Ziel | Status |
|---|---|---|---|
| **Lautstärke-Spread (20 Inst.)** | **`0.20 dB`** (`-33.19 .. -32.99 dB`) | `≤ 6.00 dB` | PASS |
| **Dry-Gate Stille (`CLOUD=0, HALL=0`)** | Tail-Peak **`1`** | `< 16` | PASS |
| **FREEZE 5 s Stabilität** | `peak=1560`, `drift=-211.61 dB` | `≤ +3.0 dB` | PASS |
| **Stimmung A4 `FELT PIANO`** | **`440.07 Hz`** (`+0.3 cents`) | `±15.0 ct` | PASS |
| **Stimmung A4 `NYLON HARP`** | **`440.18 Hz`** (`+0.7 cents`) | `±15.0 ct` | PASS |
| **Stimmung A4 `VIBRA TREM`** | **`440.40 Hz`** (`+1.6 cents`) | `±15.0 ct` | PASS |
| **Stimmung A4 `HANG DRUM`** | **`440.59 Hz`** (`+2.3 cents`) | `±15.0 ct` | PASS |
| **Multi-Timbral (`01` Loop + `16` Live)** | `peak=2786`, `dc=+1.3` | `< 32700`, `|DC|<64` | PASS |
| **Groove `02 UK GARAGE` + Synth + Pump** | `peak=10716`, `dc=+1.3` | `< 32700`, `|DC|<64` | PASS |
| **Groove `03 HOUSE 4x4` + Synth + Pump** | `peak=11853`, `dc=+0.9` | `< 32700`, `|DC|<64` | PASS |
| **Master Tilt `WARM` (~1.0 kHz)** | `peak=1199`, `dc=-1.6` | `< 32700`, `|DC|<64` | PASS |
| **Master Tilt `AIR` (~1.0 kHz)** | `peak=1183`, `dc=+0.2` | `< 32700`, `|DC|<64` | PASS |

---

## 4. Akku-HAL-Verifikation (`M4.2`)
- Geprüft in `firmware/hal/fm1_adc.h` & `firmware/hal/fm1_input.h`: `FM1_ADC_BATT` (`PB1`, Kanal 3) wird bereits konflikt- und ISR-frei in `fm1_input_tick()` nach `fm1_an.bvalid` / `fm1_an.batt` abgetastet.
- `tc_battery_poll()` liest im Main-Loop maximal `1×/s` per sanftem IIR (0 Audio-ISR-Last) und speist das 4-Balken-Symbol im Header (`x=222..237`, Schwellen `591 / 561 / 531 / 505`, rot unter `505`).

---

## 5. Kurze 5-Minuten-Hardware-Test-Checkliste
1. **Install & Boot:** `build/site/webapp/installer/index.html` öffnen → `TinyOS_4.2_Ultimate.fwsc` flashen → Splash `TINYOS` / `4.2` + Akku-Icon oben rechts prüfen.
2. **Multi-Timbral Looper:** Mit `01 FELT PIANO` (`TRIAD`) 2 Takte auf `REC` einspielen → `PRESETS` auf `16 DEEP PULSE` drehen → Akkorde bleiben `FELT PIANO`, Bass spielt live darüber!
3. **Pocket Groove & Swing:** Kurz-Tap `GLO` → `K1` auf `02 UK GARAGE`, `K2` auf `128`, `K3` Swing `58` → `PLAY` → Punchy Drums hinter `PUMP`. MPC-Clock anschließen → Groove mutet automatisch!
4. **DAY / DUSK & Master-Tilt:** `Hold GLO` → `FX` schaltet zwischen hellem Keramik-`DAY` und ruhigem Nacht-`DUSK` um; `SEL` schaltet `WARM / STUDIO / AIR` → `Hold SAVE` speichert dauerhaft.
5. **Scenes `A–D`:** `SAVE` → `C4 / D4 / E4 / F4` testen (`A · CLN TRIAD`, `B · TINY GRV`, `C · GRG DROP`, `D · NGHT MST`) — 1-Takt-Morph + Beat-Wechsel beobachten.
