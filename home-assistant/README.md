# Home Assistant – card and automations

*[Slovenská verzia](README.sk.md)*

All entity IDs assume the ESPHome device from [`../esphome/sabik350.yaml`](../esphome/sabik350.yaml) with the prefix `sabik_350_`. UI texts of the card are in Slovak – translate the strings in the templates if you want.

## Card

A small card for the main dashboard (mode and measured airflow, icons for night / by-pass / summer, colour by state: boost, filter, pause, fire stop, fault). Tap opens a pop-up styled like the unit's touch panel: black glass with a white frame, mode and info line, 4 temperatures + humidities around a ring with measured airflow, 6 mode buttons (Auto, Low, Medium, High, Boost, Pause 1 h), tiles for night mode / manual by-pass / summer mode / fire stop, and a table with air quality, filter, rpm, measured airflow, target, damper, defrost, hours and alarm.

Needs from HACS: **button-card** and **Bubble Card**.

1. Add the package [`packages/rekuperacia_karta.yaml`](packages/rekuperacia_karta.yaml) (script `script.rekuperacia_rezim`, used by the mode buttons; boost and pause toggle off on second press, nothing changes while the fire stop is active). It needs `input_boolean.rekuperacia_stop_poziar` from the fire package – or remove that condition.
2. In a dashboard add a *Manual* card with [`card/card-main.yaml`](card/card-main.yaml) and another one with [`card/card-popup.yaml`](card/card-popup.yaml) (pop-up with hash `#rekuperacia`).

## Packages

Put them into `/config/packages/` (with `homeassistant: packages: !include_dir_named packages`) and **replace the `YOUR_…` placeholders**.

| File | What it does |
|---|---|
| [`rekuperacia_karta.yaml`](packages/rekuperacia_karta.yaml) | Mode script for the card. |
| [`rekuperacia_poziar.yaml`](packages/rekuperacia_poziar.yaml) | **Stop ventilation on smoke.** Any smoke detector → `input_boolean.rekuperacia_stop_poziar` on → Snooze (both fans stop) and keeps re-snoozing while active (Snooze ends after 1 h by itself), check after 90 s, phone notification with a button to resume, hourly reminder. Does not touch the detectors, only reads them. Test without smoke: switch the input_boolean on/off. Replace `YOUR_SMOKE_DETECTOR_*` and `notify.mobile_app_YOUR_PHONE`. |
| [`rekuperacia_leto.yaml`](packages/rekuperacia_leto.yaml) | Summer (Apr–Oct): window open for 5 min and cooler outside → `Summer Mode` (supply fan off); window closed → back. Notifications on by-pass/summer changes. Summer mode is also turned off while any air conditioner runs. Replace indoor/outdoor temperature sensors, the `climate.YOUR_AC_*` units (remove the ones you don't have), the "any window open" binary sensor (ours had an attribute `otvorene` listing open windows) and the notify service. |

**Fire stop is a comfort feature, not a certified safety system.** Our test: fans stopped in ~35 s after the input_boolean was switched on; a real smoke trigger and the phone action were not tested.
