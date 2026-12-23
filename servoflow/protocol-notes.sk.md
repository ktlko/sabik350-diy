# Klon SABIK-NEMBUS-SF (Pluggit ASP-SF ServoFlow) – zapojenie

Zistené logickým analyzátorom 11.12.2026 (doska bez modulu, DETECT cez 1 kΩ na 3,3 V).

## Čo doska robí
- Dve samostatné I²C zbernice, logika 3,3 V, pull-upy sú na doske.
- Na oboch volá adresu **0x25** (bajt 0x4A = zápis) → Sensirion **SDP8xx digitálny** (SDP810).
- Hodiny pomalé (~10–15 kHz), pokusy cca každých 30–250 ms.
- Bez signálu DETECT doska modul nehľadá (žiadna komunikácia, žiadna chyba).

## Konektory na doske (číslované zhora nadol podľa fotky)

**J14 (4 piny, horný)**

| Pin | Kanál analyzátora | Funkcia |
|---|---|---|
| 1 | CH2 / D1 | SCL1 |
| 2 | CH1 / D0 | SDA1 |
| 3 | CH3 / D2 | SCL2 |
| 4 | CH4 / D3 | SDA2 |

**J34 (3 piny, dolný)**

| Pin | Funkcia |
|---|---|
| 1 | VCC 3,3 V |
| 2 | DETECT (na doske 8 kΩ na GND) |
| 3 | GND |

## Zapojenie klonu

SDP810 vývody (datasheet SDP8xx-Digital, tab. 1): 1 = SCL, 2 = VDD, 3 = GND, 4 = SDA.

| Snímač | SDP pin 1 SCL | pin 2 VDD | pin 3 GND | pin 4 SDA |
|---|---|---|---|---|
| Snímač 1 (zbernica 1) | J14.1 | J34.1 | J34.3 | J14.2 |
| Snímač 2 (zbernica 2) | J14.3 | J34.1 | J34.3 | J14.4 |

- **DETECT:** J34.2 → 1 kΩ → J34.1 (3,3 V).
- 100 nF medzi VDD a GND pri každom snímači.
- Pull-upy na SDA/SCL **nepridávať**, sú na doske.
- Káble čo najkratšie.

## Diely
- 2× Sensirion **SDP810-125Pa** (digitálny, prípojka na hadičky). Dôvod: manuál PluggEasy ASPV, s. 34–36 – na tlakových hrdlách 1/2 je pri 80–380 m³/h len 7–77 Pa (ASPV2.0 pri 250 m³/h: 34–52 Pa, s predohrevom 77 Pa), takže 125 Pa rozsah stačí a má 4× jemnejšie rozlíšenie.
- 1× odpor 1 kΩ, 2× kondenzátor 100 nF
- konektory 4-pin + 3-pin do J14/J34 (rozteč ešte zmerať)
- malá doska plošných spojov / prototypová doska, hadičky

## Neoverené
- Rozsah 125 Pa vs 500 Pa – overí sa zachytením komunikácie s pripojeným snímačom.
- Ktorá zbernica patrí tlakovému hrdlu 1 a ktorá 2 – overiť po zapojení (prípadne prehodiť hadičky).
- Predpoklad CH1 = D0 v PulseView.
