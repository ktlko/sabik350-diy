# ESPHome firmware – SABIK 350 over Modbus RTU

*[Slovenská verzia](README.sk.md)*

[`sabik350.yaml`](sabik350.yaml) connects an ESP32 to the unit's Modbus RTU and exposes almost everything to Home Assistant. The same file contains the VOC clone ([`../voc/`](../voc/)) and the ServoFlow sensors ([`../servoflow/`](../servoflow/)).

Tested with ESPHome 2026.x, framework esp-idf, board `esp32dev`.

## Hardware

| ESP32 | RS485 module (MAX485-type, DE/RE) |
|---|---|
| GPIO16 | DI (TX) |
| GPIO17 | RO (RX) |
| GPIO4 | DE + RE (flow control) |
| 3V3 / GND | VCC / GND |

Parts, e.g.: [ESP32-DevKitC 38pin](https://www.drotik-elektro.sk/arduino-platforma/51547-vyvojova-doska-esp32-devkitc-38pin-micro-usb.html) and [TTL to RS485 converter (MAX485)](https://www.drotik-elektro.sk/arduino-platforma/985-prevodnik-ttl-na-rs485.html) (Drotik Elektro). ENS160 + AHT21 module for the VOC clone: we used [this one from Allegro](https://allegro.sk/produkt/senzor-cn-int-ens160-aht21-496bcc20-9f4a-4f70-9f79-5c7b54ca1bd0?offerId=19103503066).

RS485 → the connector that goes to the SPCM wall controller (COM, 12V, D1, D0): **D1 → A, D0 → B**, COM and 12V unconnected. If there is no data, swap A and B – it does no harm. Bus settings used: **19200 baud, 8E1, slave address 1** (unit defaults).

On our unit the wall panel **SPCM** shares the same COMM terminal and is disconnected – a loose SPCM wire once took the whole bus down.

## What you get in Home Assistant

- **Measurements:** 4 temperatures and 4 humidities, fan rpm and control voltages, airflows, by-pass damper, defrost status, filter days, operating hours, unit clock, absolute humidity, heat-recovery efficiency.
- **ServoFlow:** measured supply/extract airflow and pressure, target airflow.
- **Control:** `Selected Airflow` (low / medium / nominal / auto), `Manual Boost`, `Snooze Mode (1h)`, `Manual By-pass`, `Allow Automatic By-pass`, `Summer Mode`, `Automatic Working Mode`.
- **Schedules done by the ESP** (like the Night/Holiday schedule in the app): `Night Mode` with `Night Start/End Hour` and `Night Airflow`, `Holiday Mode`. Clock of the unit is synced daily at 3:00 (`Sync Unit Clock`).
- **Settings:** by-pass limits, manual by-pass timer, summer-mode temperature.
- **Alarms:** each fault as a binary sensor plus `Alarm Summary` text (fan, temperature sensors, damper, communication, filter, frost stop).
- **VOC clone diagnostics:** values sent to the board, number of reads by the board, ENS160 status.
- **`Modbus sken` (diagnostic, disabled by default):** write `function,address,count` (1 = coil, 2 = discrete, 3 = holding, 4 = input) and the result is printed to the log as `SKEN …`. Read-only.

Undocumented registers are only read, never written. See [`../docs/`](../docs/).

## Install

1. Copy `sabik350.yaml` and `iaq_core_emu.h` to your ESPHome config folder.
2. Create `secrets.yaml` from [`secrets.yaml.example`](secrets.yaml.example).
3. Adjust `name` / `friendly_name` if you like. **The Home Assistant card and packages expect the entity prefix `sabik_350_`** (from `friendly_name: SABIK 350`). If you change it, search & replace `sabik_350_` there too.
4. Without the VOC clone: delete the blocks marked `# --- klon SABIK-VOC` (includes + on_boot, the `i2c:` bus, the VOC sensors and text sensors) and the `voc_posli` script.
5. Compile and flash. Over-the-air afterwards.

Tip: if the build fails with a CMake cache error after an ESPHome update, run `esphome clean sabik350.yaml` once.
