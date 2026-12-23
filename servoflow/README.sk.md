# Klon ServoFlow (SABIK-NEMBUS-SF / Pluggit ASP-SF)

*[English version](README.md)*

Pôvodný modul ServoFlow je malá doska s dvomi snímačmi rozdielového tlaku, ktorá sa zapája do hlavnej dosky SABIK. Jednotka potom riadi ventilátory podľa **nameraného** prietoku (konštantný prietok), nie podľa pevného napätia. Klon robí to isté s dvomi bežne dostupnými snímačmi Sensirion.

**Stav:** doska **v1 (na káble) je postavená, osadená a funkčná** od 23. 12. 2026. Doska **v2 (zásuvný pásik ako originál) nie je otestovaná**, jej rozmery sú odčítané z obrázka v návode a neoverené.

## Ako funguje originál (zistené analyzátorom)

Podrobnosti: `protocol-notes.sk.md`.

- Dve samostatné **zbernice I²C**, logika 3,3 V, **pull-upy sú na hlavnej doske**.
- Na oboch zberniciach doska volá adresu **0x25** = Sensirion **SDP8xx digitálny** (SDP810). Pomalé hodiny (~10–15 kHz).
- Doska modul hľadá len vtedy, keď je **DETECT** pritiahnutý na 3,3 V. Bez toho nekomunikuje a nehlási chybu.
- Doska prijme bežný SDP810 (nekontroluje ID) a používa mierku, ktorú snímač sám hlási.

### Konektory na hlavnej doske

**J14 (4 piny)** – dve zbernice I²C

| Pin | Signál |
|---|---|
| 1 | SCL1 |
| 2 | SDA1 |
| 3 | SCL2 |
| 4 | SDA2 |

**J34 (3 piny)** – napájanie a detekcia

| Pin | Signál |
|---|---|
| 1 | VCC 3,3 V |
| 2 | DETECT (na doske 8 kΩ na GND) |
| 3 | GND |

## Schéma

Vývody SDP810 (datasheet SDP8xx-Digital, tab. 1): 1 = SCL, 2 = VDD, 3 = GND, 4 = SDA.

```
J14.1 SCL1 ── S1 pin 1        J14.3 SCL2 ── S2 pin 1
J14.2 SDA1 ── S1 pin 4        J14.4 SDA2 ── S2 pin 4
J34.1 VCC  ── S1 pin 2, S2 pin 2, C1, C2, R1
J34.2 DETECT ── R1 (1 kΩ) ── VCC
J34.3 GND  ── S1 pin 3, S2 pin 3, C1, C2
C1, C2 = 100 nF pri každom snímači. Pull-upy na I²C nepridávať.
```

## Súčiastky

