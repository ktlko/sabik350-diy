# SABIK 350 – úplná mapa Modbus adries (19. 12. 2026)

Všetky hodnoty sú v [modbus-map.sk.csv](modbus-map.sk.csv) (otvoríš v Exceli, jeden riadok = jedna adresa). Tu sú adresy so známym významom a všetky nenulové.

**Istota:** *manuál* = opísané výrobcom; *overené* = potvrdené pokusom alebo históriou; *odhad* = odvodené z hodnôt; *neznáme* = iba prečítaná hodnota.
**Adresa** je pre ESPHome (od 0). Manuál čísluje od 1: adresa 25 pri meraniach = 30026.

**Nezapisuj do adries, ktoré nie sú z manuálu.** Môžu to byť výrobné a kalibračné nastavenia.

## Rozsahy
| typ | platné adresy | počet |
|---|---|---|
| Prepínače | 0–115 | 116 |
| Stavy | 0–36 | 37 |
| Nastavenia | 0–1153 | 1154 |
| Merania | 0–136 | 137 |

Nad týmito rozsahmi sa skúšali len vzorky (nie každá adresa). Vo väčšine jednotka hlási, že adresa neexistuje. Nastavenia od 26000 a merania od 36000 vyššie odpovedajú vždy 0.

Hodnoty sa čítali postupne medzi 9:33 a 10:20, nie v jednom okamihu. Stĺpce Auto / Boost / Nízky sú z porovnania režimov; ostatné sa pri ňom nečítali alebo sa nezmenili.

