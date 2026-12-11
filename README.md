# esp-ePaper-bin-tracker

[![CI](https://github.com/alizaliz/esp-ePaper-bin-tracker/actions/workflows/ci.yml/badge.svg)](https://github.com/alizaliz/esp-ePaper-bin-tracker/actions/workflows/ci.yml)
[![Latest release](https://img.shields.io/github/v/release/alizaliz/esp-ePaper-bin-tracker?label=release&color=2ea44f)](https://github.com/alizaliz/esp-ePaper-bin-tracker/releases/latest)
[![ESP-IDF](https://img.shields.io/badge/ESP--IDF-6.0-E7352C)](https://docs.espressif.com/projects/esp-idf/)
[![Licence: MIT](https://img.shields.io/badge/licence-MIT-0969da)](LICENSE)

A battery-powered e-paper display for Auckland Council rubbish, recycling and food scraps collections. It wakes once a day to fetch the schedule and the weather, redraws, and goes back to sleep.

![Labelled diagram of the screen: the next pickup day and bins in a speech bubble, Binny the mascot, and the midday forecast; below, the status icons shown when something needs attention](docs/images/diagram.svg)

- **Next pickup** and which bins go out, with `TONIGHT` and `TODAY` reminders
- **Binny**, a hand-drawn mascot with a new face each day
- **Midday forecast** from Open-Meteo
- **Keeps working offline**, showing the last known schedule
- **Looks after its battery**: warns on screen, then switches off behind a "charge me" screen
- **Updates itself** from this project's releases

Runs on the [Waveshare ESP32-C6 1.54" e-Paper board](https://www.waveshare.com/esp32-c6-epaper-1.54.htm). A longer-lasting [version 2](#version-2-hardware) built from a Seeed XIAO ESP32C6 is in progress.

<a id="contents"></a>

## Contents

| Section | Inside |
| --- | --- |
| [Quick start](#quick-start) | Flash, configure, check, troubleshoot |
| [The screen](#the-screen) | Every screen, Binny's moods, weather icons |
| [Everyday use](#everyday-use) | Daily routine, buttons, when things go wrong |
| [Battery and power](#battery-and-power) | Cutoff, measured battery life |
| [How it works](#how-it-works) | Firmware updates, data sources |
| [Version 2 hardware](#version-2-hardware) | XIAO ESP32C6 parts, wiring and build |
| [Development](#development) | Layout, tests, releases, images, fonts |
| [Licences](#licences) | |

<a id="quick-start"></a>

## Quick start

> [!NOTE]
> **You need:** the Waveshare board, a USB-C data cable, Python 3.10+, and Chrome, Edge or Firefox 151+ for the settings page. A 3.7V LiPo with an MX1.25 plug is optional; it charges over USB-C.

**1. Flash the firmware**

```sh
python3 -m venv .venv && source .venv/bin/activate
pip install platformio
pio run -t upload      # the first build takes a few minutes
```

**2. Configure it** on the **[settings page](https://alizaliz.github.io/esp-ePaper-bin-tracker/config/)**: click **Connect**, choose the bin tracker, then fill in:

- **Wi-Fi:** a 2.4GHz network
- **Location:** **Use this computer's location** sets the weather location and shows your nearest address
- **Assessment number:** find your address on the [Council's collection day page](https://www.aucklandcouncil.govt.nz/en/rubbish-recycling/rubbish-recycling-collections/rubbish-recycling-collection-days.html); it's the number at the end of the results page's address

The location is optional; without it, the board shows the indoor temperature instead of the forecast (`--°` on the XIAO, which has no sensor). Then click **Save and restart**.

Until it has Wi-Fi and an address, the board shows a full-screen QR code that opens the settings page. To start again from there, use **Advanced → Reset to defaults** on the settings page, which asks for confirmation first.

**3. Check it's working.** The screen redraws within about 20 seconds. The log (`pio device monitor`, or **Device log** on the settings page) ends with something like:

```
Next pickup 2026-10-08: rubbish 1, recycling 1, food scraps 1
Next refresh at 2026-10-07 00:05
Computer connected over USB: staying awake for flashing, logs and the config page.
```

<details>
<summary><b>Flash a release instead (no build tools)</b></summary>

Download `bin-tracker-<version>-full.bin` from the [latest release](https://github.com/alizaliz/esp-ePaper-bin-tracker/releases/latest), open [Espressif's web flasher](https://espressif.github.io/esptool-js/) in Chrome or Edge, connect, add the file at address `0x0` and click **Program**. This erases the board, including saved settings.

</details>

<details>
<summary><b>Provision a board with the default profile</b></summary>

For a new board, or one being passed on:

```sh
tools/provision.sh xiao        # or: tools/provision.sh waveshare
```

This builds the latest release in a temporary copy of the repo, without `src/config.h`, so it matches the published firmware: no Wi-Fi, address or location. It then erases the whole flash (settings, saved schedule and battery log) and uploads. The board starts on the setup screen. Add a git ref to build a different version (`tools/provision.sh xiao v1.5.0`), and set `PORT` to choose the serial port.

A board built with your own `src/config.h` saves those values on its first boot, so they survive later updates to release firmware.

</details>

<details>
<summary><b>All settings</b></summary>

| Setting | Default | What it does |
| --- | --- | --- |
| Wi-Fi network and password | — | 2.4GHz only. The password is never shown back. |
| Assessment number | — | Your address on the Council website |
| Midday forecast | on | Off shows the onboard sensor's indoor temperature instead |
| Latitude and longitude | none | Weather location. Without one, the board shows the indoor temperature (`--°` on the XIAO). |
| Show TONIGHT from | 18:00 | When the evening-before reminder appears |
| Low battery warning | 10% | Shows the low battery icon below this (10–50%) |
| Theme | Doodle | The look: Doodle, Cyber, Formal, Kawaii pixel, Manga or Arcade ([details](docs/themes.md)) |
| USB-C end at the top | on | Rotates the screen 180° |
| Dither greyscale images | off | Best left off: it only makes text grainier |
| Indoor sensor correction | 0°C | Added to the onboard sensor's reading |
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
| Upload or settings page can't find the board | It's asleep, so its USB is off. Press **PWR**. Failing that, disconnect the battery and hold **BOOT** while plugging in USB-C. Only one program can use the port, so close `pio device monitor`. |
| `Failed to resolve component 'lvgl__lvgl'` | A one-off on the first build after a clean. Build again. |
| Just a QR code | The board has no Wi-Fi network or address. Connect it to a computer and open the settings page (the QR code links to it). |
| `no Wi-Fi network set` | Set up Wi-Fi on the settings page. |
| `no connection to "<SSID>"` | Check the name and password, and that the network is 2.4GHz. |
| `collection dates not found` or HTTP 406 | 406 means the Council refused the connection; it blocks VPNs. Otherwise check the Assessment number. |
| `--°` instead of the weather | Neither the forecast nor the onboard sensor could be read. |
| "Battery flat, CHARGE" | The board has switched itself off. Plug in USB-C (press **PWR** if nothing changes); it refreshes while it charges. |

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
| The dates may be old | Below 10% by default | Offline, low battery, out of date | Left up while the board is off | No Wi-Fi or address yet; the QR code opens the settings page |

- **Binny** picks a random face each day, never the same two days running, with special faces on bin night and collection day. Worried when offline or out of date, sleepy when the battery is low.
- **Weather** is today's midday forecast until 2pm, then tomorrow's, so `TONIGHT` shows collection day. With no forecast, it shows the indoor temperature, labelled "inside".
- **Last known** replaces the day when the pickup has passed or the last fetch is over 48 hours old.

<details>
<summary><b>Themes</b></summary>

Choose a theme on the settings page, under **Look**. Doodle is built in; the board downloads any other from its firmware's release the next time it's online (about 40KB). [docs/themes.md](docs/themes.md) describes each one and how to add another.

To redraw a theme with an artist, see the [brief for artists](docs/themes.md#brief-for-artists): sizes, positions, colours, fonts, limits and the export and import workflow. There's a [sheet for each theme](docs/themes.md#theme-sheets) showing all its screens, images and fonts.

| Cyber: upcoming pickup | Evening before | Pickup day |
| :---: | :---: | :---: |
| ![Cyber theme, upcoming pickup](docs/images/screen_cyber_upcoming.png) | ![Cyber theme, TONIGHT](docs/images/screen_cyber_tonight.png) | ![Cyber theme, TODAY](docs/images/screen_cyber_today.png) |

| Formal: upcoming pickup | Evening before | Pickup day |
| :---: | :---: | :---: |
| ![Formal theme, upcoming pickup](docs/images/screen_formal_upcoming.png) | ![Formal theme, TONIGHT](docs/images/screen_formal_tonight.png) | ![Formal theme, TODAY](docs/images/screen_formal_today.png) |

| Kawaii pixel: upcoming pickup | Evening before | Pickup day |
| :---: | :---: | :---: |
| ![Kawaii pixel theme, upcoming pickup](docs/images/screen_kawaii_upcoming.png) | ![Kawaii pixel theme, TONIGHT](docs/images/screen_kawaii_tonight.png) | ![Kawaii pixel theme, TODAY](docs/images/screen_kawaii_today.png) |

| Manga: upcoming pickup | Evening before | Pickup day |
| :---: | :---: | :---: |
| ![Manga theme, upcoming pickup](docs/images/screen_manga_upcoming.png) | ![Manga theme, TONIGHT](docs/images/screen_manga_tonight.png) | ![Manga theme, TODAY](docs/images/screen_manga_today.png) |

| Arcade: upcoming pickup | Evening before | Pickup day |
| :---: | :---: | :---: |
| ![Arcade theme, upcoming pickup](docs/images/screen_arcade_upcoming.png) | ![Arcade theme, TONIGHT](docs/images/screen_arcade_tonight.png) | ![Arcade theme, TODAY](docs/images/screen_arcade_today.png) |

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
| **00:05** every night | Full refresh: Wi-Fi, clock, schedule, weather, update check, redraw (12–18 s) |
| **18:00** before a pickup | Full refresh showing `TONIGHT` |
| **PWR**, power on or reset | Full refresh straight away |
| After a failed refresh | Retry hourly, up to three times |
| Below 3.7V | Also wake hourly, just to read the battery |
| Below 3.5V | Show "Battery flat, CHARGE" and switch off |

| Control | Does |
| --- | --- |
| **PWR** | Restart and refresh. On battery, also turns the board on. |
| **BOOT** | Hold while powering on for download mode |
| **Red LED** | Charging (the charger's own; the firmware uses no LEDs) |

<details>
<summary><b>When things go wrong</b></summary>

| If… | You see |
| --- | --- |
| Wi-Fi is down | The last schedule, a worried Binny and the no Wi-Fi icon. It retries hourly. |
| It's been offline for days | "Last known" and the out of date icon |
| Power was lost | The last schedule, saved in flash, as soon as power returns |
| The Council website changed | The last schedule stays up; the parser needs updating |
| A wake hangs | It's cut short after 90 seconds and retried in an hour |

</details>

<a id="battery-and-power"></a>

## Battery and power

> [!IMPORTANT]
> **On the Waveshare board, a 500mAh battery lasts 4–5 days.** Almost all of it goes on the board's battery hold circuit while asleep, which firmware can't avoid. [Version 2 hardware](#version-2-hardware) is designed to fix this.

- **Cutoff:** below 3.5V (about 5% left), the board draws "Battery flat, CHARGE" and releases its battery hold, switching itself off completely. **PWR** or USB turns it back on. On USB it carries straight on while it charges.
- **Hourly checks near empty:** below 3.7V the voltage can fall to 3V within a day, so the board reads the battery every hour to catch the cutoff.
- **Battery log:** the board logs its battery level, wakes and time awake each day for 60 days. The settings page charts it, estimates days remaining and exports CSV.

<details>
<summary><b>Measured battery life</b></summary>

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

<details>
<summary><b>Power details</b></summary>

- **Battery reading:** a 1:2 divider on GPIO0 and a LiPo discharge curve. It reads high while charging, and full with no battery.
- **Panel power** is on only while redrawing. The audio circuits are held off.
- **Clock drift:** the sleep clock runs about 4.5 minutes a day fast. Each time sync measures it (`Clock corrected by ...`), and sleeps are stretched to match.
- **USB:** a sleeping board's USB is off. It stays awake while a computer is connected; chargers don't count. Turn off **Stay awake on USB** to test real sleep while plugged in.

</details>

<a id="how-it-works"></a>

## How it works

<details>
<summary><b>Firmware updates</b></summary>

Each night the board checks this project's [latest release](https://github.com/alizaliz/esp-ePaper-bin-tracker/releases/latest). If it's newer, it downloads it (about a minute), restarts into it and redraws.

- **Safe to fail:** the update goes into a second slot, and must fetch the schedule before it's kept. Otherwise the board goes back to the old version and won't retry that one.
- **Skipped** below 30% battery, and for development builds.
- **Settings page:** shows the version and update progress, and has **Check for updates now**.
- Settings and the schedule are kept.

</details>

<details>
<summary><b>Data sources</b></summary>

| Data | Source | Notes |
| --- | --- | --- |
| Collection days | The Council's collection day page | Read until the dates (~16KB of 2.7MB). Dates have no year, so it picks the year the date falls on that weekday. HTML, not an API, so a redesign can break it. |
| Weather | [Open-Meteo](https://open-meteo.com) | Midday temperature and weather code for today and tomorrow, one request a day, no key. Plain HTTP: an encrypted connection to its German servers takes 3–10 s longer. |
| Time | NTP (`nz.pool.ntp.org`) | Every wake that gets online |
| Firmware | `github.com/<repo>/releases/latest` | Follows the redirect to the newest tag, avoiding GitHub's 60-requests-an-hour API limit |

</details>

<a id="version-2-hardware"></a>

## Version 2 hardware

> [!WARNING]
> **In progress.** The firmware builds for it, but it hasn't been tested on real hardware yet.

Version 2 swaps the all-in-one board for a Seeed XIAO ESP32C6, a Waveshare e-paper module and a few small parts. The chip and display controller are the same, so the firmware and drawings carry over. Without the Waveshare board's battery hold (~2.5mA), audio circuits and extra chips, it should draw about 20–25µA asleep: around 1mAh a day, or over a year on 500mAh.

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
<summary><b>Building, flashing and differences</b></summary>

```sh
pio run -e xiao-esp32c6 -t upload
```

Releases include `-xiao` files, and a XIAO only installs those.

| On the XIAO | Why |
| --- | --- |
| A flat battery leaves the charge screen up and deep sleeps, checking every 6 hours for charging | It can't switch itself off; the battery's protection circuit is the last line of defence |
| `--°` when there's no forecast | No indoor sensor |
| Logs over USB only | UART0's pin is D6, the display's CS line |
| 1.9MB app slots (the app is 1.6MB) | 4MB flash |

</details>

<a id="development"></a>

## Development

<details>
<summary><b>Project layout</b></summary>

| Path | Purpose |
| --- | --- |
| `src/main.cpp` | Wake, refresh, scheduling and deep sleep |
| `src/auckland_council_client.*`, `src/council_parser.*` | Fetch and parse the collection day page |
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
| `tests/` | Council parser and theme pack tests, and the live page check |
| `tools/` | Theme pack builder, drawing, preview and README image generators |
| `sdkconfig*.defaults`, `partitions*.csv` | ESP-IDF settings and flash layouts for each board |

</details>

<details>
<summary><b>Tests, CI and releases</b></summary>

- `tests/run.sh` runs the Council parser tests against a saved page, and checks the theme pack loader with every built-in pack and thousands of damaged ones.
- `tests/check_live.sh <assessment number>` checks the live page still parses. Run it from home: the Council refuses VPNs and data centres (HTTP 406), so it can't run in CI.
- **CI** builds both boards without `src/config.h`, runs the parser tests and renders the screen previews, failing if anything is off screen.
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
- **Other themes' drawings:** `tools/themes/make_<key>.py`, sharing `tools/themes/art.py`. The drawing scripts need macOS. Rebuild the packs after running one.
- **Art from an artist:** `tools/themes/art_pack.py` exports a theme's images, imports redrawn ones, and draws the theme sheets.

</details>

<details>
<summary><b>Waveshare board notes</b></summary>

[Specs, pinout and schematic](https://docs.waveshare.com/ESP32-C6-ePaper-1.54), and [examples](https://github.com/waveshareteam/ESP32-C6-ePaper-1.54).

- The I/O expander drives panel power (EXIO0), the audio supply (EXIO1) and the battery hold (EXIO5). It's never reset, as that would release the hold.
- PWR (GPIO2) can wake the chip from deep sleep; BOOT (GPIO9) can't.
- ESP-IDF through PlatformIO, not Arduino. `dependencies.lock` pins LVGL and cJSON.

</details>

<a id="licences"></a>

## Licences

- Project code and drawings: MIT (see [`LICENSE`](LICENSE))
- Gochi Hand font, © 2011 Juan Pablo del Peral (Huerta Tipográfica): SIL Open Font License 1.1
- Chakra Petch font, © 2018 The Chakra Petch Project Authors: SIL Open Font License 1.1
- Space Mono font, © 2016 The Space Mono Project Authors: SIL Open Font License 1.1
- IBM Plex Serif and IBM Plex Sans fonts, © 2017 IBM Corp.: SIL Open Font License 1.1
- Pixelify Sans font, © 2021 The Pixelify Sans Project Authors: SIL Open Font License 1.1
- Bangers font, © 2010 The Bangers Project Authors: SIL Open Font License 1.1
- Comic Neue font, © 2014 The Comic Neue Project Authors: SIL Open Font License 1.1
- Press Start 2P font, © 2012 The Press Start 2P Project Authors: SIL Open Font License 1.1
- Weather data: [Open-Meteo](https://open-meteo.com), CC BY 4.0
