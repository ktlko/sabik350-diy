# Doska klonu ServoFlow (SABIK-NEMBUS-SF)

V priečinku sú dve verzie:

- **v2 (`v2/`), tvar ako originál.** Úzky pásik 19 × 106,5 mm, ktorý sa zasunie priamo na J14 (40a) a J34 (40b). Snímač 1 je na jednom konci, snímač 2 na druhom a medzi nimi sú zásuvky. Podľa obrázka v návode SABIK-NEMBUS-SF (str. 5) sa originál zasúva do konektorov 40a/40b rovnako.
- **v1 (koreň priečinka).** Doska 80 × 42 mm, ktorá sa pripája káblami XH. Popis nižšie.

## v2: zásuvný modul

Pohľad zhora na dosku rekuperácie (relé je vľavo od J14 a J34):

```
  ┌───────────┐
  │    S1     │  snímač 1 (zbernica 1, prívod?)
  │  ▪ SCL1   │
  └───────────┘
   J14 ▪ 1 SCL1      ← zásuvka 1x4 zospodu, sadne na J14
       ● 2 SDA1
       ● 3 SCL2
       ● 4 SDA2
       (30,5 mm)
   J34 ▪ 1 VCC  R1  ← zásuvka 1x3 zospodu, sadne na J34
       ● 2 DETECT
       ● 3 GND
  ┌───────────┐
  │    S2     │  snímač 2 (zbernica 2, odvod?)
  └───────────┘
```

**Pred objednaním odmeraj** (posuvkou, na doske rekuperácie):

1. Vzdialenosť stredov **J14 pin 1 a J34 pin 1**. Doska počíta s **30,5 mm**.
2. Bočný posun radu pinov J34 voči J14. Doska počíta s posunom **1,5 mm** smerom od relé.
3. Či je nad J14 a pod J34 aspoň 35 mm voľného miesta na snímače. Doska je široká 19 mm a vľavo od pinov presahuje len 2,5 mm, smerom k relé.

Ak sa niektorý rozmer líši, uprav `J34_DY` a `J34_DX` na začiatku `build_pcb_v2.py`, spusti skript a znova vygeneruj Gerber súbory. Najjednoduchšie je, keď mi rozmery pošleš a ja to urobím.

Kontrola na papieri: vytlač `v2/tlac_1ku1.pdf` v mierke 100 %, pichni otvormi J1/J2 na kolíky J14/J34 a pozri, či sa trafia.

**Súčiastky v2:**

| Ozn. | Ks | Súčiastka | Pozn. |
|---|---|---|---|
| S1, S2 | 2 | Sensirion SDP810-125Pa | spájkovať ručne, nie reflow |
| C1, C2 | 2 | 100 nF 0805 X7R | zospodu |
| R1 | 1 | 1 kΩ 0805 | zhora, DETECT |
| J1 | 1 | zásuvková lišta 1×4, rozteč 2,54 mm (dutinková, „female header“) | **spájkuje sa zospodu** |
| J2 | 1 | zásuvková lišta 1×3, rozteč 2,54 mm | **spájkuje sa zospodu** |

Na kolíky XH (rozteč 2,50 mm) sadne dutinková lišta s roztečou 2,54 mm. Na 4 pinoch je rozdiel len 0,12 mm a podobne sedí aj Dupont.

**Zásuvky J1 a J2 osaď zospodu dosky** (sú na strane bez snímačov) a spájkuj ich zhora. Najprv ich nasuň na J14/J34, potom na ne polož dosku a až potom spájkuj. Tak sa vyrovnajú presne na kolíky.

Súbory v2: `v2/servoflow-klon-v2-gerber.zip` (pre JLCPCB: 2 vrstvy, 1,6 mm), `v2/servoflow-klon-v2.kicad_pcb`, `v2/nahlad_vrch.png`, `v2/nahlad_spodok.png`, `v2/tlac_1ku1.pdf` a `build_pcb_v2.py`. DRC: 0 porušení, 0 nespojených položiek.

---

# v1: doska na káble XH

Dvojvrstvová doska 80 × 42 mm, hrúbka 1,6 mm, so štyrmi montážnymi otvormi M3 (3,5 mm od okrajov). Nesie dva snímače Sensirion SDP810-125Pa. Doska rekuperácie ich vidí ako modul ServoFlow.

