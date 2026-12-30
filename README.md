# esp-ePaper-bin-tracker

[![CI](https://github.com/alizaliz/esp-ePaper-bin-tracker/actions/workflows/ci.yml/badge.svg)](https://github.com/alizaliz/esp-ePaper-bin-tracker/actions/workflows/ci.yml)
[![Latest release](https://img.shields.io/github/v/release/alizaliz/esp-ePaper-bin-tracker?label=release&color=2ea44f)](https://github.com/alizaliz/esp-ePaper-bin-tracker/releases/latest)
[![ESP-IDF](https://img.shields.io/badge/ESP--IDF-6.0-E7352C)](https://docs.espressif.com/projects/esp-idf/)
[![Licence: MIT](https://img.shields.io/badge/licence-MIT-0969da)](LICENSE)

A battery-powered e-paper display that shows which bins go out next: rubbish, recycling, food scraps and garden waste. You set up each bin's collection once; the board works out every pickup from that and the public holidays, wakes once a day for the weather, redraws, and goes back to sleep.

![Labelled diagram of the screen: the next pickup day and bins in a speech bubble, Binny the mascot, and the midday forecast; below, the status icons shown when something needs attention](docs/images/diagram.svg)

- **Next pickup** and which bins go out, with `TONIGHT` and `TODAY` reminders
- **Binny**, a hand-drawn mascot with a new face each day
- **Midday forecast** from Open-Meteo
- **Public holidays** move pickups by your council's rule, with each year's holidays fetched automatically
- **Keeps working offline**: the schedule needs only the clock
- **Looks after its battery**: warns on screen, then switches off behind a "charge me" screen
- **Updates itself** from this project's releases

Built from a Seeed XIAO ESP32C6, a 1.54" e-paper module, a small LiPo and a button, in a case ([hardware](#hardware)).

<a id="contents"></a>

## Contents

| Section | Inside |
| --- | --- |
| [Quick start](#quick-start) | Flash, configure, check, troubleshoot |
| [The screen](#the-screen) | Every screen, Binny's moods, weather icons |
| [Everyday use](#everyday-use) | Daily routine, buttons, when things go wrong |
| [Battery and power](#battery-and-power) | Cutoff, measured battery life |
| [How it works](#how-it-works) | Firmware updates, data sources |
| [Hardware](#hardware) | Parts, wiring and build |
| [Development](#development) | Layout, tests, releases, images, fonts, the prototyping board |
| [Licences](#licences) | |

<a id="quick-start"></a>

## Quick start

> [!NOTE]
> **You need:** the bin tracker ([hardware](#hardware)), a USB-C data cable, Python 3.10+, and Chrome, Edge or Firefox 151+ for the settings page. The battery charges over USB-C.

**1. Flash the firmware**

```sh
python3 -m venv .venv && source .venv/bin/activate
pip install platformio
pio run -t upload      # the first build takes a few minutes
```

**2. Configure it** on the **[settings page](https://alizaliz.github.io/esp-ePaper-bin-tracker/config/)**: click **Connect**, choose the bin tracker, then fill in:

- **Wi-Fi:** a 2.4GHz network
- **Bins:** tick each bin collected, how often it goes out (every 1 to 8 weeks) and on which day (and, for bins that don't go out weekly, which week is next), then what happens on a public holiday. **Coming up** lists the next eight pickups to check against your council's calendar.
- **Location:** **Use this computer's location** sets the weather location and the country and region for public holidays

The weather location is optional; without it, the screen shows `--°` where the forecast would be. Then click **Save and restart**.

If your council changes its collection days, update the bins on the settings page.

Until it has Wi-Fi and at least one bin, the board shows a full-screen QR code that opens the settings page. To start again from there, use **Advanced → Reset to defaults** on the settings page, which asks for confirmation first.

**3. Check it's working.** The screen redraws within about 20 seconds. The log (`pio device monitor`, or **Device log** on the settings page) ends with something like:

```
Next pickup 2026-10-08: rubbish 1, recycling 1, food scraps 1, garden 0
Next refresh at 2026-10-07 00:05
Computer connected over USB: staying awake for flashing, logs and the config page.
```

<details>
<summary><b>Flash a release instead (no build tools)</b></summary>

Download `bin-tracker-<version>-xiao-full.bin` from the [latest release](https://github.com/alizaliz/esp-ePaper-bin-tracker/releases/latest), open [Espressif's web flasher](https://espressif.github.io/esptool-js/) in Chrome or Edge, connect, add the file at address `0x0` and click **Program**. This erases the board, including saved settings.

</details>

<details>
<summary><b>Provision a board with the default profile</b></summary>

For a new board, or one being passed on:

```sh
tools/provision.sh xiao
```

This builds the latest release in a temporary copy of the repo, without `src/config.h`, so it matches the published firmware: no Wi-Fi, bins or location. It then erases the whole flash (settings, saved schedule and battery log) and uploads. The board starts on the setup screen. Add a git ref to build a different version (`tools/provision.sh xiao v1.5.0`), and set `PORT` to choose the serial port.

A board built with your own `src/config.h` saves those values on its first boot, so they survive later updates to release firmware.

</details>

<details>
<summary><b>All settings</b></summary>

| Setting | Default | What it does |
| --- | --- | --- |
| Wi-Fi network and password | — | 2.4GHz only. The password is never shown back. |
| Bins | none | Each bin collected: how often, and one pickup date |
| Holiday rule | A pickup on a holiday is a day later | Or every pickup after a weekday holiday that week is a day later, or none move. Auckland Council uses the first. |
| Country and region | none | Whose public holidays count. The board fetches each new year's in November. |
| Midday forecast | on | Off leaves `--°` where the forecast would be |
| Latitude and longitude | none | Weather location. Without one, the screen shows `--°`. |
| Show TONIGHT from | 18:00 | When the evening-before reminder appears |
| Low battery warning | 10% | Shows the low battery icon below this (10–50%) |
| Theme | Doodle | The look: Doodle or Kawaii pixel ([details](docs/themes.md)) |
| USB-C end at the top | on | Rotates the screen 180° |
| Dither greyscale images | off | Best left off: it only makes text grainier |
| Fallback refresh interval | 24 hours | Only used until the clock has been set |
| Stay awake on USB | on | Stays awake while a computer is connected |
| Automatic updates | on | Installs new releases overnight |

- To build in your own defaults, copy `src/config.example.h` to `src/config.h` (git-ignored). Saved settings override them.
- To use the page offline: `python3 -m http.server 8765 --bind 127.0.0.1 --directory docs/config`, then open http://localhost:8765.

</details>

<details>
<summary><b>Troubleshooting</b></summary>

| Problem | Fix |
| --- | --- |
| Upload or settings page can't find the board | It's asleep, so its USB is off. With it plugged in, press its button. Failing that, with the case open, disconnect the battery and hold the XIAO's **B** button while plugging in USB-C. Only one program can use the port, so close `pio device monitor`. |
| `Failed to resolve component 'lvgl__lvgl'` | A one-off on the first build after a clean. Build again. |
| Just a QR code | The board has no Wi-Fi network or bins. Connect it to a computer and open the settings page (the QR code links to it). |
| `no Wi-Fi network set` | Set up Wi-Fi on the settings page. |
| `no connection to "<SSID>"` | Check the name and password, and that the network is 2.4GHz. |
| The wrong day | Check **Coming up** on the settings page against your council's calendar. Fix the bin's date, or the holiday rule if only holiday weeks are wrong. |
| `--°` instead of the weather | No forecast: no location is set, the forecast is turned off, or it hasn't been fetched yet. |
| "Battery flat, CHARGE" | The battery is empty and the board is asleep. Plug in USB-C and press the button; it carries on while it charges. |

</details>

<a id="the-screen"></a>

## The screen

| Upcoming pickup | Evening before | Pickup day |
| :---: | :---: | :---: |
| ![Upcoming pickup](docs/images/screen_upcoming.png) | ![TONIGHT the evening before](docs/images/screen_tonight.png) | ![TODAY on the pickup day](docs/images/screen_today.png) |
| The next pickup and its bins | From 6pm the evening before | On the day |

| Out of date | Low battery | Several problems | Battery flat | Not set up |
| :---: | :---: | :---: | :---: | :---: |
| ![Schedule out of date](docs/images/screen_stale.png) | ![Low battery](docs/images/screen_low_battery.png) | ![Offline, low battery and out of date](docs/images/screen_offline.png) | ![Battery flat](docs/images/screen_charge.png) | ![A QR code for the settings page](docs/images/screen_setup.png) |
| The dates may be old | Below 10% by default | Offline, low battery, out of date | Left up until it's charged | No Wi-Fi or bins yet; the QR code opens the settings page |

- **Binny** picks a random face each day, never the same two days running, with special faces on bin night and collection day. Worried when offline or out of date, sleepy when the battery is low.
- **Weather** is today's midday forecast until 2pm, then tomorrow's, so `TONIGHT` shows collection day. Offline, it shows the last forecast it fetched; with none at all, `--°`.
- **Last known** replaces the day when the clock was lost (after a power cut, until it's back online), or the board's list of public holidays has run out.

<details>
<summary><b>Themes</b></summary>

Choose a theme on the settings page, under **Look**. Doodle is built in; the board downloads any other from its firmware's release the next time it's online (about 40KB). [docs/themes.md](docs/themes.md) describes each one and how to add another.

To redraw a theme with an artist, see the [brief for artists](docs/themes.md#brief-for-artists): sizes, positions, colours, fonts, limits and the export and import workflow. There's a [sheet for each theme](docs/themes.md#theme-sheets) showing all its screens, images and fonts.

| Kawaii pixel: upcoming pickup | Evening before | Pickup day |
| :---: | :---: | :---: |
| ![Kawaii pixel theme, upcoming pickup](docs/images/screen_kawaii_upcoming.png) | ![Kawaii pixel theme, TONIGHT](docs/images/screen_kawaii_tonight.png) | ![Kawaii pixel theme, TODAY](docs/images/screen_kawaii_today.png) |

</details>

<details>
<summary><b>Binny's moods and the weather icons</b></summary>

![Binny's 16 faces: eight for ordinary days, three for bin night, three for collection day, worried and sleepy; and the eight weather icons](docs/images/gallery.svg)

</details>

<a id="everyday-use"></a>

## Everyday use

The board spends almost all its time in deep sleep; the e-paper keeps its image with no power.

| When | What happens |
| --- | --- |
| **00:05** every night | Full refresh: Wi-Fi, clock, weather, holidays (once a year), update check, schedule, redraw (12–18 s) |
| **18:00** before a pickup | Full refresh showing `TONIGHT` |
| **The button**, or plugging in the battery | Full refresh straight away |
| After a failed refresh | Retry hourly, up to three times |
| Below 3.7V | Also wake hourly, just to read the battery |
| Below 3.5V | Show "Battery flat, CHARGE" and sleep, checking every 6 hours for charging |

| Control | Does |
| --- | --- |
| **The button** | Wake and refresh. With a computer connected, it stays awake for the settings page. |
| **Charge LED** | Charging (the XIAO's own; the firmware uses no LEDs) |

<details>
<summary><b>When things go wrong</b></summary>

| If… | You see |
| --- | --- |
| Wi-Fi is down | The right pickup (it needs only the clock), a worried Binny and the no Wi-Fi icon. It retries hourly. |
| It's been offline since November | "Last known" and the out of date icon once the year's holidays run out |
| Power was lost | The last schedule, saved in flash, marked out of date until the clock is set again |
| The council changes its days | Update the bins on the settings page |
| A wake hangs | It's cut short after 90 seconds and retried in an hour |

</details>

<a id="battery-and-power"></a>

## Battery and power

> [!NOTE]
> **Battery life on 500mAh should be over a year:** the board draws about 20–25µA asleep, around 1mAh a day, plus a refresh or two. It hasn't been measured over a full discharge yet; the battery log on the settings page will show it.

- **Cutoff:** below 3.5V (about 5% left), the board draws "Battery flat, CHARGE" and sleeps, checking every 6 hours whether it's charging. The battery's own protection circuit is the last line of defence. On USB it carries straight on while it charges.
- **Hourly checks near empty:** below 3.7V the voltage can fall quickly, so the board reads the battery every hour to catch the cutoff.
- **Battery log:** the board logs its battery level, wakes and time awake each day for 60 days. The settings page charts it, estimates days remaining and exports CSV.

<details>
<summary><b>Power details</b></summary>

- **Battery reading:** a 1:2 divider (two 1MΩ resistors) on D0 and a LiPo discharge curve. It reads high while charging, and full with no battery.
- **Clock drift:** the sleep clock runs a few minutes a day fast. Each time sync measures it (`Clock corrected by ...`), and sleeps are stretched to match.
- **USB:** a sleeping board's USB is off. It stays awake while a computer is connected; chargers don't count. Turn off **Stay awake on USB** to test real sleep while plugged in.

</details>

<a id="how-it-works"></a>

## How it works

<details>
<summary><b>Firmware updates</b></summary>

Each night the board checks this project's [latest release](https://github.com/alizaliz/esp-ePaper-bin-tracker/releases/latest). If it's newer, it downloads it (about a minute), restarts into it and redraws.

- **Safe to fail:** the update goes into a second slot, and must get online (set the clock or reach the weather service) before it's kept. Otherwise the board goes back to the old version and won't retry that one.
- **Skipped** below 30% battery, and for development builds.
- **Settings page:** shows the version and update progress, and has **Check for updates now**.
- Settings and the schedule are kept.

</details>

<details>
<summary><b>Data sources</b></summary>

| Data | Source | Notes |
| --- | --- | --- |
| Collection days | You, on the settings page | Each bin's interval and one pickup. Pickups are worked out on the board (`src/bin_schedule.cpp`), and by the settings page for its preview. |
| Public holidays | [Nager.Date](https://date.nager.at) | The settings page sends this year's and next; the board fetches each later year in November (~5KB, no key). National holidays plus the chosen region's. |
| Weather | [Open-Meteo](https://open-meteo.com) | Midday temperature and weather code for today and tomorrow, one request a day, no key. Plain HTTP: an encrypted connection to its German servers takes 3–10 s longer. |
| Time | NTP (`nz.pool.ntp.org`) | Every wake that gets online |
| Firmware | `github.com/<repo>/releases/latest` | Follows the redirect to the newest tag, avoiding GitHub's 60-requests-an-hour API limit |

</details>

<a id="hardware"></a>

## Hardware

A Seeed XIAO ESP32C6, a Waveshare 1.54" e-paper module, a 500mAh LiPo and a button, in a case. Asleep, it should draw about 20–25µA: around 1mAh a day, or over a year on 500mAh.

<details>
<summary><b>Parts list (about US$25–35)</b></summary>

| # | Part | Qty | US$ | Notes |
| --- | --- | --- | --- | --- |
| 1 | Seeed Studio XIAO ESP32C6 | 2 | 5–7 each | LiPo charger, USB-C, ~15µA asleep. One is a spare; buy with headers soldered. |
| 2 | Waveshare 1.54inch e-Paper Module (B/W, 200×200) | 1 | 12–15 | With driver circuit and 8-wire lead. **Must say V2 or SSD1681.** |
| 3 | 3.7V LiPo, 500mAh, with protection circuit | 1 | 5–8 | e.g. size 503035. Check the plug polarity. |
| 4 | 1MΩ resistor | 2 | cents | Battery divider (~2µA, against 10µA for 200kΩ) |
| 5 | 10kΩ resistor | 1 | cents | Pull-up for the button: the chip's internal one doesn't hold in deep sleep |
| 6 | 100nF ceramic capacitor | 1 | cents | Steadies the battery reading |
| 7 | 6×6mm tactile button | 1–2 | cents | Wake and refresh |
| 8 | Hook-up wire, breadboard or perfboard | — | — | |

</details>

<details>
<summary><b>Wiring</b></summary>

![Wiring diagram: the XIAO ESP32C6 in the middle, the e-paper module on the right wired to 3V3, GND, D10, D8 and D3 to D6, the battery divider and capacitor on D0, the button on D1 with its pull-up to 3V3, and the battery on the pads underneath](docs/images/wiring_v2.svg)

| XIAO pin | Connects to | Lead colour |
| --- | --- | --- |
| 3V3 / GND | Display VCC / GND | Grey / Brown |
| D10 | Display DIN | Blue |
| D8 | Display CLK | Yellow |
| D6 | Display CS | Orange |
| D5 | Display DC | Green |
| D4 | Display RST | White |
| D3 | Display BUSY | Purple |
| D0 (A0) | Divider: R1 to BAT+, R2 and C1 to GND | — |
| D1 | Button to GND; R3 (10kΩ) to 3V3 | — |
| BAT+ / BAT− (pads underneath) | Battery | — |

- D0–D2 are the only pins that can read a voltage or wake the chip, so they're kept for the battery and button.
- Check the lead colours against the module's labels before connecting.

</details>

<details>
<summary><b>Building and flashing</b></summary>

```sh
pio run -t upload      # the XIAO is the default build
```

Release files with `-xiao` in their names are for this hardware, and a XIAO only installs those.

| Note | Why |
| --- | --- |
| Logs over USB only | UART0's pin is D6, the display's CS line |
| 1.9MB app slots (the app is 1.6MB) | 4MB flash |
| ESP-IDF through PlatformIO, not Arduino | `dependencies.lock` pins LVGL and cJSON |

</details>

<a id="development"></a>

## Development

<details>
<summary><b>Project layout</b></summary>

| Path | Purpose |
| --- | --- |
| `src/main.cpp` | Wake, refresh, scheduling and deep sleep |
| `src/bin_schedule.*` | Works out the next pickup from each bin's interval and the public holidays |
| `src/holidays.*`, `src/holidays_parse.*` | The saved public holidays, and their yearly refresh |
| `src/weather_client.*`, `src/weather_types.h` | Midday forecast and its icons |
| `src/network.*`, `src/https_client.*` | Wi-Fi, NTP and streaming HTTPS |
| `src/settings.*`, `src/config_service.*` | Settings, and the settings page's USB channel |
| `src/storage.*`, `src/stats.*` | Values saved in flash, and the battery log |
| `src/ota_updater.*` | Firmware updates with rollback |
| `src/theme_store.*` | Downloads chosen themes from the release into the `themes` flash partition |
| `src/ui/`, `src/display_manager.*`, `src/epd_ssd1681.*` | Screen layout (plain LVGL) and themes, black and white conversion, and the e-paper driver |
| `src/shtc3.*`, `src/battery.*` | Onboard sensor and battery reading |
| `src/board_pins.h`, `src/board_power.*`, `src/Kconfig.projbuild` | Each board's pins and power control; the board is a Kconfig choice |
| `themes/` | Each theme's source: a `theme.json` (fonts, wording, layout, which image fills each slot) and its art as PNGs |
| `components/theme_packs/` | The themes built into the firmware, as packs generated from `themes/` |
| `docs/config/` | The settings page (Web Serial), on GitHub Pages |
| `docs/images/`, `docs/data/` | README images and the battery log |
| `tests/` | Schedule, holiday and theme pack tests |
| `tools/` | Theme pack builder, drawing, preview and README image generators |
| `sdkconfig*.defaults`, `partitions*.csv` | ESP-IDF settings and flash layouts for each board |

</details>

<details>
<summary><b>Tests, CI and releases</b></summary>

- `tests/run.sh` tests the schedule (holiday weeks included) and the holiday list against a saved Nager.Date reply, and checks the theme pack loader with every built-in pack and thousands of damaged ones.
- **CI** builds both boards without `src/config.h`, runs the tests and renders the screen previews, failing if anything is off screen.
- **Releases:** `git tag vX.Y.Z && git push origin vX.Y.Z` builds both boards, checks the version matches the tag, and attaches app images (for updates), full images (for flashing) and checksums.
- **Versions** come from `git describe`. Boards compare them numerically and never replace a development build overnight. Delete `.pio/build` before building a release to flash by hand, or it may carry an old version.

</details>

<details>
<summary><b>Previews and README images</b></summary>

```sh
./tools/preview/run.sh                    # renders every screen, face and icon to tools/preview/out/
python3 tools/docs/make_images.py         # screens, diagram.svg and gallery.svg
python3 tools/docs/make_battery_chart.py  # battery_log.svg from docs/data/
python3 tools/docs/make_wiring.py         # wiring_v2.svg
```

The preview uses the firmware's own layout code, fonts and drawings, and warns if anything is off screen. Run `pio run` once first so LVGL is downloaded.

</details>

<details>
<summary><b>Fonts and drawings</b></summary>

- **Themes:** each theme is a folder in `themes/`. `python3 tools/themes/build_pack.py` turns them into the packs built into the firmware, converting the fonts (only the characters used) and the PNGs. The first run needs Node.js for the fonts. See [docs/themes.md](docs/themes.md).
- **Doodle drawings:** SVG in `tools/doodles/make_doodles.py`, drawn twice and roughened to wobble like pen on paper, then saved as PNGs in `themes/doodle/art/`.
- **Kawaii pixel's drawings:** `tools/themes/make_kawaii.py`, using `tools/themes/art.py`. The drawing scripts need macOS. Rebuild the packs after running one.
- **Art from an artist:** `tools/themes/art_pack.py` exports a theme's images, imports redrawn ones, and draws the theme sheets.

</details>

<details>
<summary><b>Prototyping board (Waveshare ESP32-C6 1.54" e-Paper)</b></summary>

The project started on the all-in-one [Waveshare ESP32-C6 1.54" e-Paper board](https://www.waveshare.com/esp32-c6-epaper-1.54.htm). It's deprecated for everyday use, because its battery hold circuit drains a 500mAh battery in 4–5 days, but it's kept for prototyping: it needs no wiring, and has an indoor temperature sensor.

- **Build and flash:** `pio run -e esp32-c6-devkitc-1 -t upload`, or `tools/provision.sh waveshare`. Releases still include its firmware, so a prototype keeps updating itself.
- **Buttons:** PWR restarts and refreshes, and turns the board on when it's on battery; hold BOOT while powering on for download mode. PWR (GPIO2) can wake the chip from deep sleep; BOOT (GPIO9) can't.
- **Indoor sensor:** an SHTC3. With no forecast, the screen shows the indoor temperature, labelled "inside". Its correction (`TEMPERATURE_OFFSET_C` in `src/config.h`) isn't on the settings page.
- **Power:** below 3.5V it draws the charge screen and releases its battery hold, switching off completely. The I/O expander drives panel power (EXIO0), the audio supply (EXIO1) and the battery hold (EXIO5); it's never reset, as that would release the hold.
- [Specs, pinout and schematic](https://docs.waveshare.com/ESP32-C6-ePaper-1.54), and [examples](https://github.com/waveshareteam/ESP32-C6-ePaper-1.54).

</details>

<details>
<summary><b>Prototyping board: measured battery life</b></summary>

![Daily battery level, October to December 2026: flat at 100% while on USB, then discharges from about 90% to empty in 4 to 5 days, and from 75% in 3](docs/images/battery_log.svg)

| Discharge | Start | End | Days | Firmware |
| --- | --- | --- | --- | --- |
| 27–31 Oct | 92% (4.12V) | 10% (3.57V) | 4 | v1.4.1 |
| 12–17 Nov | 88% (4.08V) | empty (3.03V) | 5 | v1.4.2 |
| 20–23 Nov | 83% (4.04V) | flat between daily checks | 4 | v1.4.4 |
| 26–30 Nov | 93% (4.13V) | charge screen at 3.50V | 4½ | v1.4.5 |
| 2–5 Dec | 75% (3.97V), part charged | charge screen at 3.50V | 3 | v1.4.6 |

| Where the power goes | Cost |
| --- | --- |
| Battery hold: transistor T2 is driven through a 1kΩ resistor (R64) the whole time the board is on | ~2.5mA |
| Audio regulator: held off by firmware against a 10kΩ pull-up (R89) | ~0.33mA |
| Refreshes: ~0.3W for 12–18 s, so 0.3–0.4mAh each | < 1mAh a day |

What the logs taught:

- **v1.4.4** checked the battery only once a day, and it went flat between checks. v1.4.5 added the hourly checks near empty, and its next discharge ended at the 3.5V cutoff as intended.
- **v1.4.5** blinked the LED every 10 minutes when low: 67 wakes and 9.6 minutes awake on its last day. v1.4.6 removed all LED blinks, and its last day took 18 wakes and 23 seconds awake, the hourly checks costing well under a second each.
- **Days logged twice** after a reflash: the clock drift correction was lost, so the first nightly wake came just before midnight. v1.4.6 keeps it in flash, and every day since has a single row.

The drain hasn't changed across firmware versions: about 4–5mA, or roughly 100–120mAh a day. Percentages are estimated from voltage. The data is in `docs/data/battery-log-waveshare.csv`.

</details>

<a id="licences"></a>

## Licences

- Project code and drawings: MIT (see [`LICENSE`](LICENSE))
- Gochi Hand font, © 2011 Juan Pablo del Peral (Huerta Tipográfica): SIL Open Font License 1.1
- Pixelify Sans font, © 2021 The Pixelify Sans Project Authors: SIL Open Font License 1.1
- Weather data: [Open-Meteo](https://open-meteo.com), CC BY 4.0
