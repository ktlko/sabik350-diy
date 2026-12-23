# ESPHome firmvér – SABIK 350 cez Modbus RTU

*[English version](README.md)*

[`sabik350.yaml`](sabik350.yaml) pripojí ESP32 na Modbus RTU jednotky a sprístupní takmer všetko v Home Assistante. Ten istý súbor obsahuje aj klon VOC ([`../voc/`](../voc/)) a snímače ServoFlow ([`../servoflow/`](../servoflow/)).

Odskúšané s ESPHome 2026.x, framework esp-idf, doska `esp32dev`.

## Hardvér

| ESP32 | Modul RS485 (typ MAX485, DE/RE) |
|---|---|
| GPIO16 | DI (TX) |
| GPIO17 | RO (RX) |
| GPIO4 | DE + RE (smer) |
| 3V3 / GND | VCC / GND |

Diely, napr.: [ESP32-DevKitC 38pin](https://www.drotik-elektro.sk/arduino-platforma/51547-vyvojova-doska-esp32-devkitc-38pin-micro-usb.html) a [prevodník TTL na RS485 (MAX485)](https://www.drotik-elektro.sk/arduino-platforma/985-prevodnik-ttl-na-rs485.html) (Drotik Elektro). Modul ENS160 + AHT21 pre klon VOC: použili sme [tento z Allegra](https://allegro.sk/produkt/senzor-cn-int-ens160-aht21-496bcc20-9f4a-4f70-9f79-5c7b54ca1bd0?offerId=19103503066).

RS485 → konektor, ktorý ide do nástenného ovládača SPCM (COM, 12V, D1, D0): **D1 → A, D0 → B**, COM a 12V nezapájať. Ak neprichádzajú dáta, prehoď A a B – nič sa nepokazí. Nastavenie zbernice: **19200 Bd, 8E1, adresa 1** (výrobné nastavenie jednotky).

Na našej jednotke je nástenný ovládač **SPCM** na tej istej svorke COMM odpojený – uvoľnený vodič SPCM raz zhodil celú zbernicu.

## Čo dostaneš v Home Assistante

- **Merania:** 4 teploty a 4 vlhkosti, otáčky a riadiace napätia ventilátorov, prietoky, klapka by-passu, stav odmrazovania, dni filtra, motohodiny, hodiny jednotky, absolútna vlhkosť, účinnosť rekuperácie.
- **ServoFlow:** nameraný prietok a tlak prívodu aj odťahu, cieľový prietok.
- **Ovládanie:** `Selected Airflow` (nízky / stredný / nominálny / auto), `Manual Boost`, `Snooze Mode (1h)`, `Manual By-pass`, `Allow Automatic By-pass`, `Summer Mode`, `Automatic Working Mode`.
- **Rozvrhy, ktoré robí ESP** (ako nočný a dovolenkový režim v aplikácii): `Night Mode` s `Night Start/End Hour` a `Night Airflow`, `Holiday Mode`. Hodiny jednotky sa každý deň o 3:00 zosynchronizujú (`Sync Unit Clock`).
- **Nastavenia:** limity by-passu, časovač ručného by-passu, teplota letného režimu.
- **Alarmy:** každá porucha ako binárny snímač a text `Alarm Summary` (ventilátory, snímače teploty, klapka, komunikácia, filter, zastavenie pre mráz).
- **Diagnostika klonu VOC:** hodnoty posielané doske, počet čítaní doskou, stav ENS160.
- **`Modbus sken` (diagnostika, predvolene vypnutá):** zapíš `funkcia,adresa,počet` (1 = coil, 2 = discrete, 3 = holding, 4 = input) a výsledok sa vypíše do logu ako `SKEN …`. Iba čítanie.

Nedokumentované registre sa iba čítajú, nikdy nezapisujú. Pozri [`../docs/`](../docs/).

## Inštalácia

1. Skopíruj `sabik350.yaml` a `iaq_core_emu.h` do priečinka konfigurácie ESPHome.
2. Vytvor `secrets.yaml` podľa [`secrets.yaml.example`](secrets.yaml.example).
3. `name` / `friendly_name` môžeš zmeniť. **Karta a balíky pre Home Assistant počítajú s predponou entít `sabik_350_`** (z `friendly_name: SABIK 350`). Ak ju zmeníš, nahraď `sabik_350_` aj tam.
4. Bez klonu VOC: zmaž bloky označené `# --- klon SABIK-VOC` (includes + on_boot, zbernicu `i2c:`, VOC snímače a textové snímače) a skript `voc_posli`.
5. Skompiluj a nahraj. Ďalej už cez Wi-Fi.

Tip: ak po aktualizácii ESPHome kompilácia zlyhá na chybe CMake cache, raz spusti `esphome clean sabik350.yaml`.
