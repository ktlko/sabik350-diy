# Tools used for reverse engineering

*Slovak comments inside the files.*

| Folder | What | Hardware |
|---|---|---|
| [`i2c_sniffer_esp32c3/`](i2c_sniffer_esp32c3/) | Passive I²C sniffer: prints address, R/W, ACK/NACK and data of every transaction. Used to find that the ServoFlow port polls SDP8xx at 0x25 on two buses. | ESP32-C3, Arduino IDE |
| [`sdp810_emulator_esp32c3/`](sdp810_emulator_esp32c3/) | One ESP32-C3 = one emulated SDP810-125Pa (0x25). Set the pressure from the serial monitor, logs every command from the board. | ESP32-C3 ×2 (one per bus) |
| [`sdp810_emulator_esphome/`](sdp810_emulator_esphome/) | Two emulated SDP810 on one ESP32-C3 (software I²C slaves), pressure derived from the fan rpm read from the main ESP (`sabik_ip`). Proved that the board accepts a generic SDP810 and regulates on it. | ESP32-C3 |

**Measure the bus voltage first – ESP32-C3 is 3.3 V only.** Power the ESP from USB, connect only GND and the signals. These are test firmwares, use them only under supervision.