## Zapojenie

```
J1 (XH 4P) ──kábel 1:1──> J14 na doske rekuperácie
  1 SCL1 ── S1 pin 1 (SCL)
  2 SDA1 ── S1 pin 4 (SDA)
  3 SCL2 ── S2 pin 1 (SCL)
  4 SDA2 ── S2 pin 4 (SDA)

J2 (XH 3P) ──kábel 1:1──> J34 na doske rekuperácie
  1 VCC 3,3 V ── S1 pin 2, S2 pin 2, C1, C2, R1
  2 DETECT    ── R1 (1 kΩ) ── VCC
  3 GND       ── S1 pin 3, S2 pin 3, C1, C2 (plocha na oboch vrstvách)
```

- Pull-up rezistory na I²C sú na doske rekuperácie, na tejto doske nie sú.
- Obidva snímače majú adresu 0x25. Každý je na vlastnej zbernici.
- S1 je prívod (zbernica 1), S2 je odvod (zbernica 2). Priradenie je odvodené z testu emulátorom a treba ho overiť.

## Súčiastky (BOM)

| Ozn. | Ks | Súčiastka | Púzdro | Pozn. |
|---|---|---|---|---|
| S1, S2 | 2 | Sensirion **SDP810-125Pa** | THT, hadičky Ø 3,5–5,2 mm | spájkovať ručne, **nie reflow** |
| C1, C2 | 2 | 100 nF, 16 V+, X7R | 0805 | |
| R1 | 1 | 1 kΩ | 0805 | DETECT |
| J1 | 1 | JST **B4B-XH-A** | XH 2,50 mm, vertikálny | |
| J2 | 1 | JST **B3B-XH-A** | XH 2,50 mm, vertikálny | |
| kábel | 1 | XH 4P – XH 4P, **pin 1 na pin 1** | | do J14 |
| kábel | 1 | XH 3P – XH 3P, **pin 1 na pin 1** | | do J34 |
| H1–H4 | 4 | skrutka M3 a dištančný stĺpik | | |

**Pozor na hotové káble:** časť z nich je prekrížená, teda pin 1 ide na pin N. Pred zapojením multimetrom over, že pin 1 je spojený s pinom 1.

## Výroba (JLCPCB)

- Nahraj súbor `servoflow-klon-gerber.zip`.
- Nastavenia: 2 vrstvy, 1,6 mm, HASL, ľubovoľná farba. Ostatné nechaj na predvolených hodnotách.
- Súčiastky sú na ručné spájkovanie. SDP810 sa podľa datasheetu nesmie spájkovať reflow. Pri spájkovaní chráň otvory snímača pred cínom a tavidlom.

## Pred objednaním

1. **Vytlač `tlac_1ku1.pdf` v mierke 100 %** (bez prispôsobenia stránke) a **prilož na papier skutočný SDP810**, ak ho už máš. Rozmiestnenie otvorov pre nožičky a piny je odčítané z obrázka 3 v datasheete SDP8xx v1.1 a nie je overené na reálnom kuse. Otvory pre nožičky majú rezervu 2,2 mm.
2. Over, že sa doska zmestí na miesto pri tlakových vývodoch a že hadičky dosiahnu na „Differenzdruckstutzen 1/2“.

## Po osadení

- Snímač má vývody **High a Low**. Ak doska rekuperácie po zapojení hlási alarm ServoFlow alebo ventilátory idú na maximum, **prehoď hadičky** na danom snímači. Ide o polaritu tlaku.
- Emulátor ESP (`esphome/sdp-emu.yaml`) už ukázal, že doska rekuperácie snímač bez kontroly ID prijme a reguluje podľa neho.

## Súbory

- `build_pcb.py`: generátor dosky. Spúšťa sa cez `"C:\Program Files\KiCad\10.0\bin\python.exe" build_pcb.py`.
- `servoflow-klon.kicad_pcb`: doska pre KiCad 10. DRC: 0 porušení, 0 nespojených položiek.
- `servoflow.pretty/`: pätica SDP81x podľa datasheetu.
- `servoflow-klon-gerber.zip` a `gerber/`: výrobné podklady.
- `nahlad_vrch.png`, `nahlad_spodok.png`: náhľady dosky.
- `tlac_1ku1.pdf`: výtlačok na papierovú skúšku rozmerov.
