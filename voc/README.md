# VOC sensor clone (iAQ-Core emulation with ENS160 + AHT21)

*[Slovenská verzia](README.sk.md)*

The SABIK VOC accessory is an **ams iAQ-Core P** sensor on an I²C connector of the main board. In *Auto (VOC)* mode the unit raises the airflow when the "CO₂ equivalent" goes up. This clone lets an ESP32 pretend to be the iAQ-Core and feeds it real measurements from a cheap **ENS160 + AHT21** module.

**Status:** working on our unit since 18 Dec 2026. The same ESP32 also runs the Modbus firmware ([`../esphome/sabik350.yaml`](../esphome/sabik350.yaml)).

## How it works

- The main board is I²C master and reads **9 bytes from address 0x5A** (~once per second): CO₂ eq. (450–2000 ppm), status, sensor resistance, TVOC (125–600 ppb). Implemented in [`../esphome/iaq_core_emu.h`](../esphome/iaq_core_emu.h) as a software I²C slave on GPIO25/26.
- On a second I²C bus the ESP is master for the ENS160 (0x53, some modules 0x52) and AHT21 (0x38). AHT21 temperature/humidity are used for ENS160 compensation.
- eCO₂ is clamped to 450–2000 ppm, TVOC to 125–600 ppb. While the ENS160 warms up (~3 min after start, full accuracy after ~1 h) the status "warming up" (0x10) is sent, then "OK" (0x00).
- ENS160 eCO₂ is estimated from VOC, not NDIR CO₂ – the original iAQ-Core does the same.

## Unit settings (manual)

- **DIP switch 2 = VOC sensor**, set to ON with mains off. (DIP 1 = humidity, DIP 3 = 0–10 V input.)
- VOC threshold: **potentiometer 35**, 1100–2000 ppm, factory 1700 ppm.
- Sensor fault: red LED blinks 11×, the unit keeps running at V2.

## VOC connector (30) on the main board – measured

| Pin | Voltage vs pin 4 | Function | To ESP32 |
|---|---|---|---|
| 1 | 5 V | supply | **5V pin** (not 3V3), USB disconnected |
| 2 | 3.2 V | I²C SDA | GPIO25 |
| 3 | 3.2 V | I²C SCL | GPIO26 |
| 4 | 0 V | GND | GND |

I²C is 3.3 V, no level shifter needed. Pull-ups are on the main board – do not add any.
**Measure your board before connecting.** If SDA/SCL show 5 V, use a level shifter.

## Parts

- ENS160 + AHT21 module (I²C, 0x53 + 0x38) – we used [this one from Allegro](https://allegro.sk/produkt/senzor-cn-int-ens160-aht21-496bcc20-9f4a-4f70-9f79-5c7b54ca1bd0?offerId=19103503066)
- ESP32 dev board and RS485 converter – see [../esphome/README.md](../esphome/README.md#hardware)
- 4-wire cable to the VOC connector (30), ≤ ~1 m

## Wiring

```
 ENS160+AHT21 module            ESP32 (esp32dev)               SABIK board, VOC connector (30)
  VIN ───────────────────────── 3V3
  GND ───────────────────────── GND ─────────────────────────── pin 4 GND
  SDA ───────────────────────── GPIO21        GPIO25 ────────── pin 2 SDA
  SCL ───────────────────────── GPIO22        GPIO26 ────────── pin 3 SCL
                                5V ──────────────────────────── pin 1 5 V (only without USB!)

 RS485 module (Modbus, see ../esphome): GPIO16 TX, GPIO17 RX, GPIO4 DE/RE
```

- Never power the ESP from USB and pin 1 at the same time.
- The current capability of pin 1 is unknown. Under Wi-Fi load it should stay ≥ 4.75 V; if not, power the ESP from USB and leave pin 1 open.
- **Pitfall:** on many ESP32 dev boards the pin next to 5V is **CMD**, not GND. GND on CMD = the ESP won't boot.
- Sensor cable (4 wires, ≤ ~1 m, bus at 50 kHz): ideally twisted pairs, SDA+GND in one pair.
- Place the ENS160 in the **extract air from the house**, where the original sensor sat, away from condensate.

Free ESP32 GPIOs after this: 13, 14, 18, 19, 23, 27, 32, 33 (34–39 input only).

## First start – checks in Home Assistant / log

1. Log: `softverovy slave 0x5A (SDA=25, SCL=26) OK`, I²C scan finds `0x38` and `0x53`.
2. `VOC posielany stav` (status sent) = warming up (0x10) for ~3 min, then OK (0x00).
3. `VOC eCO2 ENS160`, `VOC TVOC ENS160`, `VOC teplota/vlhkost AHT21` have values.
4. `VOC hrany I2C za 30 s` (I²C edges) > 0 → the board talks on the bus. `VOC citania doskou za 30 s` (reads by the board) > 0 → the board actually read the data. `VOC diagnostika I2C` should show 9-byte reads.
5. `VOC CO2 Seen By Unit` (Modbus) should follow what the ESP sends.
6. Test: hold a cloth with alcohol near the ENS160. When eCO₂ reaches the potentiometer threshold, the unit in Auto (VOC) raises the fans.

Our test: simulated 1 800 ppm → *Auto (VOC)*, supply 854 → 1 387 rpm.

## Alternative: separate ESP32-C3

If the software I²C slave misses reads next to Wi-Fi + Modbus on one ESP, use a dedicated ESP32-C3: [`standalone-esp32c3/voc-emu.yaml`](standalone-esp32c3/voc-emu.yaml) (slave GPIO4/5, sensor GPIO6/7). **Not used on our unit**, test firmware.

Detailed notes (Slovak): [`wiring-notes.sk.md`](wiring-notes.sk.md).