## Merania (input, len čítanie)
| adresa | manuál | hodnota | Auto / Boost / Nízky | význam | istota |
|---|---|---|---|---|---|
| 0 | 30001 | 12 |  | Interval filtra (mesiace) | odhad |
| 1 | 30002 | 162 |  | Dni od výmeny filtra (6.12.: 150, dnes 162) | overené počas 12 dní |
| 2 | 30003 | 197 |  | Zostávajúce dni filtra (6.12.: 209, dnes 197) | overené počas 12 dní |
| 3 | 30004 | 19 |  |  | neznáme |
| 4 | 30005 | 0 |  | Chyba komunikácie | manuál |
| 5 | 30006 | 0 |  | Stav odmrazovania | manuál |
| 15 | 30016 | -30 |  |  | neznáme |
| 21 | 30022 | 158 |  |  | neznáme |
| 25 | 30026 | 224 | 222 / 223 / 222 | Teplota odťah (×0,1 °C) | manuál |
| 26 | 30027 | 196 | 197 / 195 / 196 | Teplota odpadový (×0,1 °C) | manuál |
| 27 | 30028 | 155 |  | Teplota vonku (×0,1 °C) | manuál |
| 28 | 30029 | 227 | 224 / 224 / 226 | Teplota prívod (×0,1 °C) | manuál |
| 29 | 30030 | 49 | 49 / 48 / 49 | Vlhkosť odťah (%) | manuál |
| 30 | 30031 | 59 |  | Vlhkosť odpadový (%) | manuál |
| 31 | 30032 | 59 |  | Vlhkosť vonku (%) | manuál |
| 32 | 30033 | 42 |  | Vlhkosť prívod (%) | manuál |
| 33 | 30034 | 17 |  |  | neznáme |
| 34 | 30035 | 1 |  |  | neznáme |
| 35 | 30036 | 22 |  |  | neznáme |
| 46 | 30047 | 16212 |  | Motohodiny ventilátora (6.12.: 15920) | overené (za 2 h pribudli 2) |
| 48 | 30049 | 16213 |  | Motohodiny ventilátora (6.12.: 15921) | odhad |
| 50 | 30051 | 29 |  | Počítadlo (6.12.: 28) | odhad |
| 52 | 30053 | 30 |  | Počítadlo (6.12.: 29) | odhad |
| 54 | 30055 | 759 |  | Počítadlo (6.12.: 758) | odhad |
| 56 | 30057 | 759 |  | Počítadlo (6.12.: 758) | odhad |
| 58 | 30059 | 11 |  |  | neznáme |
| 59 | 30060 | 24 | 24 / 59 / 21 | Napätie motora odťah (×0,1 V) | manuál |
| 60 | 30061 | 24 | 24 / 59 / 21 | Napätie motora prívod (×0,1 V) | manuál |
| 61 | 30062 | 923 | 939 / 2023 / 860 | Otáčky odťah | manuál |
| 62 | 30063 | 919 | 938 / 2010 / 861 | Otáčky prívod | manuál |
| 63 | 30064 | 0 |  | Poloha by-passu | manuál |
| 78 | 30079 | 80 |  | Cieľ vlhkosti z potenciometra 35 (%) | overené |
| 79 | 30080 | 82 | 82 / 79 / 82 |  | neznáme |
| 80 | 30081 | 1700 |  | Cieľ VOC z potenciometra 35 (ppm) | overené |
| 81 | 30082 | 488 | 502 / 511 / 517 | CO2 prijaté zo snímača VOC (ppm) | overené |
| 82 | 30083 | 74 | 75 / 75 / 76 |  | neznáme |
| 87 | 30088 | 0 | 0 / 222 / 0 | Prietok boostu (m³/h), mimo boostu 0 | overené |
| 88 | 30089 | 171 |  | Menovitý prietok V3 (m³/h) | odhad |
| 90 | 30091 | 5 | 5 / 8 / 1 | Aktuálny režim | manuál |
| 91 | 30092 | 2 |  |  | neznáme |
| 92 | 30093 | 1 |  |  | neznáme |
| 93 | 30094 | 171 |  | Prietok podľa hodinového rozvrhu 119/171 (m³/h), NIE dni filtra | overené |
| 94 | 30095 | 0 |  | Žiadaná rýchlosť v ručnom režime (%) | odhad |
| 97 | 30098 | 951 | 959 / 959 / 945 |  | neznáme |
| 98 | 30099 | 993 | 982 / 982 / 971 |  | neznáme |
| 99 | 30100 | 892 | 901 / 901 / 887 |  | neznáme |
| 100 | 30101 | 947 | 936 / 936 / 926 |  | neznáme |
| 101 | 30102 | 82 | 82 / 0 / 109 |  | neznáme |
| 103 | 30104 | 1755 | 1775 / 1775 / 1755 |  | neznáme |
| 106 | 30107 | 79 | 82 / 222 / 71 | Prietok odťah (m³/h) | overené |
| 107 | 30108 | 79 | 82 / 222 / 71 | Prietok prívod (m³/h) | overené |
| 111 | 30112 | 340 |  |  | neznáme |
| 112 | 30113 | 300 |  |  | neznáme |
| 113 | 30114 | 240 |  |  | neznáme |
| 114 | 30115 | 180 |  |  | neznáme |
| 115 | 30116 | 120 |  |  | neznáme |
| 116 | 30117 | 60 |  |  | neznáme |
| 118 | 30119 | 368 |  |  | neznáme |
| 119 | 30120 | 391 |  |  | neznáme |
| 120 | 30121 | 378 |  |  | neznáme |
| 121 | 30122 | 387 |  |  | neznáme |
| 122 | 30123 | 368 |  |  | neznáme |
| 123 | 30124 | 326 |  |  | neznáme |
| 125 | 30126 | 425 |  |  | neznáme |
| 126 | 30127 | 434 |  |  | neznáme |
| 127 | 30128 | 435 |  |  | neznáme |
| 128 | 30129 | 452 |  |  | neznáme |
| 129 | 30130 | 466 |  |  | neznáme |
| 130 | 30131 | 408 |  |  | neznáme |
| 133 | 30134 | 50 |  |  | neznáme |
| 134 | 30135 | 1 |  |  | neznáme |
| 135 | 30136 | 1 |  |  | neznáme |

Neznáme s hodnotou 0: 6–14, 16–20, 22–24, 36–45, 47, 49, 51, 53, 55, 57, 64–77, 83–86, 89, 95–96, 102, 104–105, 108–110, 117, 124, 131–132, 136

