# esp-ePaper-bin-tracker

[![CI](https://github.com/alizaliz/esp-ePaper-bin-tracker/actions/workflows/ci.yml/badge.svg)](https://github.com/alizaliz/esp-ePaper-bin-tracker/actions/workflows/ci.yml)

A battery-powered e-paper display that shows your next Auckland Council rubbish, recycling and food scraps collection. It wakes once a day to fetch the schedule and the weather, then sleeps.

It runs on the [Waveshare ESP32-C6 1.54" e-Paper board](https://www.waveshare.com/esp32-c6-epaper-1.54.htm). A cheaper, longer-lasting [version 2](#version-2-hardware) built from a Seeed XIAO ESP32C6 is in progress.

![Labelled diagram of the screen and the board's controls](docs/images/diagram.svg)

- Shows which bins go out next, and when
- Reminds you the evening before (`TONIGHT`) and on the day (`TODAY`)
- Binny, a doodled mascot whose face changes with the day
- The midday weather forecast
- Keeps working through Wi-Fi outages
- Warns on screen when the battery runs low, and switches itself off behind a "charge me" screen when it's flat
- Updates its own firmware from this project's releases

## Contents

| Section | What's in it |
| --- | --- |
| [Quick start](#quick-start) | What you need, flashing, settings, checking it works, troubleshooting |
| [Using it](#using-it) | The screens, buttons and daily routine |
| [How it works](#how-it-works) | Firmware updates, data sources, battery and power |
| [Battery life](#battery-life) | Measurements from the Waveshare board |
| [Version 2 hardware](#version-2-hardware) | XIAO ESP32C6 parts list, wiring and build |
| [Development](#development) | Project layout, tests, releases, previews, drawings |
| [Licences](#licences) | |

## Quick start

### What you need

- The Waveshare ESP32-C6 1.54" e-Paper board and a USB-C data cable
- Optional: a 3.7V LiPo battery with an MX1.25 plug (charges over USB-C)
- A computer with Python 3.10+, and Chrome, Edge or Firefox 151+ for the settings page

### 1. Flash the firmware

**From source:**

```sh
python3 -m venv .venv && source .venv/bin/activate
pip install platformio
pio run -t upload      # build and flash; the first build takes a few minutes
pio device monitor     # optional: watch the log (Ctrl+C to exit)
```

**Or from a release, with no build tools:** download `bin-tracker-<version>-full.bin` from the [latest release](https://github.com/alizaliz/esp-ePaper-bin-tracker/releases/latest), open [Espressif's web flasher](https://espressif.github.io/esptool-js/) in Chrome or Edge, connect, add the file at address `0x0` and click **Program**. This erases everything on the board, including saved settings.

The firmware has no personal details built in; you add them in the next step.

### 2. Configure it

1. Open the **[settings page](https://alizaliz.github.io/esp-ePaper-bin-tracker/config/)**. Close `pio device monitor` first: only one program can use the port.
2. Click **Connect** and choose the bin tracker.
3. Fill in:
   - **Wi-Fi:** a 2.4GHz network and its password.
   - **Location:** **Use this computer's location** fills in the weather location and shows your nearest street address.
   - **Assessment number:** search for your address on the [Council's collection day page](https://www.aucklandcouncil.govt.nz/en/rubbish-recycling/rubbish-recycling-collections/rubbish-recycling-collection-days.html). It's the number at the end of the results page's address.
4. Click **Save and restart**.

<details>
<summary>All settings</summary>

| Setting | Default | What it does |
| --- | --- | --- |
| Wi-Fi network and password | none | 2.4GHz only. The password is never shown, and stays as it is unless you type a new one. |
| Assessment number | none | Identifies your address on the Council website |
| Midday forecast | on | Off shows the onboard sensor's indoor temperature instead |
| Latitude and longitude | central Auckland | Location for the weather |
| Show TONIGHT from | 18:00 | When the evening-before reminder appears |
| Low battery warning | 10% | The screen shows the low battery icon below this. 10–50%: it can't go lower, because the board switches off at 3.5V (about 5%). |
| USB-C end at the top | on | Rotates the screen 180° |
| Dither greyscale images | off | Best left off: the drawings are already black and white, so it only makes text grainier |
| Indoor sensor correction | 0°C | Added to the onboard sensor's reading |
| Fallback refresh interval | 24 hours | Only used until the clock has been set |
| Stay awake on USB | on | Stays awake while a computer is connected, for flashing, logs and the settings page |
| Automatic updates | on | Installs new releases overnight |

- To build your own defaults into the firmware, copy `src/config.example.h` to `src/config.h` (git-ignored). Settings saved from the page override them.
- To use the page offline: `python3 -m http.server 8765 --bind 127.0.0.1 --directory docs/config`, then open http://localhost:8765.

</details>

### 3. Check it's working

Within about 20 seconds of restarting, the screen redraws. The log (in `pio device monitor`, or **Device log** on the settings page) shows something like:

```
Forecast for 2026-10-07 12:00: 16.4 C, partly cloudy
Next pickup 2026-10-08: rubbish 1, recycling 1, food scraps 1
Next refresh at 2026-10-07 00:05
Computer connected over USB: staying awake for flashing, logs and the config page.
```

While a computer is connected the board stays awake. On a battery or a USB charger, it sleeps until the next refresh.

### Troubleshooting

| Problem | Fix |
| --- | --- |
| Upload can't find the board | It's asleep, so its USB is off. Press **PWR**, or disconnect the battery and hold **BOOT** while plugging in USB-C, then upload again. |
| Settings page can't connect | Close anything else using the port. If the board is asleep, press **PWR**. |
| `Failed to resolve component 'lvgl__lvgl'` | A one-off on the first build after a clean. Build again. |
| `no Wi-Fi network set` | Set up Wi-Fi on the settings page. |
| `no connection to "<SSID>"` | Check the name and password, and that the network is 2.4GHz. |
| `collection dates not found` or HTTP 406 | 406 means the Council refused the connection: it blocks VPNs. Otherwise check the Assessment number; if it's right, the Council's page may have changed (see [Data sources](#data-sources)). |
| `--°` instead of the weather | Neither the forecast nor the onboard sensor could be read. |
| "Battery flat, CHARGE" and no response | The battery fell below 3.5V and the board switched itself off. Plug in USB-C to charge it; press **PWR** if the screen doesn't change. It refreshes as normal while it charges. |

## Using it

### The screens

| Upcoming pickup | Evening before | Pickup day |
| :---: | :---: | :---: |
| ![Upcoming pickup](docs/images/screen_upcoming.png) | ![TONIGHT the evening before](docs/images/screen_tonight.png) | ![TODAY on the pickup day](docs/images/screen_today.png) |
| Bins and day of the next pickup | From 6pm the evening before | On the day |

| Out of date | Low battery | Several problems | Battery flat |
| :---: | :---: | :---: | :---: |
| ![Schedule out of date](docs/images/screen_stale.png) | ![Low battery](docs/images/screen_low_battery.png) | ![Offline, low battery and out of date](docs/images/screen_offline.png) | ![Battery flat](docs/images/screen_charge.png) |
| The dates may be old | Below 10% by default | Offline, low battery, out of date, no forecast | Left up while the board is off |

| Part | What it shows |
| --- | --- |
| **Speech bubble** | The next pickup day (e.g. `THU 8`) and the bins going out. It turns black and says `TONIGHT` from 6pm the evening before, and `TODAY` on the day. |
| **Binny** | A random face each day, never the same two days running: one of eight on ordinary days, three on bin night and three on collection day. Worried when offline or out of date, sleepy when the battery is low. |
| **Weather** | The midday forecast: an icon and a temperature. Today's until 2pm, then tomorrow's, so `TONIGHT` shows collection day's weather. With no forecast, the onboard sensor's temperature, labelled "inside". |
| **Status icons** | Only when something needs attention: no Wi-Fi, low battery, or dates that may be old. |
| **Last known** | Replaces the day when the pickup has passed, the last fetch was over 48 hours ago, or the board lost power and couldn't get online. |

### Buttons and LEDs

| | |
| --- | --- |
| **Red LED** | Charging (controlled by the charger, not the firmware). The firmware doesn't use the LEDs: the screen shows everything. |
| **PWR** | Restart and refresh now. On battery, also turns the board on. |
| **BOOT** | Hold while powering on to enter download mode for flashing |

### Daily routine

The board spends almost all its time in deep sleep. The e-paper keeps its image with no power.

| When | What happens |
| --- | --- |
| **00:05** every night | Full refresh: Wi-Fi, clock, schedule, weather, update check, redraw. About 12–18 seconds. |
| **18:00** the evening before a pickup | Full refresh showing `TONIGHT` |
| PWR, power on or reset | Full refresh straight away |
| After a failed refresh | Retry hourly, up to three times |
| Every hour, below 3.7V (about 30%) | Read the battery only, so the cutoff isn't missed |
| Below 3.5V | Show "Battery flat, CHARGE" and switch off |

A wake that runs over 90 seconds (for example, a hung network request) is cut short and retried in an hour.

| If... | You see |
| --- | --- |
| Wi-Fi is down | The last schedule, a worried Binny and the no Wi-Fi icon. It retries hourly. |
| It's been offline for days | "Last known" and the out of date icon |
| Power was lost | The last schedule, saved in flash, redrawn when power returns |
| The Council website changed | The last schedule stays up; the parser may need updating |

## How it works

### Firmware updates

Each night, after fetching the schedule, the board checks this project's [latest release](https://github.com/alizaliz/esp-ePaper-bin-tracker/releases/latest). If it's newer, the board downloads it (about a minute), restarts into it and redraws.

- **Safe to fail:** the update goes into a second firmware slot. The new firmware must fetch the schedule before it's kept; otherwise the board goes back to the old version and won't retry that one.
- **Skipped** below 30% battery, and for development builds (built on a computer rather than released).
- **Settings page:** shows the version, has **Check for updates now** (which works on any build) and shows the update's progress.
- Settings and the schedule are kept across updates.

### Data sources

| Data | Source | Notes |
| --- | --- | --- |
| Collection days | The Council's collection day page for your Assessment number | The page is 2.7MB, but the dates are in the first ~16KB, so the board stops reading there. Dates have no year, so it picks the year in which that date falls on that weekday. It parses HTML, not an API, so a site redesign can break it. |
| Weather | [Open-Meteo](https://open-meteo.com) hourly forecast | The 12:00 temperature and weather code for today and tomorrow, from one request a day. No API key. Uses plain HTTP: the servers are in Germany, and an encrypted connection that far takes the board 3–10 seconds longer. Everything else uses HTTPS. |
| Time | NTP, `nz.pool.ntp.org` | On every wake that gets online |
| Firmware | `github.com/<repo>/releases/latest` | Follows the redirect to find the newest tag, then downloads `bin-tracker-<tag>-app.bin` (`-xiao-app.bin` on the XIAO). Avoids GitHub's API, which allows only 60 requests an hour. |

### Battery and power

- **Battery reading:** a 1:2 divider on GPIO0, converted to a percentage with a LiPo discharge curve. Readings while charging run high; with no battery, it reads full.
- **Cutoff:** below 3.5V (about 5% left), the board draws the "Battery flat, CHARGE" screen and releases its battery hold, which switches it off completely. Only the divider still draws current, about 10µA. PWR or USB power turns it back on. If it's still running two seconds after releasing the hold, it must be on USB, so it latches the hold again and carries on while it charges.
- **Hourly checks near empty:** below 3.7V the board also wakes every hour just to read the battery. Near empty the voltage can fall from 3.6V to 3V within a day, so a daily check alone can miss the cutoff, as happened on 23 November.
- **Panel power** is switched on only while the screen is redrawn. The audio circuits are held off.
- **Clock drift:** the sleep clock runs about 4.5 minutes a day fast. Each time sync measures the drift, and the board stretches its sleeps to match. Each sync logs `Clock corrected by ...`.
- **USB:** deep sleep turns off USB, so a sleeping board can't be flashed or configured. Turn off **Stay awake on USB** to test real sleep while plugged in. Chargers and power banks don't count as a computer.

## Battery life

The board logs its battery level, wakes, time awake and time connecting to Wi-Fi each day, for 60 days. The settings page's **Battery log** shows it, estimates days remaining and downloads it as CSV.

![Daily battery level from the board's log, October to November 2026: flat at 100% while on USB, then four discharges from about 90% to empty in 4 to 5 days](docs/images/battery_log.svg)

**On the Waveshare board, a 500mAh battery lasts 4 to 5 days**, an average draw of about 4mA.

| Discharge | Start | End | Days | Firmware |
| --- | --- | --- | --- | --- |
| 27–31 Oct | 92% (4.12V) | 10% (3.57V) | 4 | v1.4.1 |
| 12–17 Nov | 88% (4.08V) | empty (3.03V) | 5 | v1.4.2 |
| 20–23 Nov | 83% (4.04V) | went flat between daily checks | 4 | v1.4.4 |
| 26–30 Nov | 93% (4.13V) | charge screen at 3.50V | 4½ | v1.4.5 |

| Where the power goes | Cost |
| --- | --- |
| **Battery hold circuit.** On battery the board stays on only while transistor T2 holds its power switch closed, driven through a 1kΩ resistor (R64). Firmware can't avoid it. | About 2.5mA, all the time |
| **Audio regulator.** It's pulled on by a 10kΩ resistor (R89). The firmware holds it off, but holding it costs current too. | About 0.33mA |
| **Refreshes.** About 0.3W for 12–18 seconds, measured on the USB side, so 0.3–0.4mAh each | Under 1mAh a day |

So 99% of the battery goes while the board is asleep, almost all of it to the hold circuit. Version 2 hardware fixes this (see below). Percentages come from the voltage, so treat the draws as approximate. The data is in `docs/data/battery-log-waveshare.csv`; `python3 tools/docs/make_battery_chart.py` redraws the chart.

**Findings from the last discharge (v1.4.5):**

- **The cutoff works.** On 30 November a battery check read 3.50V, and the board drew the "Battery flat, CHARGE" screen and switched off. Back on USB, it read 3.73V while charging and refreshed normally.
- **The low battery blinks were costly.** On its last day the board woke 67 times (every 10 minutes to blink, plus the hourly checks) and spent 9.6 minutes awake, against about 15 seconds on a normal day, just when the battery had least to spare. The screen already shows a low battery icon, so v1.4.6 drops the blinks, including the bin night one.
- **Some days were logged twice.** A reflash cleared the clock drift correction, so the next nightly wake came a few minutes early, before midnight, and the clock sync then stepped it back a day. v1.4.6 keeps the correction in flash and merges each reading into its day's row.

## Version 2 hardware

Version 2 swaps the all-in-one board for a Seeed XIAO ESP32C6, a Waveshare e-paper module, a battery and a few small parts. It's the same chip and display controller, so the firmware and drawings carry over. **The firmware builds for it, but hasn't been tested on real hardware yet.**

| Change from the Waveshare board | Saving |
| --- | --- |
| No battery hold circuit | About 2.5mA, most of the drain |
| No audio codec, microphone, SD card, RTC chip or I/O expander | About 0.3–0.5mA |
| Battery divider from 1MΩ resistors instead of 200kΩ | About 8µA |
| Display kept powered in its own deep sleep, with no power switch | Small, and saves a pin |

On paper that's about 20–25µA asleep plus the refreshes: around 1mAh a day, or over a year on 500mAh. The battery's self-discharge will probably be the real limit.

### Parts

| # | Part | Qty | Approx. US$ | Notes |
|---|---|---|---|---|
| 1 | Seeed Studio XIAO ESP32C6 | 2 | 5–7 each | LiPo charger, USB-C and an LED, about 15µA asleep. One is a spare. Buy with headers soldered. |
| 2 | Waveshare 1.54inch e-Paper Module (B/W, 200×200) | 1 | 12–15 | Comes with its driver circuit and an 8-wire lead. **Must say V2 or SSD1681.** |
| 3 | 3.7V single-cell LiPo, 500mAh, with protection circuit | 1 | 5–8 | e.g. size 503035 (5 × 30 × 35mm). Check the plug polarity. |
| 4 | 1MΩ resistor | 2 | cents | Battery divider |
| 5 | 100nF ceramic capacitor | 1 | cents | Steadies the battery reading |
| 6 | 6×6mm tactile button | 1–2 | cents | Wake and refresh |
| 7 | Hook-up wire, breadboard or perfboard | — | — | |

About US$25–35 in total, including the spare XIAO.

### Wiring

![Wiring diagram: the XIAO ESP32C6 in the middle, the e-paper module on the right wired to 3V3, GND, D10, D8 and D3 to D6, the battery divider and capacitor on D0, the button on D1, and the battery on the pads underneath](docs/images/wiring_v2.svg)

| XIAO pin | Connects to | Lead colour |
|---|---|---|
| 3V3 | Display VCC | Grey |
| GND | Display GND | Brown |
| D10 | Display DIN | Blue |
| D8 | Display CLK | Yellow |
| D6 | Display CS | Orange |
| D5 | Display DC | Green |
| D4 | Display RST | White |
| D3 | Display BUSY | Purple |
| D0 (A0) | Divider: R1 to BAT+, R2 and C1 to GND | — |
| D1 | Button, other side to GND | — |
| BAT+, BAT− (pads underneath) | Battery | — |

- D0–D2 are the only pins that can read a voltage or wake the chip from deep sleep, so they're kept for the battery and the button. D2, D7 and D9 are free.
- The button needs no resistor: the firmware enables the internal pull-up.
- Check the lead colours against the module's labels before connecting.
- `python3 tools/docs/make_wiring.py` redraws the diagram.

### Building and flashing

```sh
pio run -e xiao-esp32c6 -t upload
```

`pio run` alone still builds the Waveshare board. Releases include XIAO files with `-xiao` in their names, and a XIAO only installs those.

| Difference on the XIAO | Why |
| --- | --- |
| **Flat battery:** shows the charge screen and deep sleeps, checking every 6 hours for charging. Carries on once the battery reads above 3.7V. | It can't switch itself off. The battery's protection circuit is the last line of defence. |
| **No indoor sensor:** `--°` when there's no forecast | No sensor on the board |
| **Logs over USB only** | UART0's pin is D6, the display's CS line |
| **4MB flash:** 1.9MB per app slot; the app is 1.6MB | Smaller flash chip |

## Development

<details>
<summary>Project layout</summary>

| Path | Purpose |
| --- | --- |
| `src/main.cpp` | Wake, refresh, scheduling and deep sleep |
| `src/auckland_council_client.*`, `src/council_parser.*` | Fetch and parse the collection day page |
| `src/weather_client.*`, `src/weather_types.h` | Midday forecast and its icons |
| `src/network.*`, `src/https_client.*` | Wi-Fi, NTP and streaming HTTPS |
| `src/settings.*`, `src/config_service.*` | Settings, and the settings page's USB channel |
| `src/storage.*`, `src/stats.*` | Values saved in flash, and the battery log |
| `src/ota_updater.*` | Firmware updates with rollback |
| `src/ui/` | Screen layout (plain LVGL, previewable) and black and white conversion |
| `src/display_manager.*`, `src/epd_ssd1681.*` | LVGL setup and the e-paper driver |
| `src/shtc3.*`, `src/battery.*` | Onboard sensor and battery reading |
| `src/board_pins.h`, `src/board_power.*`, `src/Kconfig.projbuild` | Each board's pins and power control. The board is a Kconfig choice. |
| `src/config.example.h` | Default settings |
| `components/fonts/`, `components/doodles/` | Generated fonts and drawings |
| `docs/config/` | The settings page (Web Serial), on GitHub Pages |
| `docs/images/`, `docs/data/` | README images and the battery log |
| `tests/` | Council parser tests and the live page check |
| `tools/` | Font, drawing, preview and README image generators |
| `sdkconfig.defaults`, `partitions.csv` | ESP-IDF settings, and the flash layout (two 4MB app slots) |
| `sdkconfig.xiao.defaults`, `partitions_4mb.csv` | The XIAO build's extra settings and flash layout (two 1.9MB app slots) |

</details>

<details>
<summary>Tests, CI and releases</summary>

- `tests/run.sh` runs the Council parser tests against a saved copy of the page.
- `tests/check_live.sh <assessment number>` checks the live page still parses. Run it from home: the Council refuses VPNs and data centres (HTTP 406), including GitHub's, so it can't run in CI.
- **CI** builds both boards without `src/config.h`, runs the parser tests and renders the screen previews, failing if anything is drawn off screen.
- **Releases:** `git tag vX.Y.Z && git push origin vX.Y.Z`. The workflow builds both boards, checks the version matches the tag, and attaches app images (for updates), full images (for flashing from scratch) and checksums.
- **Versions** come from `git describe`: exactly the tag for releases, otherwise like `v1.1.0-3-gabc1234-dirty`. Boards compare them numerically and never replace a development build overnight. A stale `.pio/build` can carry an old version, so delete it before building a release to flash by hand.

</details>

<details>
<summary>Previewing the screen and updating images</summary>

```sh
pio run                              # once, so LVGL is downloaded
./tools/preview/run.sh               # writes PNGs to tools/preview/out/
python3 tools/docs/make_images.py    # refreshes docs/images/ and the diagram
```

The preview uses the firmware's own layout code, fonts and drawings. It renders every screen, face and weather icon, and warns if anything is off screen. It needs a C/C++ compiler and zlib.

</details>

<details>
<summary>Fonts and drawings</summary>

- **Font:** [Gochi Hand](https://fonts.google.com/specimen/Gochi+Hand), compiled to bitmaps with only the characters the screen uses. Edit and run `tools/fonts/generate.sh` (needs Node.js), then add any new font to `components/fonts/CMakeLists.txt` and `fonts.h`.
- **Drawings:** SVG in `tools/doodles/make_doodles.py`. Each line is drawn twice, slightly offset, and roughened so it wobbles like pen on paper, then saved as 1-bit LVGL images in `components/doodles/`. Run `python3 tools/doodles/make_doodles.py` after editing; it needs macOS (Quick Look and `sips`).

</details>

<details>
<summary>Waveshare board notes</summary>

[Specs, pinout and schematic](https://docs.waveshare.com/ESP32-C6-ePaper-1.54), and [examples](https://github.com/waveshareteam/ESP32-C6-ePaper-1.54).

- Panel power is on I/O expander pin EXIO0, the battery hold on EXIO5 and the green LED on EXIO4 (active low, unused). The expander is never reset, because that would briefly release the battery hold.
- PWR (GPIO2) can wake the chip from deep sleep; BOOT (GPIO9) can't.
- ESP-IDF through PlatformIO, not Arduino. `dependencies.lock` pins LVGL and cJSON.

</details>

## Licences

- Project code and drawings: MIT (see `LICENSE`)
- Gochi Hand font, © 2011 Juan Pablo del Peral (Huerta Tipográfica): SIL Open Font License 1.1
- Weather data: [Open-Meteo](https://open-meteo.com), CC BY 4.0
