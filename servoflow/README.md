# ServoFlow clone (SABIK-NEMBUS-SF / Pluggit ASP-SF)

*[Slovenská verzia](README.sk.md)*

The original ServoFlow module is a small board with two differential-pressure sensors that plugs into the SABIK main board. The unit then regulates the fans on **measured** airflow (constant airflow) instead of a fixed voltage. This clone does the same with two off-the-shelf Sensirion sensors.

**Status:** PCB **v1 (cable version) is built, installed and working** since 23 Dec 2026. PCB **v2 (plug-in strip like the original) is not tested** – its dimensions were taken from the manual picture and are unverified.

## How the original works (reverse engineered)

Captured with a logic analyser on a board without the module (`protocol-notes.sk.md`):

- Two separate **I²C buses**, 3.3 V logic, **pull-ups are on the main board**.
- On both buses the board polls address **0x25** = Sensirion **SDP8xx digital** (SDP810). Slow clock (~10–15 kHz).
- The board only looks for the module when **DETECT** is pulled up. Without it there is no traffic and no error.
- The board accepts a standard SDP810 (no ID check) and uses the scale factor the sensor reports.

### Connectors on the main board

**J14 (4 pins)** – the two I²C buses

| Pin | Signal |
|---|---|
| 1 | SCL1 |
| 2 | SDA1 |
| 3 | SCL2 |
| 4 | SDA2 |

**J34 (3 pins)** – power and detect

| Pin | Signal |
|---|---|
| 1 | VCC 3.3 V |
| 2 | DETECT (8 kΩ to GND on the board) |
| 3 | GND |

## Schematic

SDP810 pins (datasheet SDP8xx-Digital, table 1): 1 = SCL, 2 = VDD, 3 = GND, 4 = SDA.

```
J14.1 SCL1 ── S1 pin 1        J14.3 SCL2 ── S2 pin 1
J14.2 SDA1 ── S1 pin 4        J14.4 SDA2 ── S2 pin 4
J34.1 VCC  ── S1 pin 2, S2 pin 2, C1, C2, R1
J34.2 DETECT ── R1 (1 kΩ) ── VCC
J34.3 GND  ── S1 pin 3, S2 pin 3, C1, C2
C1, C2 = 100 nF next to each sensor. No extra I²C pull-ups.
```

## Parts

