# SABIK 350 DIY – klon ServoFlow, klon VOC snímača, ESPHome Modbus a Home Assistant

*[English version](README.md)*

Doplnky s otvoreným kódom pre rekuperačnú jednotku **S&P SABIK 350**. Všetko tu beží na skutočnej jednotke v rodinnom dome od decembra 2026.

[![Buy me a coffee](https://img.buymeacoffee.com/button-api/?text=Buy%20me%20a%20coffee&emoji=&slug=kotelino&button_colour=FFDD00&font_colour=000000&font_family=Cookie&outline_colour=000000&coffee_colour=ffffff)](https://www.buymeacoffee.com/kotelino)

| Časť | Čo robí | Stav |
|---|---|---|
| [Klon ServoFlow](servoflow/) | Nahrádza modul **SABIK-NEMBUS-SF** (Pluggit ASP-SF ServoFlow) malou doskou s dvomi snímačmi **Sensirion SDP810-125Pa**. Jednotka meria skutočný prietok v m³/h a vyrovnáva prívod a odťah. | **Doska v1 (na káble) postavená a funkčná.** v2 (zásuvný pásik) navrhnutá, **neotestovaná**. |
| [Klon VOC snímača](voc/) | Nahrádza pôvodný snímač **ams iAQ-Core**. ESP32 sa na I²C zbernici jednotky tvári ako iAQ-Core a meria modulom **ENS160 + AHT21**. | Funkčný |
| [ESPHome firmvér](esphome/) | ESP32 + RS485 na Modbus RTU jednotky: asi 70 snímačov, prepínačov a nastavení v Home Assistante vrátane nedokumentovaných registrov. To isté ESP robí aj emuláciu VOC. | Funkčný |
| [Home Assistant](home-assistant/) | Karta v štýle dotykového panela jednotky, skript režimov, zastavenie vetrania pri dyme, automatizácie letného režimu. | Funkčné |
| [Mapa Modbus](docs/) | Úplný sken všetkých coilov, stavov, holding a input registrov so známym alebo odhadnutým významom. | Referencia |
| [Nástroje](tools/) | Pasívny I²C sniffer a emulátory SDP810 použité pri zisťovaní protokolu. | Vývoj |

## Ako to spolu súvisí

```
                 Hlavná doska SABIK 350
   ┌─────────────────────────────────────────────────┐
   │  J14 / J34 (ServoFlow)  ◄── doska klonu ServoFlow │  2× SDP810, 2 zbernice I²C
   │  konektor VOC (30)      ◄── ESP32 (I²C slave)     │──► ENS160 + AHT21 (I²C master)
   │  COMM D1/D0 (Modbus)    ◄── ESP32 + RS485         │
   └─────────────────────────────────────────────────┘
                                    │ Wi-Fi
                              Home Assistant
```

Jedno ESP32 (esp32dev) robí Modbus aj emuláciu VOC. Klon ServoFlow nepotrebuje mikrokontrolér, jednotka číta snímače priamo.

## Výsledky na našej jednotke

- **ServoFlow:** pred klonom bežali oba ventilátory na rovnakom napätí (~950 ot/min) a „m³/h“ z jednotky bol len odhad. Teraz jednotka reguluje podľa nameraného prietoku: prívod aj odťah ~97 m³/h pri 1 340 / 730 ot/min. Prívod potrebuje takmer dvojnásobné otáčky ako odťah, takže pred klonom boli prietoky zjavne nevyvážené (prívod menší ako odťah). Boost dosiahol 222 m³/h odťah a 203 m³/h prívod za 3,5 min, najvyšší tlak 30 Pa.
- **VOC:** pri simulovaných 1 800 ppm jednotka prešla na Auto (VOC) a zvýšila prívod z 854 na 1 387 ot/min.

## Rýchly štart

1. Prečítaj si bezpečnostné upozornenia nižšie.
2. Len Modbus + Home Assistant: [esphome/README.sk.md](esphome/README.sk.md) (časť VOC sa dá vynechať).
3. Klon VOC: [voc/README.sk.md](voc/README.sk.md).
4. Klon ServoFlow: [servoflow/README.sk.md](servoflow/README.sk.md) – tam je zoznam súčiastok; snímač 2× Sensirion SDP810-125Pa napr. zo [SOS electronic](https://www.soselectronic.com/sk-sk/products/sensirion/sdp810-125pa-1-232972).
5. Karta a automatizácie: [home-assistant/README.sk.md](home-assistant/README.sk.md).

Podrobné pracovné poznámky sú pri každej časti v súboroch `*.sk.md`.

## Bezpečnosť

- **V jednotke je 230 V.** Pred otvorením alebo zapájaním do dosky odpoj napájanie. ESP a káble drž mimo sieťových svoriek a ventilátorov, ESP daj do izolovanej krabičky.
- **Nikdy nezapisuj do Modbus registrov, ktoré nie sú v manuáli výrobcu.** Mnohé nedokumentované holding registre vyzerajú ako výrobné a kalibračné nastavenia. Tento firmvér nedokumentované registre iba *číta*.
- Neoficiálny komunitný projekt, **bez spojenia s S&P (Soler & Palau) ani Pluggit**. Názvy výrobkov slúžia len na opis kompatibility. Úpravy môžu ovplyvniť záruku. Na vlastné riziko.
- Hodnoty označené *odhad* sú odvodené z pozorovania, nie z dokumentácie.

## Podpora

Ak ti projekt ušetril peniaze alebo čas, môžeš podporiť ďalšiu prácu:

[![Buy me a coffee](https://img.buymeacoffee.com/button-api/?text=Buy%20me%20a%20coffee&emoji=&slug=kotelino&button_colour=FFDD00&font_colour=000000&font_family=Cookie&outline_colour=000000&coffee_colour=ffffff)](https://www.buymeacoffee.com/kotelino)

## Licencia

[MIT](LICENSE) – softvér, podklady dosiek aj dokumentácia.