## Nastavenia (holding, čítanie aj zápis)
| adresa | manuál | hodnota | Auto / Boost / Nízky | význam | istota |
|---|---|---|---|---|---|
| 0 | 40001 | 1 |  | Modbus adresa | manuál |
| 1 | 40002 | 192 |  | Rýchlosť (192 = 19200) | manuál |
| 2 | 40003 | 0 |  | Parita | manuál |
| 3 | 40004 | 12 |  | Interval filtra (mesiace) | odhad |
| 4 | 40005 | 60 |  |  | neznáme |
| 5 | 40006 | 50 |  |  | neznáme |
| 6 | 40007 | 120 |  |  | neznáme |
| 7 | 40008 | 5 |  |  | neznáme |
| 8 | 40009 | 5 |  |  | neznáme |
| 23 | 40024 | -60 |  |  | neznáme |
| 24 | 40025 | -30 |  |  | neznáme |
| 26 | 40027 | 30 |  |  | neznáme |
| 27 | 40028 | 30 |  |  | neznáme |
| 28 | 40029 | 42 |  |  | neznáme |
| 29 | 40030 | 5 |  |  | neznáme |
| 30 | 40031 | 5 |  |  | neznáme |
| 31 | 40032 | 60 |  |  | neznáme |
| 32 | 40033 | 40 |  |  | neznáme |
| 33 | 40034 | 20 |  |  | neznáme |
| 34 | 40035 | 101 |  |  | neznáme |
| 36 | 40037 | 30 |  |  | neznáme |
| 37 | 40038 | 5 |  |  | neznáme |
| 38 | 40039 | 5 |  |  | neznáme |
| 39 | 40040 | 90 |  |  | neznáme |
| 40 | 40041 | 30 |  |  | neznáme |
| 41 | 40042 | 60 |  |  | neznáme |
| 42 | 40043 | 5 |  |  | neznáme |
| 43 | 40044 | 60 |  |  | neznáme |
| 44 | 40045 | 40 |  |  | neznáme |
| 45 | 40046 | 20 |  |  | neznáme |
| 46 | 40047 | 40 |  |  | neznáme |
| 47 | 40048 | 20 |  |  | neznáme |
| 48 | 40049 | 19 |  | Deň | manuál |
| 49 | 40050 | 12 |  | Mesiac | manuál |
| 50 | 40051 | 2026 |  | Rok | manuál |
| 51 | 40052 | 9 |  | Hodina | manuál |
| 52 | 40053 | 36 |  | Minúta | manuál |
| 53 | 40054 | 18 | 23 / 23 / 36 | Sekunda | manuál |
| 54 | 40055 | 101 |  |  | neznáme |
| 55 | 40056 | 101 |  |  | neznáme |
| 56 | 40057 | 7 |  | Časovač ručného by-passu (h) | manuál |
| 57 | 40058 | 1 |  |  | neznáme |
| 58 | 40059 | 2 |  |  | neznáme |
| 59 | 40060 | 8 |  |  | neznáme |
| 60 | 40061 | 5 |  |  | neznáme |
| 63 | 40064 | 130 |  | By-pass: min. vonku (×0,1 °C) | manuál |
| 64 | 40065 | 16 |  |  | neznáme |
| 65 | 40066 | 225 |  | By-pass: min. odťah (×0,1 °C) | manuál |
| 66 | 40067 | 16 |  |  | neznáme |
| 67 | 40068 | 30 |  | By-pass: min. rozdiel (×0,1 °C) | manuál |
| 71 | 40072 | 8 |  |  | neznáme |
| 72 | 40073 | 130 |  | Teplota letného režimu (×0,1 °C) | odhad |
| 75 | 40076 | 5 |  |  | neznáme |
| 76 | 40077 | 100 |  |  | neznáme |
| 77 | 40078 | 45 |  | Auto vlhkosť: spodná hranica (%) | odhad |
| 78 | 40079 | 80 |  | Auto vlhkosť: horná hranica (%) | odhad |
| 79 | 40080 | 42 |  | Auto vlhkosť: prietok pri spodnej hranici (%) | odhad |
| 80 | 40081 | 100 |  | Auto vlhkosť: prietok pri hornej hranici (%) | odhad |
| 81 | 40082 | 450 |  | Auto VOC: spodná hranica (ppm) | odhad |
| 82 | 40083 | 1500 |  | Auto VOC: horná hranica (ppm) | odhad |
| 83 | 40084 | 42 |  | Auto VOC: prietok pri spodnej hranici (%) | odhad |
| 84 | 40085 | 100 |  | Auto VOC: prietok pri hornej hranici (%) | odhad |
| 85 | 40086 | 70 |  |  | neznáme |
| 86 | 40087 | 42 |  |  | neznáme |
| 87 | 40088 | 100 |  |  | neznáme |
| 89 | 40090 | 10 |  |  | neznáme |
| 121 | 40122 | 100 |  |  | neznáme |
| 122 | 40123 | 50 |  |  | neznáme |
| 123 | 40124 | 7 |  |  | neznáme |
| 124 | 40125 | 4 |  |  | neznáme |
| 126 | 40127 | 60 |  |  | neznáme |
| 127 | 40128 | 130 |  | Boost 130 % z V3 (171 → 222 m³/h) | odhad |
| 128 | 40129 | 250 |  |  | neznáme |
| 129 | 40130 | 70 |  | Stupeň V2 = 70 % z V3 (119 m³/h) | odhad |
| 130 | 40131 | 42 |  | Stupeň V1 = 42 % z V3 (71 m³/h) | odhad |
| 132 | 40133 | 3 | 3 / 3 / 0 | Zvolený prietok (6 = nedokumentované, hlási sa v Auto) | manuál |
| 133–300 | 40134–40301 | 2 alebo 3 | | Týždenný program, 7 × 24 hodín (2 = V2, 3 = V3) | odhad |
| 301 | 40302 | 2 |  |  | neznáme |
| 304 | 40305 | 1 |  |  | neznáme |
| 306 | 40307 | 10 |  |  | neznáme |
| 1001 | 41002 | 50 |  |  | neznáme |
| 1002 | 41003 | 120 |  |  | neznáme |
| 1003 | 41004 | 5 |  |  | neznáme |
| 1004 | 41005 | 5 |  |  | neznáme |
| 1019 | 41020 | -60 |  |  | neznáme |
| 1020 | 41021 | -30 |  |  | neznáme |
| 1022 | 41023 | 30 |  |  | neznáme |
| 1023 | 41024 | 30 |  |  | neznáme |
| 1024 | 41025 | 42 |  |  | neznáme |
| 1025 | 41026 | 30 |  |  | neznáme |
| 1026 | 41027 | 90 |  |  | neznáme |
| 1027 | 41028 | 30 |  |  | neznáme |
| 1028 | 41029 | 1 |  |  | neznáme |
| 1029 | 41030 | 1 |  |  | neznáme |
| 1030 | 41031 | 8 |  |  | neznáme |
| 1031 | 41032 | 5 |  |  | neznáme |
| 1034 | 41035 | 130 |  |  | neznáme |
| 1035 | 41036 | 230 |  |  | neznáme |
| 1036 | 41037 | 30 |  |  | neznáme |
| 1041 | 41042 | 341 |  |  | neznáme |
| 1042 | 41043 | 429 |  |  | neznáme |
| 1043 | 41044 | 50 |  |  | neznáme |
| 1044 | 41045 | 5 |  |  | neznáme |
| 1045 | 41046 | 100 |  |  | neznáme |
| 1046 | 41047 | 30 |  |  | neznáme |
| 1047 | 41048 | 5 |  |  | neznáme |
| 1048 | 41049 | 70 |  |  | neznáme |
| 1050 | 41051 | 253 |  |  | neznáme |
| 1051 | 41052 | 3667 |  |  | neznáme |
| 1053 | 41054 | 253 |  |  | neznáme |
| 1054 | 41055 | 3667 |  |  | neznáme |
| 1069 | 41070 | 140 |  | Najmenší prietok V3 (m³/h) | odhad |
| 1070 | 41071 | 260 |  | Najväčší prietok V3 (m³/h) | odhad |
| 1071 | 41072 | 250 |  |  | neznáme |
| 1075 | 41076 | 7 |  |  | neznáme |
| 1076 | 41077 | 140 |  | Tabuľka potenciometra 27, poloha 1/16: prietok V3 (m³/h) | odhad |
| 1077 | 41078 | 148 |  | Tabuľka potenciometra 27, poloha 2/16: prietok V3 (m³/h) | odhad |
| 1078 | 41079 | 156 |  | Tabuľka potenciometra 27, poloha 3/16: prietok V3 (m³/h) | odhad |
| 1079 | 41080 | 164 |  | Tabuľka potenciometra 27, poloha 4/16: prietok V3 (m³/h) | odhad |
| 1080 | 41081 | 171 |  | Tabuľka potenciometra 27, poloha 5/16: prietok V3 (m³/h) | odhad |
| 1081 | 41082 | 179 |  | Tabuľka potenciometra 27, poloha 6/16: prietok V3 (m³/h) | odhad |
| 1082 | 41083 | 187 |  | Tabuľka potenciometra 27, poloha 7/16: prietok V3 (m³/h) | odhad |
| 1083 | 41084 | 195 |  | Tabuľka potenciometra 27, poloha 8/16: prietok V3 (m³/h) | odhad |
| 1084 | 41085 | 203 |  | Tabuľka potenciometra 27, poloha 9/16: prietok V3 (m³/h) | odhad |
| 1085 | 41086 | 211 |  | Tabuľka potenciometra 27, poloha 10/16: prietok V3 (m³/h) | odhad |
| 1086 | 41087 | 219 |  | Tabuľka potenciometra 27, poloha 11/16: prietok V3 (m³/h) | odhad |
| 1087 | 41088 | 226 |  | Tabuľka potenciometra 27, poloha 12/16: prietok V3 (m³/h) | odhad |
| 1088 | 41089 | 234 |  | Tabuľka potenciometra 27, poloha 13/16: prietok V3 (m³/h) | odhad |
| 1089 | 41090 | 242 |  | Tabuľka potenciometra 27, poloha 14/16: prietok V3 (m³/h) | odhad |
| 1090 | 41091 | 250 |  | Tabuľka potenciometra 27, poloha 15/16: prietok V3 (m³/h) | odhad |
| 1091 | 41092 | 260 |  | Tabuľka potenciometra 27, poloha 16/16: prietok V3 (m³/h) | odhad |
| 1092 | 41093 | 60 |  | Tabuľka potenciometra 35, poloha 1/16: vlhkosť (%) | odhad |
| 1093 | 41094 | 62 |  | Tabuľka potenciometra 35, poloha 2/16: vlhkosť (%) | odhad |
| 1094 | 41095 | 64 |  | Tabuľka potenciometra 35, poloha 3/16: vlhkosť (%) | odhad |
| 1095 | 41096 | 66 |  | Tabuľka potenciometra 35, poloha 4/16: vlhkosť (%) | odhad |
| 1096 | 41097 | 68 |  | Tabuľka potenciometra 35, poloha 5/16: vlhkosť (%) | odhad |
| 1097 | 41098 | 70 |  | Tabuľka potenciometra 35, poloha 6/16: vlhkosť (%) | odhad |
| 1098 | 41099 | 72 |  | Tabuľka potenciometra 35, poloha 7/16: vlhkosť (%) | odhad |
| 1099 | 41100 | 74 |  | Tabuľka potenciometra 35, poloha 8/16: vlhkosť (%) | odhad |
| 1100 | 41101 | 76 |  | Tabuľka potenciometra 35, poloha 9/16: vlhkosť (%) | odhad |
| 1101 | 41102 | 78 |  | Tabuľka potenciometra 35, poloha 10/16: vlhkosť (%) | odhad |
| 1102 | 41103 | 80 |  | Tabuľka potenciometra 35, poloha 11/16: vlhkosť (%) | odhad |
| 1103 | 41104 | 82 |  | Tabuľka potenciometra 35, poloha 12/16: vlhkosť (%) | odhad |
| 1104 | 41105 | 84 |  | Tabuľka potenciometra 35, poloha 13/16: vlhkosť (%) | odhad |
| 1105 | 41106 | 86 |  | Tabuľka potenciometra 35, poloha 14/16: vlhkosť (%) | odhad |
| 1106 | 41107 | 88 |  | Tabuľka potenciometra 35, poloha 15/16: vlhkosť (%) | odhad |
| 1107 | 41108 | 90 |  | Tabuľka potenciometra 35, poloha 16/16: vlhkosť (%) | odhad |
| 1108 | 41109 | 1100 |  | Tabuľka potenciometra 35, poloha 1/16: VOC (ppm) | odhad |
| 1109 | 41110 | 1160 |  | Tabuľka potenciometra 35, poloha 2/16: VOC (ppm) | odhad |
| 1110 | 41111 | 1220 |  | Tabuľka potenciometra 35, poloha 3/16: VOC (ppm) | odhad |
| 1111 | 41112 | 1280 |  | Tabuľka potenciometra 35, poloha 4/16: VOC (ppm) | odhad |
| 1112 | 41113 | 1340 |  | Tabuľka potenciometra 35, poloha 5/16: VOC (ppm) | odhad |
| 1113 | 41114 | 1400 |  | Tabuľka potenciometra 35, poloha 6/16: VOC (ppm) | odhad |
| 1114 | 41115 | 1460 |  | Tabuľka potenciometra 35, poloha 7/16: VOC (ppm) | odhad |
| 1115 | 41116 | 1520 |  | Tabuľka potenciometra 35, poloha 8/16: VOC (ppm) | odhad |
| 1116 | 41117 | 1580 |  | Tabuľka potenciometra 35, poloha 9/16: VOC (ppm) | odhad |
| 1117 | 41118 | 1640 |  | Tabuľka potenciometra 35, poloha 10/16: VOC (ppm) | odhad |
| 1118 | 41119 | 1700 |  | Tabuľka potenciometra 35, poloha 11/16: VOC (ppm) | odhad |
| 1119 | 41120 | 1760 |  | Tabuľka potenciometra 35, poloha 12/16: VOC (ppm) | odhad |
| 1120 | 41121 | 1820 |  | Tabuľka potenciometra 35, poloha 13/16: VOC (ppm) | odhad |
| 1121 | 41122 | 1880 |  | Tabuľka potenciometra 35, poloha 14/16: VOC (ppm) | odhad |
| 1122 | 41123 | 1940 |  | Tabuľka potenciometra 35, poloha 15/16: VOC (ppm) | odhad |
| 1123 | 41124 | 2000 |  | Tabuľka potenciometra 35, poloha 16/16: VOC (ppm) | odhad |
| 1124 | 41125 | 0 |  | Tabuľka potenciometra 28, poloha 1/16: pomer prívod/odťah (%) | odhad |
| 1125 | 41126 | 4 |  | Tabuľka potenciometra 28, poloha 2/16: pomer prívod/odťah (%) | odhad |
| 1126 | 41127 | 8 |  | Tabuľka potenciometra 28, poloha 3/16: pomer prívod/odťah (%) | odhad |
| 1127 | 41128 | 12 |  | Tabuľka potenciometra 28, poloha 4/16: pomer prívod/odťah (%) | odhad |
| 1128 | 41129 | 16 |  | Tabuľka potenciometra 28, poloha 5/16: pomer prívod/odťah (%) | odhad |
| 1129 | 41130 | 20 |  | Tabuľka potenciometra 28, poloha 6/16: pomer prívod/odťah (%) | odhad |
| 1130 | 41131 | 24 |  | Tabuľka potenciometra 28, poloha 7/16: pomer prívod/odťah (%) | odhad |
| 1131 | 41132 | 28 |  | Tabuľka potenciometra 28, poloha 8/16: pomer prívod/odťah (%) | odhad |
| 1132 | 41133 | -32 |  | Tabuľka potenciometra 28, poloha 9/16: pomer prívod/odťah (%) | odhad |
| 1133 | 41134 | -28 |  | Tabuľka potenciometra 28, poloha 10/16: pomer prívod/odťah (%) | odhad |
| 1134 | 41135 | -24 |  | Tabuľka potenciometra 28, poloha 11/16: pomer prívod/odťah (%) | odhad |
| 1135 | 41136 | -20 |  | Tabuľka potenciometra 28, poloha 12/16: pomer prívod/odťah (%) | odhad |
| 1136 | 41137 | -16 |  | Tabuľka potenciometra 28, poloha 13/16: pomer prívod/odťah (%) | odhad |
| 1137 | 41138 | -12 |  | Tabuľka potenciometra 28, poloha 14/16: pomer prívod/odťah (%) | odhad |
| 1138 | 41139 | -8 |  | Tabuľka potenciometra 28, poloha 15/16: pomer prívod/odťah (%) | odhad |
| 1139 | 41140 | -4 |  | Tabuľka potenciometra 28, poloha 16/16: pomer prívod/odťah (%) | odhad |
| 1140 | 41141 | 120 |  |  | neznáme |
| 1141 | 41142 | 10 |  |  | neznáme |
| 1142 | 41143 | 25 |  |  | neznáme |
| 1143 | 41144 | 334 |  |  | neznáme |
| 1144 | 41145 | 418 |  |  | neznáme |
| 1146 | 41147 | 1000 |  |  | neznáme |
| 1149 | 41150 | 10 |  |  | neznáme |
| 1150 | 41151 | 30 |  |  | neznáme |
| 1151 | 41152 | 500 |  |  | neznáme |
| 1152 | 41153 | 2 |  |  | neznáme |
| 1153 | 41154 | 100 |  |  | neznáme |