| Ref | Qty | Part | Note |
|---|---|---|---|
| S1, S2 | 2 | **Sensirion SDP810-125Pa** (digital, tube ports) – [SOS electronic](https://www.soselectronic.com/sk-sk/products/sensirion/sdp810-125pa-1-232972) | hand-solder only, **no reflow** |
| C1, C2 | 2 | 100 nF X7R 0805 – [SOS electronic](https://www.soselectronic.com/sk-sk/products/yageo/k0805-0-1uf-x7r-50v-10-cc0805krx7r9bb104-1-40466) | or from the [0805 R+C kit at Drotik](https://www.drotik-elektro.sk/arduino-platforma/1367-ultimate-sada-0805-rezistorov-a-kondenzatorov-3025-700-suciastok-v-puzdre.html) |
| R1 | 1 | 1 kΩ 0805 – [SOS electronic](https://www.soselectronic.com/sk-sk/products/yageo/r0805-1-1-k-reel-rc0805fr-071kl-1-117323) | DETECT |
| J1, J2 | 1+1 | v1: JST XH 4-pin + 3-pin, straight (B4B-XH-A + B3B-XH-A) – Drotik [4-pin](https://www.drotik-elektro.sk/arduino-platforma/75022-jst-xh-2-54-mm-4-pin-konektor-na-dps-rovny.html), [3-pin](https://www.drotik-elektro.sk/arduino-platforma/75021-jst-xh-2-54-mm-3-pin-konektor-na-dps-rovny.html); v2: 1×4 and 1×3 female header 2.54 mm | |
| cables | 2 | v1: XH 4P–4P and XH 3P–3P, **pin 1 to pin 1** – we used these from Drotik: [4-pin](https://www.drotik-elektro.sk/arduino-platforma/3179-jst-xh-2-54-mm-4-pin-vodic-samica.html), [3-pin](https://www.drotik-elektro.sk/arduino-platforma/3096-jst-xh-2-54-mm-3-pin-vodic-samica.html) | many ready-made cables are crossed – check with a meter |
| tubes | | silicone tube to the unit's pressure taps "1" and "2" – ours is approx. 5 mm outer / 4 mm inner diameter; nearest at Drotik: [3 × 5 mm](https://www.drotik-elektro.sk/arduino-platforma/121322-silikonova-hadicka-3-x-5-mm-1-meter.html) | must sit tight on the sensor ports and the taps – check the fit |

Why 125 Pa: the Pluggit PluggEasy ASPV manual (p. 34–36) gives 7–77 Pa at the pressure taps for 80–380 m³/h, so the 125 Pa range is enough and has 4× finer resolution than 500 Pa. On our unit the highest pressure in Boost (222 m³/h) was 30 Pa.

## PCB

| Version | Folder | Status |
|---|---|---|
| **v1** – 80 × 42 mm, 4× M3, connects with two XH cables | [`pcb-v1/`](pcb-v1/) | **built and working** |
| v2 – 19 × 106.5 mm strip that plugs directly onto J14 and J34 like the original | [`pcb-v2/`](pcb-v2/) | **not tested** (measure J14–J34 spacing first, see `pcb-notes.sk.md`) |

Each folder has KiCad 10 board, Gerber ZIP for JLCPCB (2 layers, 1.6 mm, HASL), previews, a 1:1 print PDF for a paper fit test and the Python generator (`build_pcb*.py`, run with KiCad's Python). DRC: 0 violations. Footprint for the SDP81x is in `servoflow.pretty/`.

Before ordering: print `tlac_1ku1.pdf` at 100 % and check against a real SDP810 (footprint was drawn from datasheet fig. 3).

## Installation

1. **Mains off.**
2. Mount the PCB, connect J1→J14 and J2→J34 with the 1:1 cables.
3. Tubes from each sensor to the unit's pressure taps. On our unit **tap "2" is extract**.
4. Route the tubes so that condensate can run back into the unit, not into the sensor. No kinks, nothing pinched by the cover.
5. Power on. The board detects the module by itself; no setting or DIP switch was needed.

## First start – what to expect

- After power-up the fans run fast and the unit slowly brings them to the target. On our unit this took ~6 min.
- During that time the unit may show a general alarm (**three LEDs blinking**, Modbus "active alarm"). It cleared by itself as soon as the target was reached. *(Estimate: "airflow not reached". Not confirmed in documentation.)*
- **Hoses reversed:** the pressure of that branch is negative, the unit sees no flow and drives that fan to maximum (we saw 3 100 rpm). Swap the two hoses on that sensor. This happened to us on tap 2.
- **Sensors on swapped buses:** changing one fan changes the other branch's reading. We checked by stopping the fans (Snooze) and watching which reading follows which fan.

## New Modbus data with the module

These input registers were 0 before the module was fitted (ESPHome address; manual numbering = +30001):

| Addr | Meaning | Type | Note |
|---|---|---|---|
| 68 | Extract differential pressure | S16, ×0.1 Pa *(scale = estimate)* | negative = hoses reversed |
| 69 | Extract airflow, m³/h | U16 | ≈ 13.8 · √(reg 68) on our unit |
| 70 | Extract motor voltage | ×0.1 V | same as reg 59 |
| 71 | Supply differential pressure | S16, ×0.1 Pa *(estimate)* | |
| 72 | Supply airflow, m³/h | U16 | ≈ 10.9 · √(reg 71) |
| 73 | Supply motor voltage | ×0.1 V | same as reg 60 |
| 76 | Target airflow, m³/h | U16 | |

Discrete inputs 16 and 32 changed 0 → 1 (meaning unknown, maybe "module present").
With ServoFlow, the older registers 106/107 ("Airflow Supply/Extract") show the **target**, not a measurement.

All of these are in [`../esphome/sabik350.yaml`](../esphome/sabik350.yaml) as `ServoFlow …` sensors.

## Results

| | Before clone (median, 7 days) | With clone |
|---|---|---|
| Supply | 950 rpm, 2.5 V | 1 340–1 400 rpm, 3.7–3.9 V → ~97 m³/h measured |
| Extract | 956 rpm, 2.5 V | ~730 rpm, 1.6–1.7 V → ~100 m³/h measured |
| Boost 3.5 min | – | extract 222 m³/h (in 1.5 min), supply 203 m³/h (still rising), max 30 Pa, no alarm |

Not verified: absolute accuracy (would need an anemometer at the vents), behaviour with a clogged filter, night mode.

## Development tools

[`../tools/`](../tools/): passive I²C sniffer (ESP32-C3) and SDP810 emulators (Arduino and ESPHome) that were used to confirm the protocol before buying the sensors.
