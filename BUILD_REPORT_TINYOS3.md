# TinyOS 3.4 — Build- & Meilenstein-Report (`feat/tinyos-3-cloud`)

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

**Unveränderte Safety-/Flashing-Komponenten (alle 5 Runs):**
- Boot-Stub (`stub.lock`): `2,268 B / 3,808 B (59.6%)`, Version `3`, SHA-256 `baee55ed142fe1cc`
- Update-Loader (`ota.bin`): `7,707 B`, Identity `FM-1_920`
- Register-Isolation: `ok register access: hal/ only (src/, loader/ clean)`
- `.ram_text`: `1,103 insns, no calls` · `.rhot` (M3.4): `1,312 insns from 0x1c00da4, 0 calls through a register, none direct out of RAMTEXT`

---

## 2. Speicher-Entwicklung (Dual-Core)

| Region | Limit | M3.0 | M3.1 | M3.2 | M3.3 | M3.4 | Frei in M3.4 |
|---|---:|---:|---:|---:|---:|---:|---:|
| **XIP** | `573,440 B` | `56,372 B` (9.8%) | `60,892 B` (10.6%) | `65,196 B` (11.4%) | `66,292 B` (11.6%) | **`70,292 B`** (12.3%) | **`503,148 B`** |
| **RAM** (`.data+.bss`) | `98,304 B` | `19,500 B` (19.8%) | `19,916 B` (20.3%) | `24,652 B` (25.1%) | `24,796 B` (25.2%) | **`29,516 B`** (30.0%) | **`68,788 B`** |
| **POOL** | `344,064 B` | `301,056 B` (87.5%) | `319,488 B` (92.9%) | `319,488 B` (92.9%) | `319,488 B` (92.9%) | **`319,488 B`** (92.9%) | **`24,576 B`** *(Ziel ≥ 16 KiB)* |
| **RAMTEXT** | `24,576 B` | `3,608 B` (14.7%) | `6,812 B` (27.7%) | `6,816 B` (27.7%) | `6,816 B` (27.7%) | **`7,380 B`** (30.0%) | **`17,196 B`** *(Ziel ≥ 8 KiB)* |
| **NOINIT** | `15,664 B` | `228 B` (1.5%) | `228 B` (1.5%) | `228 B` (1.5%) | `228 B` (1.5%) | **`228 B`** (1.5%) | `15,436 B` |
| **RES** | `49,088 B` | `7,104 B` (14.5%) | `7,104 B` (14.5%) | `7,104 B` (14.5%) | `7,104 B` (14.5%) | **`7,104 B`** (14.5%) | `41,984 B` |
| **RES2** | `16,320 B` | `1,640 B` (10.0%) | `1,640 B` (10.0%) | `1,640 B` (10.0%) | `1,640 B` (10.0%) | **`1,640 B`** (10.0%) | `14,680 B` |

**1-Core M3.4:** XIP `69,312 B` (12.1%), RAM `27,032 B` (27.5%), POOL `319,488 B` (92.9%), RAMTEXT `7,380 B` (30.0%).

---

