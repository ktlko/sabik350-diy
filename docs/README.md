# Modbus register map – SABIK 350

*[Slovenská verzia](modbus-map.sk.md)* · CSV: [`modbus-map.sk.csv`](modbus-map.sk.csv)

Full read-only scan from 19 Dec 2026 (coils 0–115, discrete inputs 0–36, holding 0–1153, input 0–136) with meaning from the manual (*Ins_SABIK_SABIK-E_en*, chapter 9), verified by experiment, estimated, or unknown. Comparison columns Auto / Boost / Low show which values change with the mode. ServoFlow registers (input 68–76) are described in [`../servoflow/README.md`](../servoflow/README.md#new-modbus-data-with-the-module).

**Addresses are ESPHome (0-based).** Manual numbering = address + 1 (+ 30000 for input, + 40000 for holding, + 10000 for discrete). Example: input 25 = 30026.

**Do not write to registers that are not documented in the manual.** Some look like factory / calibration settings (e.g. airflow tables for potentiometer 27, holding 1076–1091).

The detailed table is in Slovak; column `istota` (certainty) = *manuál* (from the manual), *overené* (verified), *odhad* (estimate), *neznáme* (unknown).
