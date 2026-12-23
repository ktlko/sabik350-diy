# Klon VOC snímača (emulácia iAQ-Core s ENS160 + AHT21)

*[English version](README.md)*

Príslušenstvo VOC pre SABIK je snímač **ams iAQ-Core P** na I²C konektore hlavnej dosky. V režime *Auto (VOC)* jednotka zvyšuje prietok, keď stúpa „ekvivalent CO₂“. Pri tomto klone sa ESP32 voči doske tvári ako iAQ-Core a posiela jej skutočné merania z lacného modulu **ENS160 + AHT21**.

**Stav:** funkčné na našej jednotke od 18. 12. 2026. To isté ESP32 zároveň beží s Modbus firmvérom ([`../esphome/sabik350.yaml`](../esphome/sabik350.yaml)).

## Ako to funguje

- Hlavná doska je I²C master a číta **9 bajtov z adresy 0x5A** (~raz za sekundu): CO₂ ekv. (450–2000 ppm), stav, odpor snímača, TVOC (125–600 ppb). Implementované v [`../esphome/iaq_core_emu.h`](../esphome/iaq_core_emu.h) ako softvérový I²C slave na GPIO25/26.
- Na druhej zbernici I²C je ESP master pre ENS160 (0x53, niektoré moduly 0x52) a AHT21 (0x38). Teplota a vlhkosť z AHT21 slúžia na kompenzáciu ENS160.
- eCO₂ sa oreže na 450–2000 ppm, TVOC na 125–600 ppb. Kým sa ENS160 zahrieva (~3 min po štarte, plná presnosť asi po 1 h), posiela sa stav „zahrievanie“ (0x10), potom „OK“ (0x00).
- eCO₂ z ENS160 je odhad z VOC, nie NDIR CO₂. Originálny iAQ-Core robí to isté.

## Nastavenie jednotky (manuál)

- **DIP prepínač 2 = VOC snímač**, zapnúť pri odpojenom napájaní. (DIP 1 = vlhkosť, DIP 3 = vstup 0–10 V.)
- Prah VOC: **potenciometer 35**, 1100–2000 ppm, výrobne 1700 ppm.
- Porucha snímača: červená LED bliká 11×, jednotka beží ďalej na V2.

## Konektor VOC (30) na hlavnej doske – zmerané

| Pin | Napätie voči pinu 4 | Funkcia | Na ESP32 |
|---|---|---|---|
| 1 | 5 V | napájanie | **pin 5V** (nie 3V3), USB odpojené |
| 2 | 3,2 V | I²C SDA | GPIO25 |
| 3 | 3,2 V | I²C SCL | GPIO26 |
| 4 | 0 V | GND | GND |

I²C je 3,3 V, prevodník úrovní netreba. Pull-upy sú na hlavnej doske, nepridávaj žiadne.
**Pred zapojením si svoju dosku zmeraj.** Ak by SDA/SCL mali 5 V, použi prevodník úrovní.

## Súčiastky

- Modul ENS160 + AHT21 (I²C, 0x53 + 0x38) – použili sme [tento z Allegra](https://allegro.sk/produkt/senzor-cn-int-ens160-aht21-496bcc20-9f4a-4f70-9f79-5c7b54ca1bd0?offerId=19103503066)
- Vývojová doska ESP32 a prevodník RS485 – pozri [../esphome/README.sk.md](../esphome/README.sk.md#hardvér)
- 4-žilový kábel ku konektoru VOC (30), do ~1 m

## Zapojenie

```
 Modul ENS160+AHT21             ESP32 (esp32dev)               Doska SABIK, konektor VOC (30)
  VIN ───────────────────────── 3V3
  GND ───────────────────────── GND ─────────────────────────── pin 4 GND
  SDA ───────────────────────── GPIO21        GPIO25 ────────── pin 2 SDA
  SCL ───────────────────────── GPIO22        GPIO26 ────────── pin 3 SCL
                                5V ──────────────────────────── pin 1 5 V (len bez USB!)

 Modul RS485 (Modbus, pozri ../esphome): GPIO16 TX, GPIO17 RX, GPIO4 DE/RE
```

- Nikdy nenapájaj ESP z USB a z pinu 1 naraz.
- Prúdová zaťažiteľnosť pinu 1 nie je známa. Pod záťažou Wi-Fi má ostať aspoň 4,75 V, inak napájaj ESP z USB a pin 1 nechaj nezapojený.
- **Pozor:** na mnohých doskách ESP32 je pin vedľa 5V **CMD**, nie GND. GND na CMD = ESP nenabootuje.
- Kábel k snímaču (4 žily, do ~1 m, zbernica 50 kHz): ideálne krútené páry, SDA+GND v jednom páre.
- ENS160 umiestni do **odsávaného vzduchu z domu**, tam kde bol pôvodný snímač, mimo kondenzátu.

Voľné GPIO po zapojení: 13, 14, 18, 19, 23, 27, 32, 33 (34–39 len vstupy).

## Prvé spustenie – kontrola v Home Assistante / logu

1. Log: `softverovy slave 0x5A (SDA=25, SCL=26) OK`, I²C scan nájde `0x38` a `0x53`.
2. `VOC posielany stav` = zahrievanie (0x10) ~3 min, potom OK (0x00).
3. `VOC eCO2 ENS160`, `VOC TVOC ENS160`, `VOC teplota/vlhkost AHT21` majú hodnoty.
4. `VOC hrany I2C za 30 s` > 0 → doska komunikuje. `VOC citania doskou za 30 s` > 0 → doska údaje naozaj prečítala. `VOC diagnostika I2C` má ukazovať čítanie 9 bajtov.
5. `VOC CO2 Seen By Unit` (z Modbusu) má sledovať, čo ESP posiela.
6. Test: k ENS160 prilož handričku s alkoholom. Keď eCO₂ dosiahne prah potenciometra, jednotka v Auto (VOC) pridá otáčky.

Náš test: simulovaných 1 800 ppm → *Auto (VOC)*, prívod 854 → 1 387 ot/min.

## Alternatíva: samostatné ESP32-C3

Ak by softvérový slave popri Wi-Fi a Modbuse na jednom ESP nestíhal, použi samostatné ESP32-C3: [`standalone-esp32c3/voc-emu.yaml`](standalone-esp32c3/voc-emu.yaml) (slave GPIO4/5, snímač GPIO6/7). **Na našej jednotke nepoužité**, testovací firmvér.

Podrobné poznámky: [`wiring-notes.sk.md`](wiring-notes.sk.md).
