# TinyOS 3.5.1 — Build- & Meilenstein-Report (`feat/tinyos-3-cloud`)

> **Ziel-Hardware:** M-VAVE FM-1 (AC791N / WL82, `pi32v2` Dual-Core, reine Fixed-Point-DSP ohne FPU) · **Identity:** `FM-1_920` · **Design:** Daylight Ceramic Studio (`#F4F0E8`).

---

## 1. Meilenstein-Log & SHA-256-Archiv (`build/milestones/`)

| Meilenstein | Commit | CI Run | Dual-Core `.fwsc` (SHA-256) | 1-Core `.fwsc` (SHA-256) |
|---|---|---|---|---|
| **M3.0** (`3.0-cloud`) | `f3b954c` | `52289157732` (PASS, 53 s) | `TinyOS_3.0_Cloud.fwsc`<br>`82f5d7877a629371a1a83a8739e716496007317a9af9089503f5c6ee5636a25c` | `TinyOS_3.0_Cloud-1core.fwsc`<br>`bdbe7f59c57d7f9053977a523a34ca283338d5b4b56bd39e262f32cac3ae1558` |
| **M3.1** (`3.1-soul`) | `b825f8c` | `52309994294` (PASS, 53 s) | `TinyOS_3.1_SoundSoul.fwsc`<br>`bafb50c181f9a4ba0ef878ba710b579287f3ece8fceff72b40ad90a10eea3f91` | `TinyOS_3.1_SoundSoul-1core.fwsc`<br>`93e93ed40623dca7d829667b048ead2f796472110bd06226977033072dbd5f54` |
| **M3.2** (`3.2-flow`) | `59bb9ae` | `52310504048` (PASS, 47 s) | `TinyOS_3.2_LiveFlow.fwsc`<br>`aa8e12e1d471eb635b579ea84cc300d01f0ac2061668bbe3a09f3095ad0c8c23` | `TinyOS_3.2_LiveFlow-1core.fwsc`<br>`bdab7cc542969d27e2cbfdf84c8133b706540387012663376fc5b35a257c020e` |
| **M3.3** (`3.3`) | `ec62e94` | `52310926310` (PASS, 40 s) | `TinyOS_3.3_Studio.fwsc`<br>`c960e472314300b9d92f823c4d1012a45e18d6334fc560e8b5fc2d2fcb177330` | `TinyOS_3.3_Studio-1core.fwsc`<br>`64f48a308405d172a0022f62c0cca453f0219cd780a3d4d8b5638605d9451360` |
| **M3.4** (`3.4`) | `322dc8c` | `52321190699` (PASS, 53 s) | `TinyOS_3.4_Flow.fwsc`<br>`92f44cf47a33180ded5fec3d1dba8459ed613e3bade6d261f7bae7b311164976` | `TinyOS_3.4_Flow-1core.fwsc`<br>`fd17fd374006d1cadba9142db9b754d1ba23c4df0b345e3fba82ce3eb542295f` |
| **M3.5** (`3.5`) | `ec6eada` | `52322558532` (PASS, 70 s) | `TinyOS_3.5_Instruments.fwsc`<br>`322a96aba1f66e78035e59c8bc0a8228d1e2e175140c7e87f8bff320fc5a847c` | `TinyOS_3.5_Instruments-1core.fwsc`<br>`a6e86d6aa18cbacafb470ed870aca25ac44affdd773b2fb8e1d8dafdf8fcde45` |
| **M3.5.1** (`3.5.1`) | `b6c2615` | `52323380107` (PASS, 53 s) | `TinyOS_3.5.1_Playable.fwsc`<br>`191d1cc82101c1c5f33fdef9b8534da79bdabf7cb8ebdf8f2645024be0b11576` | `TinyOS_3.5.1_Playable-1core.fwsc`<br>`da9ab158fcf132fc8500ed372f28e63500ace30eb998abb9061bc224c33c57c6` |

**Unveränderte Safety-/Flashing-Komponenten (alle 7 Runs):**
- Boot-Stub (`stub.lock`): `2,268 B / 3,808 B (59.6%)`, Version `3`, SHA-256 `baee55ed142fe1cc`
- Update-Loader (`ota.bin`): `7,707 B`, Identity `FM-1_920`
- Register-Isolation: `ok register access: hal/ only (src/, loader/ clean)`
- `.ram_text`: `1,103 insns, no calls` · `.rhot` (M3.5.1): `1,916 insns from 0x1c00da4, 0 calls through a register, none direct out of RAMTEXT`

