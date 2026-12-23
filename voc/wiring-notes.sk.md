# Klon SABIK-VOC – ENS160+AHT21 na ESP rekuperácie

ESP sa voči doske rekuperácie tvári ako **ams iAQ-Core P** (I²C slave 0x5A, 9 bajtov:
CO2 450–2000 ppm, stav, odpor, TVOC 125–600 ppb). Skutočné meranie robí ENS160,
AHT21 mu dodáva teplotu a vlhkosť na kompenzáciu.

Firmware: `../esphome/sabik350.yaml` + `iaq_core_emu.h` (oba do `/config/esphome/`).
Stav 18.12.2026: nahraté cez OTA.
Emulátor aj Modbus overené na skutočnej doske, ENS160+AHT21 zatiaľ nepripojené.

## Podľa manuálu SABIK (EN)
- Konektor VOC snímača = pozícia **(30)** na schéme hlavnej dosky (str. 11). V starších
  poznámkach je ten istý konektor označený ako „(12)“ (číslovanie podľa fotky).
- **DIP prepínač 2 = VOC snímač** (str. 31–32): on = zapnutý, off = vypnutý.
  Prepína sa pri odpojenom napájaní. DIP 1 = vlhkosť, DIP 3 = vstup 0–10 V.
- Cieľ VOC nastavuje potenciometer (35): 1100–2000 ppm, výrobne 1700 ppm, dolná hranica 450 ppm.
- Porucha VOC snímača: LED bliká **červeno 11×** a jednotka beží na **V2** (nezastaví sa).

## Zmeraný konektor VOC (30), 18.12.2026
| Pin | Napätie voči pinu 4 | Význam | Kam |
|---|---|---|---|
| 1 | 5 V | napájanie | 5V pin ESP (nie 3V3!), USB odpojené |
| 2 | 3,2 V | I²C SDA (overené) | GPIO25 |
| 3 | 3,2 V | I²C SCL (overené) | GPIO26 |
| 4 | 0 V | GND | GND ESP |

I²C má úroveň 3,3 V, prevodník úrovní netreba. 

**Overené 18.12.2026:** doska číta 9 bajtov asi 30× za 30 s. Pri simulácii 1800 ppm jednotka
prešla na „Auto (VOC)“ a otáčky stúpli z 854 na 1387 rpm (prívod). ESP je napájané z pinu 1.

**POZOR:** pin hneď nad 5V na ESP je **CMD**, nie GND. GND na CMD = ESP nenabootuje.

## Obsadené piny ESP32 (esp32dev)

| GPIO | Použitie |
|---|---|
| 16 | UART TX → RS485 (Modbus) |
| 17 | UART RX ← RS485 |
| 4 | RS485 DE/RE (flow control) |
| **21** | **I²C master SDA → modul ENS160+AHT21** |
| **22** | **I²C master SCL → modul ENS160+AHT21** |
| **25** | **I²C slave SDA → doska rekuperácie, konektor VOC (12)** |
| **26** | **I²C slave SCL → doska rekuperácie, konektor VOC (12)** |

Voľné pre ďalšie použitie: 13, 14, 18, 19, 23, 27, 32, 33 (34–39 iba vstupy).

## Zapojenie

```
 Modul ENS160+AHT21                 ESP32 (esp32dev)                 Doska rekuperácie
 ─────────────────                  ────────────────                 konektor VOC (12)
  VIN ───────────────────────────── 3V3                              ──────────────────
  GND ───────────────────────────── GND ──────────────────────────── GND
  SDA ───────────────────────────── GPIO21        GPIO25 ─────────── SDA
  SCL ───────────────────────────── GPIO22        GPIO26 ─────────── SCL
                                    5V ───────────── 5 V  (len bez USB)
```

### Kábel ESP ↔ snímač (4 žily)
- VIN, GND, SDA, SCL. Ideálne krútená dvojlinka (napr. UTP): **SDA+GND** v jednom páre,
  **SCL+GND/VIN** v druhom. Držať pod ~1 m, zbernica beží na 50 kHz.
- Pull-upy: väčšina modulov ENS160+AHT21 ich má na doske (10 kΩ / 4,7 kΩ). Netreba nič pridávať.
- Adresy: ENS160 **0x53** (niektoré moduly 0x52), AHT21 **0x38**. Overí sa I²C scan v logu.
- Umiestnenie: v **odvodnom vzduchu z bytu** (extract), tam kde sedel pôvodný iAQ-Core,
  mimo priameho prúdu z výmenníka a mimo kondenzátu.

### Kábel ESP ↔ doska, konektor VOC (12) (3 žily)
- SDA → GPIO25, SCL → GPIO26, GND → GND.
- **5 V z konektora (pin 1) → 5V pin ESP.** USB musí byť odpojené, nikdy nie oba zdroje naraz.
  Prúdová zaťažiteľnosť pinu 1 nie je známa: pod záťažou (WiFi) zmerať, má byť aspoň 4,75 V.
  Pri poklese alebo reštartoch vrátiť napájanie na USB a pin 1 odpojiť.
- Pull-upy **nepridávať**, má ich doska (ako pri ServoFlow).
- Pinout je zmeraný a overený komunikáciou (tabuľka vyššie).

## Pred zapojením do konektora (12) zmerať
Pri zapnutej jednotke, bez pôvodného snímača, voltmetrom voči GND:
1. Dva piny so ~3,3 V = SDA a SCL (pull-upy dosky). Tretí pin s 3,3 V natvrdo = napájanie.
   **Ak by bolo 5 V na SDA/SCL, ESP NEPRIPÁJAŤ** (namerané 3,2 V, je to v poriadku) – treba prevodník úrovní (napr. BSS138).
2. Ktorý je SDA a ktorý SCL: najistejšie podľa pôvodného iAQ-Core (pinout v datasheete)
   alebo logickým analyzátorom. Pri prehodení sa nič nezničí, len `VOC citania doskou` ostane 0.

## Prvé spustenie (kontrola v HA / logu)
1. Log po štarte: `softverovy slave 0x5A (SDA=25, SCL=26) OK` a I²C scan nájde `0x38` a `0x53`.
2. `VOC posielany stav` = „zahrievanie (0x10)“ ~3 min, potom „OK (0x00)“.
3. `VOC eCO2 ENS160`, `VOC TVOC ENS160`, `VOC teplota/vlhkost AHT21` dávajú hodnoty.
4. `VOC hrany I2C za 30 s` > 0 → doska komunikuje po zbernici.
   `VOC citania doskou za 30 s` > 0 → doska si odpoveď naozaj prečítala.
   `VOC diagnostika I2C` ukáže koľko bajtov doska číta (má byť 9).
5. Test reakcie: priblížiť k ENS160 napr. handričku s alkoholom; keď `VOC eCO2 ENS160` stúpne
   k prahu potenciometra 35 (výrobne 1700 ppm), jednotka v Auto (VOC) má pridať otáčky.
   Ručné CO2 bolo z YAML odstránené 18.12.2026, doska dostáva len dáta zo snímača.

## Riziká
- I²C slave je softvérový (prerušenia na GPIO). Ak doska ide 100 kHz a ESP pri WiFi
  nestíha, uvidíš hrany, ale 0 čítaní alebo chybu senzora na jednotke. Potom pomôže
  samostatné ESP32-C3 len na emuláciu (`standalone-esp32c3/voc-emu.yaml`).
- ENS160 dáva eCO2 odhadnuté z VOC, nie skutočné NDIR CO2. Na riadenie rekuperácie to
  stačí (originálny iAQ-Core robí to isté).
