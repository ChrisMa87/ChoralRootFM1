# TinyOS 3.3 — Build- & Meilenstein-Report (`feat/tinyos-3-cloud`)

> **Ziel-Hardware:** M-VAVE FM-1 (AC791N / WL82, `pi32v2` Dual-Core, reine Fixed-Point-DSP ohne FPU) · **Identity:** `FM-1_920` · **Design:** Daylight Ceramic Studio (`#F4F0E8`).

---

## 1. Meilenstein-Log & SHA-256-Archiv (`build/milestones/`)

| Meilenstein | Commit | CI Run | Dual-Core `.fwsc` (SHA-256) | 1-Core `.fwsc` (SHA-256) |
|---|---|---|---|---|
| **M3.0** (`3.0-cloud`) | `f3b954c` | `52289157732` (PASS, 53 s) | `TinyOS_3.0_Cloud.fwsc`<br>`82f5d7877a629371a1a83a8739e716496007317a9af9089503f5c6ee5636a25c` | `TinyOS_3.0_Cloud-1core.fwsc`<br>`bdbe7f59c57d7f9053977a523a34ca283338d5b4b56bd39e262f32cac3ae1558` |
| **M3.1** (`3.1-soul`) | `b825f8c` | `52309994294` (PASS, 53 s) | `TinyOS_3.1_SoundSoul.fwsc`<br>`bafb50c181f9a4ba0ef878ba710b579287f3ece8fceff72b40ad90a10eea3f91` | `TinyOS_3.1_SoundSoul-1core.fwsc`<br>`93e93ed40623dca7d829667b048ead2f796472110bd06226977033072dbd5f54` |
| **M3.2** (`3.2-flow`) | `59bb9ae` | `52310504048` (PASS, 47 s) | `TinyOS_3.2_LiveFlow.fwsc`<br>`aa8e12e1d471eb635b579ea84cc300d01f0ac2061668bbe3a09f3095ad0c8c23` | `TinyOS_3.2_LiveFlow-1core.fwsc`<br>`bdab7cc542969d27e2cbfdf84c8133b706540387012663376fc5b35a257c020e` |
| **M3.3** (`3.3`) | `ec62e94` | `52310926310` (PASS, 40 s) | `TinyOS_3.3_Studio.fwsc`<br>`c960e472314300b9d92f823c4d1012a45e18d6334fc560e8b5fc2d2fcb177330` | `TinyOS_3.3_Studio-1core.fwsc`<br>`64f48a308405d172a0022f62c0cca453f0219cd780a3d4d8b5638605d9451360` |

**Unveränderte Safety-/Flashing-Komponenten (alle 4 Runs):**
- Boot-Stub (`stub.lock`): `2,268 B / 3,808 B (59.6%)`, Version `3`, SHA-256 `baee55ed142fe1cc`
- Update-Loader (`ota.bin`): `7,707 B`, Identity `FM-1_920`
- Register-Isolation: `ok register access: hal/ only (src/, loader/ clean)`
- `.ram_text`: `1,103 insns, no calls` · `.rhot`: `1,132 insns from 0x1c00da4, 0 calls through a register, none direct out of RAMTEXT`

---

## 2. Speicher-Entwicklung (Dual-Core)

| Region | Limit | M3.0 | M3.1 | M3.2 | M3.3 | Frei in M3.3 |
|---|---:|---:|---:|---:|---:|---:|
| **XIP** | `573,440 B` | `56,372 B` (9.8%) | `60,892 B` (10.6%) | `65,196 B` (11.4%) | **`66,292 B`** (11.6%) | **`507,148 B`** |
| **RAM** (`.data+.bss`) | `98,304 B` | `19,500 B` (19.8%) | `19,916 B` (20.3%) | `24,652 B` (25.1%) | **`24,796 B`** (25.2%) | **`73,508 B`** |
| **POOL** | `344,064 B` | `301,056 B` (87.5%) | `319,488 B` (92.9%) | `319,488 B` (92.9%) | **`319,488 B`** (92.9%) | **`24,576 B`** *(Gate ≥ 8 KiB)* |
| **RAMTEXT** | `24,576 B` | `3,608 B` (14.7%) | `6,812 B` (27.7%) | `6,816 B` (27.7%) | **`6,816 B`** (27.7%) | **`17,760 B`** *(Gate ≥ 512 B)* |
| **NOINIT** | `15,664 B` | `228 B` (1.5%) | `228 B` (1.5%) | `228 B` (1.5%) | **`228 B`** (1.5%) | `15,436 B` |
| **RES** | `49,088 B` | `7,104 B` (14.5%) | `7,104 B` (14.5%) | `7,104 B` (14.5%) | **`7,104 B`** (14.5%) | `41,984 B` |
| **RES2** | `16,320 B` | `1,640 B` (10.0%) | `1,640 B` (10.0%) | `1,640 B` (10.0%) | **`1,640 B`** (10.0%) | `14,680 B` |