Neznáme s hodnotou 0: 9–22, 25, 35, 61–62, 68–70, 73–74, 88, 90–120, 125, 131, 302–303, 305, 307–1000, 1005–1018, 1021, 1032–1033, 1037–1040, 1049, 1052, 1055–1068, 1072–1074, 1145, 1147–1148

## Prepínače (coils, čítanie aj zápis)
| adresa | manuál | hodnota | Auto / Boost / Nízky | význam | istota |
|---|---|---|---|---|---|
| 0 | 1 | 0 |  | Reset alarmu filtra | manuál |
| 5 | 6 | 1 |  |  | neznáme |
| 7 | 8 | 0 |  | Ručný by-pass | manuál |
| 8 | 9 | 1 |  | Povoliť automatický by-pass | manuál |
| 9 | 10 | 0 |  | Letný režim | manuál |
| 15 | 16 | 1 |  |  | neznáme |
| 16 | 17 | 0 | 0 / 1 / 0 | Ručný boost | manuál |
| 17 | 18 | 0 |  | Snooze (stop na 1 h) | manuál |
| 18 | 19 | 1 |  |  | neznáme |
| 20 | 21 | 1 |  |  | neznáme |
| 21 | 22 | 1 |  |  | neznáme |
| 25 | 26 | 1 | 1 / 1 / 0 | Automatický režim | manuál |
| 107 | 108 | 1 |  |  | neznáme |
| 112 | 113 | 1 |  |  | neznáme |

