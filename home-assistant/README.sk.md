# Home Assistant – karta a automatizácie

*[English version](README.md)*

Všetky ID entít počítajú so zariadením ESPHome z [`../esphome/sabik350.yaml`](../esphome/sabik350.yaml) s predponou `sabik_350_`.

## Karta

Malá karta na hlavný dashboard (režim a nameraný prietok, ikony nočného režimu, by-passu a leta, farba podľa stavu: boost, filter, pauza, stop pri požiari, porucha). Ťuknutím sa otvorí okno v štýle dotykového panela jednotky: čierne sklo s bielym rámom, režim a informačný riadok, 4 teploty a vlhkosti okolo kruhu s nameraným prietokom, 6 tlačidiel režimov (Auto, Nízky, Stredný, Vysoký, Boost, Pauza 1 h), dlaždice nočného režimu, ručného by-passu, letného režimu a stopu pri požiari a tabuľka s kvalitou vzduchu, filtrom, otáčkami, nameraným prietokom, cieľom, klapkou, odmrazovaním, motohodinami a alarmom.

Z HACS treba: **button-card** a **Bubble Card**.

1. Pridaj balík [`packages/rekuperacia_karta.yaml`](packages/rekuperacia_karta.yaml) (skript `script.rekuperacia_rezim` pre tlačidlá režimov; boost a pauza sa druhým stlačením vypnú, kým platí stop pri požiari, nič sa nezmení). Potrebuje `input_boolean.rekuperacia_stop_poziar` z balíka požiaru – alebo túto podmienku zmaž.
2. Na dashboard pridaj kartu *Ručne* s [`card/card-main.yaml`](card/card-main.yaml) a ďalšiu s [`card/card-popup.yaml`](card/card-popup.yaml) (okno s hash `#rekuperacia`).

## Balíky

Daj ich do `/config/packages/` (s `homeassistant: packages: !include_dir_named packages`) a **nahraď zástupné hodnoty `YOUR_…`**.

| Súbor | Čo robí |
|---|---|
| [`rekuperacia_karta.yaml`](packages/rekuperacia_karta.yaml) | Skript režimov pre kartu. |
| [`rekuperacia_poziar.yaml`](packages/rekuperacia_poziar.yaml) | **Zastavenie vetrania pri dyme.** Ktorýkoľvek hlásič → `input_boolean.rekuperacia_stop_poziar` zapnutý → Snooze (oba ventilátory stoja) a kým platí, Snooze sa obnovuje (sám končí po 1 h), kontrola po 90 s, notifikácia na mobil s tlačidlom na obnovenie, pripomienka každú hodinu. Hlásičov sa nedotýka, len číta ich stav. Test bez dymu: zapni a vypni input_boolean. Nahraď `YOUR_SMOKE_DETECTOR_*` a `notify.mobile_app_YOUR_PHONE`. |
| [`rekuperacia_leto.yaml`](packages/rekuperacia_leto.yaml) | Leto (apríl–október): okno otvorené 5 min a vonku chladnejšie → `Summer Mode` (prívodný ventilátor stojí); okno zatvorené → späť. Notifikácie pri zmene by-passu a leta. Letný režim sa vypne aj vtedy, keď beží klimatizácia. Nahraď snímače teploty dnu a vonku, jednotky `climate.YOUR_AC_*` (nepotrebné zmaž), binárny snímač „otvorené okno“ (náš mal atribút `otvorene` so zoznamom okien) a notifikačnú službu. |

**Stop pri požiari je doplnok pohodlia, nie certifikovaný bezpečnostný systém.** Náš test: ventilátory zastali asi 35 s po zapnutí input_boolean; skutočný dym a tlačidlo v mobile otestované neboli.