**1-Core M3.3:** XIP `65,612 B` (11.4%), RAM `22,312 B` (22.7%), POOL `319,488 B` (92.9%), RAMTEXT `6,812 B` (27.7%).

---

## 3. Wichtige Architektur- & DSP-Optimierungen
- **RAMTEXT Hot Loops (`.rhot.tc`):** Beide heißen Inner-Loops (`tc_synth_render_hot` auf Core 0, `tc_cloud_dsp_hot` auf Core 1) laufen direkt aus SRAM (`0x01C00DA4`, **0 Calls nach XIP**, **0 Divisionen**, Aufruf über `FM1_FAR()`).
- **22,05-kHz Stereo-Speicherbudget (`.pool`):** `262,144 B` (3-s-Stereo-Cloud) + `2,048 B` (2 Pre-Diffuser-Allpasses) + `24,576 B` (4-Line-Hadamard-FDN-Studio-Hall mit LFO-Modulation) + `30,720 B` (`240×64` Display-Canvas) = `319,488 B` (**24 KiB Reserve**).
- **Gain-Staging & Schutz:** 8-stimmiger Dual-Layer-Mix mit musikalischem Voice-Stealing (schützt `TC_SRC_LOOP` & Bass-Fundament), Q15-Peak-Limiter (schneller Attack, ~60-ms-Release) + kubischem Soft-Clipper am Master-Ausgang + klickfreiem `save_fade_q15`-Ramp um Flash-Saves.
- **Daylight Ceramic Studio UI:** Heller Papier-/Keramik-Canvas (`#F4F0E8`), konzentrische *Living Sound Aura*, 5-Strip-Rendering (`<= 64 px`) mit ruhiger ~28-Hz-Refresh-Rate (kein SPI-DMA-Druck auf Audio-ISRs).
- **Lokaler Web-Installer:** Aktualisiert unter `build/site/webapp/installer/index.html` mit `build/site/firmware/tinyos-3.3.fwsc` (`FM-1_920`).

---

## 4. 5-Minuten-Hardware-Test-Checkliste (FM-1 + MPC Sample)
1. **Flash & Boot:** `TinyOS_3.3_Studio.fwsc` über `build/site/webapp/installer/index.html` flashen → Boot-Splash `TINYOS` / `3.3` auf hellem Keramik-Canvas prüfen.
2. **MPC-Clock-Sync:** 3,5-mm-TRS-Kabel MPC OUT → FM-1 IN, MPC auf `92.5 BPM` → Sync-Pille springt auf grünes `92 EXT`, Beat-Punkt pulsiert stabil ohne Flackern; Kabel ziehen → nahtloser 1-s-Fallback auf `INT`.
3. **8 Welten & `EDIT` (`SCULPT`):** `PRESETS` 1→8 durchdrehen (`FELT CLOUD` … `DEEP PULSE`), `EDIT` öffnen, `LAYER`/`MALLET`/`HALL`/`TREM` testen, Aftertouch auf `F3..C5` drücken (Aura & Filter öffnen spürbar).
4. **Live-Flow:** `REC` → 2-Takt-Chord-Loop einspielen → `ALGORITHM` auf `SINGLE` stellen → live drüberspielen (kein Voice-Steal!); `ARP` (`ROLL`/`BROKEN`) testen; `SEQ` 2 Takte halten → auf „1“ loslassen (knackfreier Drop mit `PUMP`).
5. **Scenes `A–D` & Persist:** `SAVE` tippen → mit `C4/D4/E4/F4` 1-Takt-Smooth-Morph testen → `Hold SAVE` (klickfreier Flash-Save) → Aus-/Einschalten → gespeicherter Default & Scenes wieder da.
6. **CC-Automation:** Von der MPC `CC 12–15`, `CC 25` (Build-Riser), `CC 26` (Arp), `CC 27` (Scene A–D) testen.