---

## 2. Speicher-Entwicklung (Dual-Core)

| Region | Limit | M3.0 | M3.1 | M3.2 | M3.3 | M3.4 | M3.5 | Frei in M3.5 |
|---|---:|---:|---:|---:|---:|---:|---:|---:|
| **XIP** | `573,440 B` | `56,372 B` | `60,892 B` | `65,196 B` | `66,292 B` | `70,292 B` | **`73,556 B`** (12.8%) | **`499,884 B`** |
| **RAM** | `98,304 B` | `19,500 B` | `19,916 B` | `24,652 B` | `24,796 B` | `29,516 B` | **`38,012 B`** (38.7%) | **`60,292 B`** |
| **POOL** | `344,064 B` | `301,056 B` | `319,488 B` | `319,488 B` | `319,488 B` | `319,488 B` | **`319,488 B`** (92.9%) | **`24,576 B`** *(+0 B!)* |
| **RAMTEXT** | `24,576 B` | `3,608 B` | `6,812 B` | `6,816 B` | `6,816 B` | `7,380 B` | **`9,044 B`** (36.8%) | **`15,532 B`** *(Ziel ≥ 6 KiB)* |
| **NOINIT** | `15,664 B` | `228 B` | `228 B` | `228 B` | `228 B` | `228 B` | **`228 B`** (1.5%) | `15,436 B` |
| **RES** | `49,088 B` | `7,104 B` | `7,104 B` | `7,104 B` | `7,104 B` | `7,104 B` | **`13,248 B`** (27.0%) | **`35,840 B`** *(+6,144 B WT)* |
| **RES2** | `16,320 B` | `1,640 B` | `1,640 B` | `1,640 B` | `1,640 B` | `1,640 B` | **`1,640 B`** (10.0%) | `14,680 B` |

**1-Core M3.5.1:** XIP `72,840 B` (12.7%), RAM `35,512 B` (36.1%), POOL `319,488 B` (92.9%), RAMTEXT `9,040 B` (36.8%), RES `13,248 B` (27.0%).
**Dual-Core M3.5.1:** XIP `73,760 B` (12.9%), RAM `38,012 B` (38.7%), POOL `319,488 B` (92.9%), RAMTEXT `9,040 B` (36.8%), RES `13,248 B` (27.0%), NOINIT `228 B` (1.5%), RES2 `1,640 B` (10.0%).

---

## 3. Neu in `TinyOS 3.5` (Boutique Sound Engine & 16 Instruments)
- **12 bandlimitierte 256-Sample-Wavetables (`tc_tables.h`, `6,144 B` in `.res`):** `WT_MELLO_FLUTE`, `WT_TAPE_STRINGS`, `WT_CHOIR_AAH`, `WT_CHOIR_OOH`, `WT_PUMP_ORGAN`, `WT_BOWED_CELLO`, `WT_GLASS_BOW`, `WT_TINE_BELL`, `WT_WARM_SAW`, `WT_HOLLOW_WOOD`, `WT_SOFT_BRASS`, `WT_REESE_GRIT` (Lanczos-geglättet, DC-frei, peak-normalisiert ±30000).
- **5 spezialisierte Q15/Q31-Topologien in `tc_synth.c` (alle heißen Loops in `.rhot.tc`, 0 Divisionen, 0 XIP-Calls):**
  1. **`TOPO_STRING_KS`** — Karplus-Strong mit Allpass-Fraktional-Tuning, `8 × 512 int16_t` (`8,192 B` in `.bss`, 0 B `.pool`), 22-kHz-Fallback unter 86,5 Hz.
  2. **`TOPO_TINE_EP`** — Grundton + 2 inharmonische Glockentöne (`2.76×`, `7.04×`), asymmetrischer Velocity-Röhren-Bark (`vel > 85`), echtes Stereo-Autopan-Tremolo.
  3. **`TOPO_WAVETABLE`** — Stufenloses 2-Tabellen-Morphing via `COLOR + AT`, Atem-/Bogen-Exciter, 2-Pol-SVF, Blasebalg- (`TC_AT_BELLOWS`) & Vibrato-Aftertouch (`TC_AT_VIBRATO`).
  4. **`TOPO_ANALOG_BLEP`** — 3-fach detuned Fixed-Point PolyBLEP Saw/PWM (`dt20/blep_inv` in XIP vorberechnet), Sub-Oktave, resonanter SVF mit Drive & flüssigem Portamento/Glide im `SINGLE`-Modus.
  5. **`TOPO_MODAL_MALLET`** — 4 präzise gestimmte Moden (inkl. Handpan `1 : 2 : 3 : 4.2`) + Vibraphon-Motor-Tremolo.