| Ozn. | Ks | Súčiastka | Pozn. |
|---|---|---|---|
| S1, S2 | 2 | **Sensirion SDP810-125Pa** (digitálny, prípojky na hadičky) – [SOS electronic](https://www.soselectronic.com/sk-sk/products/sensirion/sdp810-125pa-1-232972) | len ručné spájkovanie, **nie reflow** |
| C1, C2 | 2 | 100 nF X7R 0805 – [SOS electronic](https://www.soselectronic.com/sk-sk/products/yageo/k0805-0-1uf-x7r-50v-10-cc0805krx7r9bb104-1-40466) | alebo zo [sady 0805 R+C v Drotiku](https://www.drotik-elektro.sk/arduino-platforma/1367-ultimate-sada-0805-rezistorov-a-kondenzatorov-3025-700-suciastok-v-puzdre.html) |
| R1 | 1 | 1 kΩ 0805 – [SOS electronic](https://www.soselectronic.com/sk-sk/products/yageo/r0805-1-1-k-reel-rc0805fr-071kl-1-117323) | DETECT |
| J1, J2 | 1+1 | v1: JST XH 4-pin + 3-pin, rovný (B4B-XH-A + B3B-XH-A) – Drotik [4-pin](https://www.drotik-elektro.sk/arduino-platforma/75022-jst-xh-2-54-mm-4-pin-konektor-na-dps-rovny.html), [3-pin](https://www.drotik-elektro.sk/arduino-platforma/75021-jst-xh-2-54-mm-3-pin-konektor-na-dps-rovny.html); v2: dutinková lišta 1×4 a 1×3, 2,54 mm | |
| káble | 2 | v1: XH 4P–4P a XH 3P–3P, **pin 1 na pin 1** – my sme použili tieto z Drotika: [4-pin](https://www.drotik-elektro.sk/arduino-platforma/3179-jst-xh-2-54-mm-4-pin-vodic-samica.html), [3-pin](https://www.drotik-elektro.sk/arduino-platforma/3096-jst-xh-2-54-mm-3-pin-vodic-samica.html) | veľa hotových káblov je prekrížených – over multimetrom |
| hadičky | | silikónové, k tlakovým hrdlám „1“ a „2“ jednotky – naša má vonkajší priemer cca 5 mm a vnútorný cca 4 mm; najbližšia v Drotiku: [3 × 5 mm](https://www.drotik-elektro.sk/arduino-platforma/121322-silikonova-hadicka-3-x-5-mm-1-meter.html) | musí tesne sedieť na snímači aj na hrdle – over si to |

Prečo 125 Pa: návod Pluggit PluggEasy ASPV (s. 34–36) uvádza na hrdlách 7–77 Pa pri 80–380 m³/h, rozsah 125 Pa stačí a má 4× jemnejšie rozlíšenie ako 500 Pa. Na našej jednotke bol najvyšší tlak pri Booste (222 m³/h) 30 Pa.

## Doska

| Verzia | Priečinok | Stav |
|---|---|---|
| **v1** – 80 × 42 mm, 4× M3, pripája sa dvomi káblami XH | [`pcb-v1/`](pcb-v1/) | **postavená a funkčná** |
| v2 – pásik 19 × 106,5 mm, nasúva sa priamo na J14 a J34 ako originál | [`pcb-v2/`](pcb-v2/) | **neotestovaná** (najprv odmeraj rozostup J14–J34, pozri `pcb-notes.sk.md`) |

V každom priečinku je doska pre KiCad 10, Gerber ZIP pre JLCPCB (2 vrstvy, 1,6 mm, HASL), náhľady, PDF na papierovú skúšku 1:1 a generátor v Pythone (`build_pcb*.py`, spúšťa sa Pythonom z KiCadu). DRC: 0 porušení. Pätica SDP81x je v `servoflow.pretty/`.

Pred objednaním: vytlač `tlac_1ku1.pdf` v mierke 100 % a prilož skutočný SDP810 (pätica je kreslená podľa obr. 3 v datasheete).

## Montáž

1. **Odpoj napájanie.**
2. Upevni dosku, J1→J14 a J2→J34 káblami 1:1.
3. Hadičky z každého snímača k tlakovým hrdlám jednotky. Na našej jednotke je **hrdlo „2“ odťah**.
4. Hadičky veď tak, aby kondenzát stekal späť do jednotky, nie do snímača. Bez zalomení, nič nesmie privrieť kryt.
5. Zapni. Doska modul nájde sama, nič sa nenastavovalo, žiadny DIP prepínač.

## Prvé spustenie – čo čakať

- Po zapnutí bežia ventilátory rýchlo a jednotka ich pomaly dovedie na cieľ. U nás to trvalo ~6 min.
- Počas toho môže jednotka hlásiť všeobecný alarm (**tri LED blikajú**, v Modbuse „aktívny alarm“). Sám zhasol, keď prietok dosiahol cieľ. *(Odhad: „prietok nedosiahnutý“, v dokumentácii nepotvrdené.)*
- **Prehodené hadičky:** tlak tej vetvy je záporný, jednotka nevidí prietok a ženie ventilátor naplno (u nás 3 100 ot/min). Prehoď hadičky na tom snímači. U nás sa to stalo na hrdle 2.
- **Zamenené zbernice:** zmena jedného ventilátora mení údaj druhej vetvy. Overili sme to zastavením ventilátorov (Snooze) a sledovaním, ktorý údaj nasleduje ktorý ventilátor.

## Nové údaje v Modbuse

Tieto input registre boli pred osadením modulu nulové (adresa ESPHome; číslovanie v manuáli = +30001):

| Adr. | Význam | Typ | Pozn. |
|---|---|---|---|
| 68 | Rozdielový tlak odťah | S16, ×0,1 Pa *(mierka = odhad)* | záporný = prehodené hadičky |
| 69 | Prietok odťah, m³/h | U16 | ≈ 13,8 · √(reg. 68) na našej jednotke |
| 70 | Napätie motora odťah | ×0,1 V | ako reg. 59 |
| 71 | Rozdielový tlak prívod | S16, ×0,1 Pa *(odhad)* | |
| 72 | Prietok prívod, m³/h | U16 | ≈ 10,9 · √(reg. 71) |
| 73 | Napätie motora prívod | ×0,1 V | ako reg. 60 |
| 76 | Cieľový prietok, m³/h | U16 | |

Diskrétne vstupy 16 a 32 sa zmenili z 0 na 1 (význam neznámy, možno „modul prítomný“).
S ServoFlow ukazujú staršie registre 106/107 („Airflow Supply/Extract“) **cieľ**, nie meranie.

Všetky sú v [`../esphome/sabik350.yaml`](../esphome/sabik350.yaml) ako snímače `ServoFlow …`.

## Výsledky

| | Pred klonom (medián, 7 dní) | S klonom |
|---|---|---|
| Prívod | 950 ot/min, 2,5 V | 1 340–1 400 ot/min, 3,7–3,9 V → ~97 m³/h namerané |
| Odťah | 956 ot/min, 2,5 V | ~730 ot/min, 1,6–1,7 V → ~100 m³/h namerané |
| Boost 3,5 min | – | odťah 222 m³/h (za 1,5 min), prívod 203 m³/h (ešte stúpal), max 30 Pa, bez alarmu |

Neoverené: absolútna presnosť (potreboval by sa anemometer na výustkách), správanie pri zanesenom filtri, nočný režim.

## Vývojové nástroje

[`../tools/`](../tools/): pasívny I²C sniffer (ESP32-C3) a emulátory SDP810 (Arduino aj ESPHome), ktorými sme overili protokol pred kúpou snímačov.