## 3. Architektur- & Feature-Highlights (`3.0 → 3.4`)
- **RAMTEXT Hot Loops (`.rhot.tc`):** Beide heißen Inner-Loops (`tc_synth_render_hot` auf Core 0 inkl. Key-Off-Thump, `tc_cloud_dsp_hot` auf Core 1 inkl. Breathing `DUST`) laufen direkt aus SRAM (`0x01C00DA4`, **0 Calls nach XIP**, **0 Divisionen**, Aufruf über `FM1_FAR()`).
- **22,05-kHz Stereo-Speicherbudget (`.pool`):** `262,144 B` (3-s-Stereo-Cloud) + `2,048 B` (Pre-Diffuser) + `24,576 B` (4-Line-Hadamard-FDN-Hall) + `30,720 B` (`240×64` Canvas) = `319,488 B` (**24 KiB Reserve**, 0 B Mehrverbrauch in 3.4).
- **Neu in TinyOS 3.4:**
  - **27-LED Live-Guide (`tc_ui.c`):** 4-stufiges Software-PWM (`0`=aus, `1`=Skala, `2`=klingender Loop, `3`=Taste/`HOLD`), umschaltbar via `Hold GLO` → `PRESETS` (`LED GUIDE`, flash-gespeichert, `TC_PERSIST_MAGIC 0x54433334`).
  - **Pianist-Voice-Leading + Velocity-Harmonie-Bloom (`tc_synth.c`):** Automatisch bewegungsarme Oberstimmen-Inversion um den letzten Akkord-Centroid bei exaktem Grundton; Dynamik öffnet `Dreiklang` → `M7/m9/9` → `9/11` + breiteres Strum.
  - **Hands-Free Smart Chord-Hold (`OCT- + OCT+` 60-ms-Combo):** Hält den letzten Akkord bis zum nächsten Anschlag (`HLD`-Chip, `OCT-`/`OCT+`-LEDs, `HOME` löst sofort aus; 5-s-UBOOT-Combo bleibt intakt).
  - **Felt Key-Off-Thump & Breathing `DUST` (`tc_synth.c`, `tc_cloud.c`):** Mechanischer Dämpferimpuls auf `FELT CLOUD`, `VIBRA TREM`, `GLASS PLUCK`; rein prozedurales Band-/Vinyl-Flüstern über Audio-Envelope-Follower (fällt in Pausen exakt auf **0**).
  - **Dual-Loop `Part A ↔ Part B` (`tc_looper.c`, ~9,2 KiB `.bss`):** Zweiter 768-Event-Slot; `Hold PLAY` wechselt quantisiert auf **Bar 1** (laufend) bzw. sofort (gestoppt). `Hold REC` löscht nur den aktiven Slot.
  - **5. Arp-Muster `EUCLID` (`tc_arp.c`):** 16-Step 3/16 + punktierte-8tel-Groove, phasenstarr an Bar 1 gelockt.
  - **Musical `MUTATE` (`Hold EDIT`):** Würfelt `COLOR/ALIVE/CLOUD/LAYER/MALLET/HALL` innerhalb sicherer Leitplanken (`HOME` stellt die Welt wieder her).
  - **MPC-CC-Erweiterung (`tc_clock.c`):** `CC 32` (Hold), `CC 33` (Loop A↔B), `CC 34` (DUST), `CC 35` (MUTATE).
- **Lokaler Web-Installer:** Aktualisiert unter `build/site/webapp/installer/index.html` mit `build/site/firmware/tinyos-3.4.fwsc` (`FM-1_920`).

---

## 4. Kurze Hardware-Test-Checkliste (`TinyOS 3.4` + MPC Sample)
1. **Flash & Boot:** `TinyOS_3.4_Flow.fwsc` über `build/site/webapp/installer/index.html` flashen → Boot-Splash `TINYOS` / `3.4` prüfen.
2. **27-LED-Guide:** `SELECT` drehen → Skalentöne leuchten sanft (`1`); Loop abspielen → Loop-Töne leuchten mittel (`2`); Taste drücken → voll hell (`3`). `Hold GLO` → `PRESETS` schaltet `LED GUIDE` sauber `ON/OFF`.
3. **Voice-Leading & Velocity-Bloom:** Im `CHORD`-Modus weich (`<60`), mittel und kräftig (`>=100`) anschlagen → Dreiklang → `M7/m9/9` → `9/11` + hörbar ruhigere Stimmführung.
4. **Smart Chord-Hold:** `OCT- + OCT+` gleichzeitig tippen → `HLD`-Chip leuchtet, Akkord bleibt stehen, neuer Anschlag löst nahtlos ab; `HOME` beendet `HOLD`.
5. **Key-Off-Thump & Breathing `DUST`:** Auf `FELT CLOUD` Tasten loslassen (dezenter Filz-Dämpferimpuls); in Pausen absolute Stille (kein Dauerrauschen!).
6. **Dual-Loop `A ↔ B` & `EUCLID`:** Slot `A` aufnehmen → `Hold PLAY` (quantisierter Wechsel auf `B` ab Bar 1) → Slot `B` aufnehmen → zwischen `A`/`B` umschalten. `Hold ARP` → `EUCLID` gegen gerade MPC-Kick testen.
7. **Musical `MUTATE` & CCs:** `Hold EDIT` (`MUTATED`-Toast, stets musikalischer Sound, `HOME` = Reset). MPC-CCs `32–35` testen.