- **Auto-Gain (`trim_q8`) & Core 1 Stereo-Chorus (`tc_cloud.c`):** Ausgeglichene Nominalpegel über alle 16 Instrumente; 2 modulierte Kurz-Taps (~12–22 ms) direkt aus `tc_cloud_buf` (**0 B extra `.pool`**!).
- **16 Instrumente in 4 Familien (`KEYS` / `PLUCK` / `ATMOS` / `BASS` & `LEAD`):** Header zeigt `01..16`, farbiges Familien-Badge in der Aura, `SCULPT` (`LAYER · CHAR · HALL · MOTION`), `CC 20` (`val >> 3`) & `TC_PERSIST_MAGIC 0x54433335`.
- **Neu in `TinyOS 3.5.1` (Clean Playability):**
  - 4 klare `ALGORITHM`-Modi: **`SINGLE`** (neuer Boot-Default, 27 Tasten polyphon), **`TRIAD`** (saubere diatonische 3-Klänge ohne 7/9/11, verminderte Stufe als offenes `sus2`, max. 2–4 ms Humanize), **`OCT+5`**, **`WIDE`** (bisherige Maj7/Min9/11-Akkorde + Voice-Leading + Velocity-Extensions).
  - Trockener, direkter Boot auf `01 FELT PIANO` (`CLOUD≈15%`, `ALIVE≈15%`, `PUMP=0%`, `HALL≈25%`), Factory-Scene **`A · CLN TRIAD`** (`CLOUD=0%`, `TRIAD`), **echtes 100 % Dry-Signal** bei `CLOUD=0%` (+ optional nur `HALL` aus `EDIT`), `TC_PERSIST_MAGIC 0x54433336`, Modus-Badge oben rechts in der Aura.
- **Lokaler Web-Installer:** Aktualisiert unter `build/site/webapp/installer/index.html` mit `build/site/firmware/tinyos-3.5.1.fwsc` (`FM-1_920`).

---

## 4. Kurze Hardware-Test-Checkliste (`TinyOS 3.5` + MPC Sample)
1. **Flash & Boot:** `TinyOS_3.5_Instruments.fwsc` über `build/site/webapp/installer/index.html` flashen → Boot-Splash `TINYOS` / `3.5` prüfen.
2. **16 Instrumente & Auto-Gain:** `PRESETS` 01→16 durchdrehen → Familien-Badge (`KEYS`/`PLUCK`/`ATMOS`/`BASS`/`LEAD`) und ausgeglichenen Pegel zwischen `03 MELLO FLUTE`, `05 NYLON HARP` und `14 REESE WARM` prüfen.
3. **Topologie-Highlights:**
   - `01 FELT PIANO` / `05 NYLON HARP`: Stimmung über alle 27 Tasten (Allpass-KS) + Key-Off-Thump.
   - `02 REED RHODES`: Weich glockig, bei hartem Anschlag (`vel > 85`) leichter Bark + Stereo-Autopan (`MOTION`).
   - `08 HANG DRUM`: Authentic `1 : 2 : 3 : 4.2` Obertöne.
   - `10 CHOIR MIST`: `COLOR` morpht weich `OOH ↔ AAH` + breiter Chorus.
   - `14 REESE WARM` / `15 LOFI LEAD` in `SINGLE`: flüssiges Glide + AT-Vibrato auf `15`.
4. **MPC `CC 20` & Scenes:** Von der MPC `CC 20` (`0..127` → 16 Instrumente) sowie Factory-Scenes `A–D` testen.
