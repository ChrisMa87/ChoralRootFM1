# TinyOS 3.0 — Sound-World Machine (Kurz-Bedienkarte)

> **branch:** `feat/tinyos-3-cloud` · **Ziel-Hardware:** M-VAVE FM-1 · **Setup:** Akai MPC Sample (MIDI-Clock-Master über 3,5 mm TRS) → FM-1 als *Microcosm/Clouds*-Klangwelten-Instrument.

---

## 1. Ein-Bildschirm-Cockpit (Kein Menü-Verirren)
- **Oben links:** Aktive Klangwelt (`FELT CLOUD` … `DEEP PULSE`) + Spielmodus / Tonart (`CHORD / Cm`).
- **Oben rechts:** Sync-Status (`92 EXT` grün = an MPC gelockt, `120 INT` = interner Takt) + pulsierender Beat-Punkt.
- **Mitte:** Lebendige Granular-Wolke (8 Hann-gefensterte Stereo-Grains: Blau = Freeze, Orange = Reverse, Violett = Shimmer), großer Akkord-/Tonname, Aftertouch-Balken und die 4 Status-Pills (`FRZ · REV · SHM · STP`).
- **Unten (immer fest):** Die 4 farbcodierten Makro-Regler **`K1` COLOR · `K2` ALIVE · `K3` CLOUD · `K4` PUMP**.

---

## 2. Die 6 Klangwelten (`PRESETS`-Regler)
| # | Name | Engine | Charakter |
|---|---|---|---|
| 1 | **FELT CLOUD** | Modal Felt | Weicher Filz-/Holz-Resonator + riesige warme Stereo-Wolke |
| 2 | **MICRO MOSAIC** | Modal Pluck | Kurzer Holz-Pluck + beat-gesyncte 1/8- & 1/16-Stereo-Micro-Loops (teils rückwärts) |
| 3 | **TAPE SWARM** | Tape Swarm | Breites, warm eierndes Analog-Tape-Pad + Hiss + MPC-Viertelnoten-Pump |
| 4 | **GLASS PLUCK** | Modal Glass | Kristalliner Anschlag + weites Reverse-Shimmer-Echo |
| 5 | **DRONE FREEZE** | Tape Swarm | Langsam einschwingende harmonische Fläche für Endlos-Freeze & Textur-Morphing |
| 6 | **DEEP PULSE** | Tape Swarm | Gesättigter Tape-Sub/Bass mit beat-gesynctem Filter-Groove |

---

## 3. Feste Hardware-Steuerung (niemals kontextwechselnd)
- **`PRESETS` (Encoder):** Klangwelt `1..6` wählen.
- **`ALGORITHM` (Encoder):** Spielmodus über alle 27 Tasten `F3..G5`:
  - **`CHORD`** *(Default)*: Jede Taste spielt einen offenen 4-Ton-Akkord mit **exakt ihrem eigenen Grundton** (kein Root-Shifting!).
  - **`OCT+5`**: Grundton + tiefe Oktave + Quinte.
  - **`SINGLE`**: Reine chromatische Klaviatur (`F3..G5`).
- **`SELECT` (Encoder):** Tonart (`C..B`, Major / Minor).
- **`OCT-` / `OCT+`:** Oktave `-2..+2`.
- **`K1` (Blau) `COLOR`:** Filteröffnung, Helligkeit & Modal-Obertöne.
- **`K2` (Orange) `ALIVE`:** Organischer Tape-Drift, Pitch-Jitter & Grain-Streuung.
- **`K3` (Weiß) `CLOUD`:** Granular-Wolken-Größe, Feedback & Diffusor-Mix.
- **`K4` (Grün) `PUMP`:** Phasenstarrer MPC-Viertelnoten-Sidechain-Pump.
- **`MASTER` (Poti):** Lautstärke.
- **`FX`:** Toggle **FREEZE** (friert die Stereo-Wolke endlos ein; LED hell = an).
- **`SEL`:** Toggle **REVERSE** (dreht Grain-Richtung rückwärts).
- **`ENV`:** Toggle **SHIMMER** (mischt Oktav- & Quint-Grains hinzu).
- **`LFO` (Momentary Hold):** **TAPE STOP** (bremst Wolke & Synth mit Motor-Trägheit bis zum Stillstand).
- **`HOME`:** **INSTANT RESET** (löscht Freeze/Rev/Shimmer/Stop & holt die sauberen Defaults der Welt zurück).
- **`Hold GLO` (~400 ms):** Einzige System-Zeile (`SELECT` = MIDI-Kanal `OMNI / 1..16`, `ALGORITHM` = Clock `AUTO / INT`, `K1` = Internes BPM `60..180`).
- **`Hold SAVE` (~500 ms):** Speichert Start-Welt, Modus, Tonart, MIDI-Kanal & Makros im Flash.
- **Tastatur (`F3..G5`):** Alle 27 Tasten mit **Velocity**; untere 20 (`F3..C5`) mit **Aftertouch** (öffnet `COLOR`, `ALIVE` & Shimmer-Send).

---

## 4. MPC-Verkabelung & MIDI-CC-Steuerung
- **TRS-MIDI IN (3,5 mm, RX-only):** MPC MIDI OUT (Typ A) → FM-1 MIDI IN. Die Sample-PLL synchronisiert driftfrei auf `0xF8`-Clock (inkl. Nachkomma-BPM wie `92.5`), Start/Stop via `0xFA/FB/FC` und nahtlosem 1-s-Fallback `EXT → INT`.
- **MIDI-CCs (auf eingestelltem Kanal oder OMNI):**
  - `CC 12` = `COLOR` · `CC 13` = `ALIVE` · `CC 14` = `CLOUD` · `CC 15` = `PUMP`
  - `CC 20` = Welt `1..6`
  - `CC 21` = Freeze · `CC 22` = Reverse · `CC 23` = Shimmer · `CC 24` = Tape Stop *(flankengeschützt)*
  - `CC 64` = Sustain · `CC 123` = All Notes Off

---

## 5. Installation & Recovery
- **Web-Installer:** `build/site/webapp/installer/index.html` (Chrome/Edge, FM-1 per USB anschließen, Paket `build/milestones/TinyOS_3.0_Cloud.fwsc`, Identity `FM-1_920`).
- **Dual-Core & 1-Core-Fallback:** Standard-Paket nutzt Dual-Core (Core 0 = Synth, Core 1 = 3-s-Stereo-Granular-Cloud). Bei Bedarf steht `TinyOS_3.0_Cloud-1core.fwsc` bereit.
- **UBOOT-Recovery:** `OCT-` + `OCT+` **5 s halten** (oder `OCT-` beim Einschalten) startet den geschützten Boot-Stub/Updater.
