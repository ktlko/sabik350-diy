# SABIK 350 DIY – ServoFlow clone, VOC sensor clone, ESPHome Modbus & Home Assistant

*[Slovenská verzia](README.sk.md)*

Open-source add-ons for the **S&P SABIK 350** heat-recovery ventilation unit. Everything here runs on a real unit in a family house since December 2026.

[![Buy me a coffee](https://img.buymeacoffee.com/button-api/?text=Buy%20me%20a%20coffee&emoji=&slug=kotelino&button_colour=FFDD00&font_colour=000000&font_family=Cookie&outline_colour=000000&coffee_colour=ffffff)](https://www.buymeacoffee.com/kotelino)

| Part | What it does | Status |
|---|---|---|
| [ServoFlow clone](servoflow/) | Replaces the **SABIK-NEMBUS-SF** (Pluggit ASP-SF ServoFlow) constant-airflow module with a small PCB and two **Sensirion SDP810-125Pa** sensors. The unit measures real m³/h and balances supply and extract. | **v1 PCB (cable version) built and working.** v2 (plug-in strip) designed, **not tested**. |
| [VOC sensor clone](voc/) | Replaces the original **ams iAQ-Core** VOC sensor. An ESP32 emulates the iAQ-Core on the unit's I²C bus and measures with an **ENS160 + AHT21** module. | Working |
| [ESPHome firmware](esphome/) | ESP32 + RS485 on the unit's Modbus RTU: ~70 sensors, switches and settings in Home Assistant, incl. undocumented registers. The same ESP runs the VOC emulator. | Working |
| [Home Assistant](home-assistant/) | Dashboard card styled like the unit's touch panel, mode script, ventilation stop on smoke, summer-mode automations. | Working |
| [Modbus map](docs/) | Full scan of all coils, discrete inputs, holding and input registers with known / guessed meaning. | Reference |
| [Tools](tools/) | Passive I²C sniffer and SDP810 emulators used for reverse engineering. | Dev tools |

![ServoFlow clone PCB v1](servoflow/pcb-v1/nahlad_vrch.png)

## How it fits together

```
                 SABIK 350 main board
   ┌─────────────────────────────────────────────────┐
   │  J14 / J34 (ServoFlow)  ◄── ServoFlow clone PCB │  2× SDP810, 2 I²C buses
   │  VOC connector (30)     ◄── ESP32 (I²C slave)   │──► ENS160 + AHT21 (I²C master)
   │  COMM D1/D0 (Modbus)    ◄── ESP32 + RS485       │
   └─────────────────────────────────────────────────┘
                                    │ Wi-Fi
                              Home Assistant
```

One ESP32 (esp32dev) does both Modbus and VOC emulation. The ServoFlow clone needs no microcontroller: the unit reads the sensors directly.

## Results on our unit

- **ServoFlow:** before the clone both fans ran at the same voltage (~950 rpm) and the "m³/h" shown by the unit was only an estimate. Now it regulates on measured flow: ~97 m³/h supply and extract at 1 340 / 730 rpm. Supply needs almost twice the rpm of extract, so before the clone the airflows were clearly unbalanced (supply lower than extract). Boost reached 222 m³/h extract and 203 m³/h supply in 3.5 min, highest pressure 30 Pa.
- **VOC:** with a simulated 1 800 ppm the unit switched to Auto (VOC) and raised the supply fan from 854 to 1 387 rpm.

## Quick start

1. Read the safety notes below.
2. Modbus + Home Assistant only: [esphome/README.md](esphome/README.md) (the VOC part can be removed).
3. VOC clone: [voc/README.md](voc/README.md).
4. ServoFlow clone: [servoflow/README.md](servoflow/README.md) – parts list there; sensor 2× Sensirion SDP810-125Pa e.g. from [SOS electronic](https://www.soselectronic.com/sk-sk/products/sensirion/sdp810-125pa-1-232972).
5. Card and automations: [home-assistant/README.md](home-assistant/README.md).

Detailed working notes (Slovak) are kept next to each part as `*.sk.md`. YAML comments are in Slovak; entity names are English.

## Safety and disclaimer

- **There is 230 V inside the unit.** Disconnect mains before opening it or plugging anything into the board. Keep the ESP and wires away from mains terminals and fans; put the ESP in an insulated box.
- **Never write Modbus registers that are not in the manufacturer's manual.** Many undocumented holding registers look like factory / calibration settings. This firmware only *reads* undocumented registers.
- Unofficial community project, **not affiliated with or endorsed by S&P (Soler & Palau) or Pluggit**. Product names are used only to describe compatibility. Modifications may void your warranty. Use at your own risk.
- Values marked *estimate* were derived from observation, not from documentation.

## Support

If this project saved you money or time, you can support further work:

[![Buy me a coffee](https://img.buymeacoffee.com/button-api/?text=Buy%20me%20a%20coffee&emoji=&slug=kotelino&button_colour=FFDD00&font_colour=000000&font_family=Cookie&outline_colour=000000&coffee_colour=ffffff)](https://www.buymeacoffee.com/kotelino)

## Licence

[MIT](LICENSE) – software, PCB files and documentation.