Neznáme s hodnotou 0: 1–4, 6, 10–14, 19, 22–24, 26–106, 108–111, 113–115

## Stavy (discrete, len čítanie)
| adresa | manuál | hodnota | Auto / Boost / Nízky | význam | istota |
|---|---|---|---|---|---|
| 0 | 10001 | 0 |  | Aktívny alarm | manuál |
| 1 | 10002 | 0 |  | Alarm filtra | manuál |
| 5 | 10006 | 1 |  |  | neznáme |
| 6 | 10007 | 0 |  | Porucha: snímač odťah | manuál |
| 7 | 10008 | 0 |  | Porucha: snímač odpadový | manuál |
| 8 | 10009 | 0 |  | Porucha: snímač vonku | manuál |
| 9 | 10010 | 0 |  | Porucha: snímač prívod | manuál |
| 10 | 10011 | 0 |  | Porucha: ventilátor odťah | manuál |
| 11 | 10012 | 0 |  | Porucha: ventilátor prívod | manuál |
| 12 | 10013 | 1 |  |  | neznáme |
| 14 | 10015 | 1 |  |  | neznáme |
| 15 | 10016 | 0 |  | Automatický by-pass aktívny | manuál |
| 21 | 10022 | 1 |  |  | neznáme |
| 22 | 10023 | 1 |  |  | neznáme |
| 25 | 10026 | 1 |  |  | neznáme |
| 28 | 10029 | 0 |  | Kontakt boostu | manuál |
| 29 | 10030 | 0 | 0 / 1 / 0 | Boost aktívny (1 = áno, manuál to má naopak) | overené |
| 31 | 10032 | 1 |  |  | neznáme |
| 34 | 10035 | 1 |  |  | neznáme |

Neznáme s hodnotou 0: 2–4, 13, 16–20, 23–24, 26–27, 30, 32–33, 35–36
