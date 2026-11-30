# esp-ePaper-bin-tracker

[![CI](https://github.com/alizaliz/esp-ePaper-bin-tracker/actions/workflows/ci.yml/badge.svg)](https://github.com/alizaliz/esp-ePaper-bin-tracker/actions/workflows/ci.yml)

A battery-powered e-paper display that shows your next Auckland Council rubbish, recycling and food scraps collection. It runs on the [Waveshare ESP32-C6 1.54" e-Paper board](https://www.waveshare.com/esp32-c6-epaper-1.54.htm), wakes once a day to fetch the schedule, and sleeps the rest of the time.

![Labelled diagram of the screen and the board's controls](docs/images/diagram.svg)

- Shows which bins go out on the next pickup day, and when it is
- Reminds you the evening before (`TONIGHT`) and on the day (`TODAY`)
- Binny, a doodled mascot whose face changes with the day and the board's mood
- The midday weather forecast, as an icon and a temperature
- Drawn throughout in a hand-drawn, pen-on-paper style
- Keeps working through Wi-Fi outages, and only shows status icons when something needs attention
- Blinks the LED when the battery needs charging
- Updates its own firmware from this project's releases

## Setup

### What you need
- The Waveshare ESP32-C6 1.54" e-Paper board, and a USB-C data cable
- Optional: a 3.7V lithium battery with an MX1.25 plug (it charges over USB-C)
- A computer with Python 3.10 or later, and Chrome, Edge or Firefox

<details>
<summary>No build tools? Flash a release instead</summary>

Each [release](https://github.com/alizaliz/esp-ePaper-bin-tracker/releases) includes `bin-tracker-<version>-full.bin`, a complete image to flash at address `0x0`. In Chrome or Edge, open [Espressif's web flasher](https://espressif.github.io/esptool-js/), connect to the board, add the file at address `0x0` and click **Program**. Then skip to step 3.

The full image erases everything on the board, including saved settings, so use it to set up a board from scratch. A board that's already set up updates itself (see [Firmware updates](#firmware-updates)).

</details>

### 1. Install the tools
```sh
python3 -m venv .venv
source .venv/bin/activate
pip install platformio
```

### 2. Build and flash
Plug the board in, then:
```sh
pio run -t upload      # build and flash
pio device monitor     # optional: watch the log (Ctrl+C to exit)
```
The first build downloads the ESP-IDF toolchain and LVGL, which takes a few minutes. The firmware doesn't need any of your details built in.

### 3. Configure it from the settings page
Settings are made in a web page that talks to the board over USB, and are saved on the board.

1. Open the settings page, **[alizaliz.github.io/esp-ePaper-bin-tracker/config/](https://alizaliz.github.io/esp-ePaper-bin-tracker/config/)**, in a recent desktop Chrome, Edge or Firefox.
2. Click **Connect** and choose the bin tracker. Close `pio device monitor` first, as only one program can use the port.
3. Fill in your **Wi-Fi network**, your **Assessment number**, and your **location** for the weather. **Use this computer's location** fills in the weather location and shows your nearest street address, ready to search for on the Council's page. To find the Assessment number, search for your address on the [Council's collection day page](https://www.aucklandcouncil.govt.nz/en/rubbish-recycling/rubbish-recycling-collections/rubbish-recycling-collection-days.html); it's also the number at the end of the results page's address.
4. Click **Save and restart**.

To use the page offline, serve it locally with `python3 -m http.server 8765 --bind 127.0.0.1 --directory docs/config` and open http://localhost:8765.

The page also sets the reminder time, the low battery level, the screen orientation and more. Come back to it any time to change them. The Wi-Fi password is never shown, and stays as it is unless you type a new one.

<details>
<summary>All settings</summary>

| Setting | Default | What it does |
| --- | --- | --- |
| Wi-Fi network and password | none | Must be a 2.4GHz network |
| Assessment number | none | Identifies your address on the Council website |
| Midday forecast | on | Off shows the onboard sensor's indoor temperature instead |
| Latitude and longitude | central Auckland | Location for the weather |
| Show TONIGHT from | 18:00 | Time on the evening before a pickup when the reminder appears |
| Blink the LED at TONIGHT | on | |
| Low battery reminder | 10% | The LED double-blinks below this charge. 10 to 50%: it can't go lower, because the board switches itself off at 3.5V (about 5%) to protect the battery. |
| USB-C end at the top | on | Rotates the screen 180° |
| Dither greyscale images | off | Shades greys with dots instead of a hard threshold. The drawings are already black and white, so this only makes text grainier; best left off. |
| Indoor sensor correction | 0°C | Added to the onboard sensor's temperature |
| Fallback refresh interval | 24 hours | Only used until the clock has been set |
| Stay awake on USB | on | Keeps the board awake while a computer is connected, for flashing, logs and this page |
| Automatic updates | on | Install new firmware releases overnight |

To build your own defaults into the firmware instead, copy `src/config.example.h` to `src/config.h` (git-ignored) and edit it. Settings saved from the page override them.

</details>

### 4. Check it's working
Within about 15 seconds of restarting, the screen redraws. The log (in `pio device monitor`, or under **Device log** on the settings page) shows something like:
```
Forecast for 2026-10-07 12:00: 16.4 C, partly cloudy
Next pickup 2026-10-08: rubbish 1, recycling 1, food scraps 1
Next refresh at 2026-10-07 00:05
Computer connected over USB: staying awake for flashing, logs and the config page.
```
While it's plugged into a computer, the board stays awake. Unplug it, or run it from a battery or USB charger, and it sleeps until the next refresh.

<details>
<summary>Troubleshooting</summary>

| Problem | Fix |
| --- | --- |
| Upload can't find or connect to the board | The board is probably asleep, so its USB is off. Disconnect the battery, hold **BOOT** while unplugging and replugging USB-C, then upload again. |
| Settings page can't connect | Close `pio device monitor` or anything else using the port. If the board is asleep, press **PWR** to wake it. |
| `Failed to resolve component 'lvgl__lvgl'` | A one-off PlatformIO ordering issue on the first build after a clean. Run the build again. |
| `no Wi-Fi network set` | Set up Wi-Fi on the settings page. |
| `no connection to "<SSID>"` | Check the Wi-Fi name and password, and that the network is 2.4GHz. |
| `collection dates not found` or HTTP 406 | HTTP 406 means the Council website refused the connection: it blocks VPNs, so the board's network must connect directly. Otherwise, check the Assessment number. If it's right, the Council website layout may have changed (see Data sources under [How it works](#how-it-works)). |
| Screen shows `--°` instead of the weather | Neither the forecast nor the onboard sensor could be read. |
| Screen says "Battery flat, CHARGE" and the board won't respond | The battery fell below 3.5V, so the board switched itself off to protect it. Plug in USB-C: it starts straight away and refreshes while it charges. |

</details>

## How it works

### The screen
| Upcoming pickup | Evening before | Pickup day |
| :---: | :---: | :---: |
| ![Upcoming pickup](docs/images/screen_upcoming.png) | ![TONIGHT the evening before](docs/images/screen_tonight.png) | ![TODAY on the pickup day](docs/images/screen_today.png) |
| Rubbish and food scraps go out Thursday | From 6pm the evening before | On the day |

| Out of date | Low battery | Several problems |
| :---: | :---: | :---: |
| ![Schedule out of date](docs/images/screen_stale.png) | ![Low battery](docs/images/screen_low_battery.png) | ![Offline, low battery and out of date](docs/images/screen_offline.png) |
| The dates may be old | The LED also blinks | Offline, low battery and out of date, with no forecast |

| Battery flat |
| :---: |
| ![Battery flat: the board has switched itself off](docs/images/screen_charge.png) |
| Below 3.5V, left up while the board is off |

- **Speech bubble:** the next pickup day, e.g. `THU 8`, and icons for the bins going out on it. From 6pm the evening before, the bubble turns black and says `TONIGHT`; on the day it says `TODAY`.
- **Binny:** the face below the bubble. On ordinary days it picks a face at random (happy, grinning, cheeky, blushing, whistling, melting, wearing specs or hot), never the same two days running. On bin night it's star-struck, partying or heart-eyed, and on collection day cool in sunglasses, laughing or wearing a halo, again picked at random. It's worried when offline or the dates may be old, and sleepy when the battery is low.
- **Weather:** the forecast for midday, beside Binny: an icon (sun, sun and cloud, cloud, fog, drizzle, rain, snow or thunder) with the temperature written over its lower left. Until 2pm it's today's midday; after that, tomorrow's, so the `TONIGHT` reminder shows the weather for collection day.
- **Status icons:** only when something needs attention, between Binny and the weather: a slashed Wi-Fi icon when this refresh couldn't get online, a battery when it's low, and a clock turning back when the dates may be old.
- **Battery flat:** below 3.5V the board leaves a "Battery flat, CHARGE" screen up and switches itself off completely (see Battery and power below).
- **Out of date:** when the pickup day has passed, the last successful fetch was over 48 hours ago, or the board lost power and couldn't get online, the bubble says "Last known" and `TODAY` and `TONIGHT` aren't shown.

The forecast comes from Open-Meteo. If there's no forecast for the right day (the board has never been online, or the fetch failed), the screen shows the onboard sensor's temperature, labelled "inside".

### Daily routine
The board spends almost all its time in deep sleep. The e-paper screen keeps its image with no power, so the schedule stays visible.

| When | What happens |
| --- | --- |
| **00:05** every night | Full refresh: connect to Wi-Fi, set the clock, fetch the schedule and weather, check for a firmware update, redraw the screen, then sleep. Takes about 5 seconds. |
| **18:00** the evening before a pickup | Full refresh showing `TONIGHT`, and a slow blink of the LED for 10 seconds |
| After a failed refresh | Retry in an hour, up to three times, then return to the normal schedule |
| Every 10 minutes, while the battery is low | Double-blink the LED for 10 seconds, then sleep again. No Wi-Fi or redraw. |
| PWR press, power on or reset | Full refresh straight away |

Any wake that runs longer than 90 seconds, for example because of a hung network request, is cut short with a retry due in an hour.

### Firmware updates
Once a night, after fetching the schedule, the board checks this project's [latest release](https://github.com/alizaliz/esp-ePaper-bin-tracker/releases/latest). If it's newer than the running firmware, the board downloads it (about a minute), restarts into it and redraws the screen.

- **Safe to fail:** the update goes into a second firmware slot. New firmware has to fetch the schedule successfully before it's kept; if it crashes or can't, the board goes back to the previous version on its next restart, and won't try that version again.
- **Skipped** when the battery is below 30%, or for firmware built on a computer (a development build) rather than a release.
- **Settings page:** shows the running version, has a **Check for updates now** button, and can turn automatic updates off. While an update runs, it shows each step: checking, downloading with a progress bar, installing and restarting, then confirms the new version once the board answers again (or says if it rolled back). Firmware before v1.3.1 doesn't report progress, so the page just says to check the version afterwards.
- Saved settings and the schedule are kept across updates.

### LED and buttons
| | |
| --- | --- |
| **Green LED, slow blink** | Bin night: put the bins out |
| **Green LED, double-blink** | Battery below 10%: charge it. Stops once it's back above 15%. |
| **Red LED** | Charging. This is controlled by the board's charger, not the firmware. |
| **PWR button** | Press to restart and refresh now. On battery, it also turns the board on. |
| **BOOT button** | Hold while powering on to enter download mode for flashing |

### When things go wrong
| Situation | What you see |
| --- | --- |
| Wi-Fi down | The last schedule, a worried Binny, a slashed Wi-Fi icon and indoor readings. Retries hourly. |
| Offline for days, or the pickup day has passed | "Last known" in the bubble and the history icon |
| Power loss | The last schedule is saved in flash, so it's redrawn as soon as power returns |
| Council website changed | The fetch fails and the last schedule stays on screen. The parser may need updating. |

<details>
<summary>Data sources</summary>

- **Collection days:** the Council's collection day page for your address, `.../rubbish-recycling-collection-days/<assessment number>.html`. The page is about 2.7MB, but the household collection dates are in the first ~16KB, so the board stops reading once it has them. Dates come without a year, such as `Thursday, 8 October`, so the year is taken as the one in which that date falls on that weekday. This relies on the page's HTML rather than a published API, so a site redesign can break it.
- **Weather:** [Open-Meteo](https://open-meteo.com) hourly forecast for your location, in Auckland time: the 12:00 temperature and weather code for today and tomorrow. It's free and needs no API key. One request covers both days, so it's fetched about once a day and reused by later wakes, including the evening reminder. The request uses plain HTTP: Open-Meteo's servers are in Germany, and setting up an encrypted connection that far takes the board 3–10 seconds instead of about 1. The weather data isn't sensitive; everything else uses HTTPS.
- **Time:** NTP from `nz.pool.ntp.org`, on every wake that gets online. The clock keeps running through deep sleep.
- **Firmware updates:** the board follows `github.com/<repo>/releases/latest` to find the newest release's tag, then downloads `bin-tracker-<tag>-app.bin` from it. It doesn't use GitHub's API, which only allows 60 requests an hour per network without a login.

</details>

### Battery life
The board keeps a daily log of its battery level and activity for the last 60 days: battery voltage and percentage, number of wakes, time awake, and time spent connecting to Wi-Fi. The **Battery log** on the settings page shows it, estimates days remaining once there are three or more days of falling readings, and can download it as CSV. Time spent staying awake for a computer isn't counted.

A full refresh spends roughly 5 seconds awake: Wi-Fi about 0.8 s, clock sync under 0.1 s, weather about 1.3 s, schedule about 1.3 s and the screen about 1.4 s (each refresh logs this as `Timing (ms): ...`). **Measured with a USB power meter** (5V side, so it includes the board's charger and regulator): a refresh draws about 0.3W on average, peaking around 0.4W, which is roughly 0.14mAh from the battery. With one or two refreshes a day, that's about 0.15–0.3mAh a day.

#### Measured on the Waveshare board

![Daily battery level from the board's log, October to November 2026: flat at 100% while on USB, then two discharges from about 90% to empty in 4 and 5 days](docs/images/battery_log.svg)

**A full charge of the 500mAh battery lasts 4 to 5 days.** That's an average draw of about 4mA. The refreshes account for under 0.3mAh a day, so over 99% of the battery goes on the time the board spends asleep, when it should draw well under 0.1mA.

- **Most of it is the board's battery hold circuit.** On battery, the board stays on only while a transistor (T2) holds its battery switch closed, and T2 is driven through a 1kΩ resistor (R64). That costs about 2.5mA the whole time the board is on, asleep or not. Firmware can't avoid it: releasing the hold turns the board off, and only the PWR button or USB power can turn it back on.
- **The audio circuits were powered all the time.** Their regulator is switched on by a pull-up, and the firmware never turned it off. v1.4.2 holds it off, but holding the pin low against its 10kΩ pull-up (R89) costs about 0.33mA itself, and the second discharge shows no clear improvement.
- **The battery is run very low.** The last reading before it went flat was 3.03V, low enough to shorten a LiPo's life if it happens often.
- **The log itself is now reliable.** Before v1.4.2, the board's sleep clock ran about 4.5 minutes a day fast, so the 00:05 refresh sometimes ran before midnight and logged a day twice. The firmware now measures that drift at each clock sync and corrects its sleep times, and since then each day appears once.

| Discharge | Start | End | Days | Average draw |
| --- | --- | --- | --- | --- |
| 27 to 31 Oct | 92% (4.12V) | 10% (3.57V) | 4 | about 4mA |
| 12 to 17 Nov (v1.4.2) | 88% (4.08V) | empty (3.03V) | 5 | about 4mA |

Percentages are estimated from the battery voltage, so treat the draw as approximate. The data is in `docs/data/battery-log-waveshare.csv`, in the same format as the settings page's **Download CSV**; `python3 tools/docs/make_battery_chart.py` redraws the chart from it.

#### Improvements for the next hardware

The next build drops the all-in-one board for a small ESP32-C6 board, a display module and the battery, with nothing else. The aim is months on a charge instead of days. The parts and wiring are under [Version 2 hardware](#version-2-hardware-in-progress).

| Change | Why | Expected saving |
| --- | --- | --- |
| A board without a battery hold circuit, such as the Seeed XIAO ESP32C6 | Removes the 2.5mA through T2's base | About 2.5mA, most of the drain |
| No audio codec, microphone, SD card, RTC chip or I/O expander | No extra regulators, pull-ups or chips to keep powered or held off | About 0.3–0.5mA |
| Battery divider made from 1MΩ resistors (this board uses 200kΩ) | Leaks about 2µA instead of 10µA | About 8µA |
| Display left powered and put in its own deep sleep, without a power switch | Its deep sleep draws about 1µA, and it saves an I/O pin | Small |
| ~~Stop refreshing at about 3.5V and draw a "charge me" screen~~ Done in firmware, on this board too | The e-paper keeps the message with no power, and the cell isn't run down to 3V | Protects the battery |
| Show low battery on screen only, instead of waking every 10 minutes to blink the LED | Each blink wake costs a little; the screen already shows a low battery icon | Small, but it's at the worst time |

On paper, that's about 20–25µA asleep plus about 0.3mAh a day for refreshes: around 1mAh a day, or over a year on 500mAh. In practice the battery's own self-discharge is likely to be the limit.

<details>
<summary>Battery and power</summary>

- The battery voltage is read through the board's divider on GPIO0 and converted to a percentage with a lithium polymer discharge curve. With no battery connected, the charger's output reads as full.
- Wi-Fi reconnects quickly: the board remembers the router it last used (saved in flash) and connects straight to it without scanning, asks for its previous IP address, and skips the address conflict check. It usually connects in about 0.7 seconds. If the remembered router doesn't answer within 6 seconds, for example after a router change, it forgets it and scans as normal.
- Every wake keeps the board's battery power hold switched on. The panel is powered only while it's being redrawn.
- **Battery cutoff:** if a wake reads the battery below 3.5V (a resting LiPo has about 5% left there), the board draws the "Battery flat, CHARGE" screen and releases the battery hold, which switches it off completely. Only the battery voltage divider stays connected, about 10µA, so the cell can sit for months without being harmed. The PWR button or USB power turns it back on. If it's still running two seconds after releasing the hold, it must be on USB power, so it latches the hold again and carries on as normal while the battery charges. Below 3.7V (about 30%) the board also wakes every hour just to read the battery: near empty the cell can fall from 3.6V to 3V within a day, so the once-a-day refresh alone could miss the cutoff, which is what happened on 23 November.
- The low battery LED uses light sleep between blinks, so the 10-minute reminder wakes cost little.
- The board doesn't wait the random 0–5 seconds ESP-IDF normally adds before the first time request (meant to spread out many devices starting at once). Each sync logs how far the clock had drifted (`Clock corrected by ...`).
- Deep sleep turns off USB, so a sleeping board can't be flashed or configured. It stays awake while a computer is connected; turn off **Stay awake on USB** to test real sleep while plugged in. Chargers and power banks don't count as a computer.

</details>

## Version 2 hardware (in progress)

Version 2 replaces the all-in-one Waveshare board with a Seeed XIAO ESP32C6, a separate e-paper module, a battery and a few small parts. It keeps the same chip and the same display controller, so the firmware and the drawings carry over. The firmware has a separate build for it, not yet tested on real hardware.

### Parts

| # | Part | Qty | Approx. price (US$) | Purpose and notes |
|---|---|---|---|---|
| 1 | Seeed Studio XIAO ESP32C6 | 2 | 5–7 each | The main board: same chip as the Waveshare board, with a LiPo charger, USB-C and its own LED, drawing about 15µA asleep. The second is a spare. Buy it with headers already soldered on. |
| 2 | Waveshare 1.54inch e-Paper Module (B/W, 200×200) | 1 | 12–15 | The display, with its driver circuit and 8-wire lead. **The listing must say V2 or SSD1681**: the older version uses a different controller. |
| 3 | 3.7V single-cell LiPo, 500mAh, with protection circuit | 1 | 5–8 | For example size 503035 (5 × 30 × 35mm). Check the plug polarity, because it varies between sellers. |
| 4 | 1MΩ resistor | 2 | cents | A voltage divider so the board can read the battery. They draw about 2µA, against 10µA for the more common 200kΩ. |
| 5 | 100nF ceramic capacitor | 1 | cents | Keeps the battery reading steady, which resistors this large need. |
| 6 | 6×6mm tactile push button | 1–2 | cents | Wakes the board and refreshes the screen, like the PWR button now. |
| 7 | Hook-up wire, and a breadboard or perfboard | — | — | A breadboard while testing, then perfboard once it works. |

That's about US$25–35, including the spare XIAO.

### Wiring

![Wiring diagram: the XIAO ESP32C6 in the middle, the e-paper module on the right wired to 3V3, GND, D10, D8 and D3 to D6, the battery divider and capacitor on D0, the button on D1, and the battery on the pads underneath](docs/images/wiring_v2.svg)

| XIAO pin | Connects to | Wire on the module's lead |
|---|---|---|
| 3V3 | Display VCC | Grey |
| GND | Display GND | Brown |
| D10 | Display DIN | Blue |
| D8 | Display CLK | Yellow |
| D6 | Display CS | Orange |
| D5 | Display DC | Green |
| D4 | Display RST | White |
| D3 | Display BUSY | Purple |
| D0 (A0) | Battery divider: R1 to BAT+, R2 and C1 to GND | — |
| D1 | Button, other side to GND | — |
| BAT+, BAT− (pads underneath) | Battery | — |

- D0, D1 and D2 are the only pins that can read a voltage or wake the board from deep sleep, so they're kept for the battery reading and the button. D2, D7 and D9 stay free.
- The button needs no resistor: the firmware turns on the pin's internal pull-up.
- The display stays powered and is put into its own deep sleep, so it needs no power switch.
- Check the lead's colours against the labels on the module before connecting: they can differ between batches.
- `python3 tools/docs/make_wiring.py` redraws the diagram.

### Building and flashing

```sh
pio run -e xiao-esp32c6 -t upload
```

`pio run` on its own still builds the Waveshare board. Releases include both: the XIAO's files have `-xiao` in their names (`bin-tracker-<version>-xiao-full.bin` to flash from scratch), and a XIAO only ever installs the XIAO updates.

Differences from the Waveshare board:

- **Flat battery:** the XIAO can't switch itself off. Below 3.5V it shows the "Battery flat, CHARGE" screen and deep sleeps, waking for a moment every 6 hours to check whether it's charging. Once the battery reads above 3.7V it carries on as normal. The battery's protection circuit is the last line of defence.
- **No indoor sensor:** with no forecast, the temperature shows `--°`.
- **LED:** the XIAO's user LED does the bin night and low battery blinks. The charge LED is the XIAO's own.
- **Logs:** they go over USB only, because UART0's pin is D6, the display's CS line.
- **Flash:** 4MB, so each app slot is 1.9MB, against 4MB on the Waveshare board. The app is 1.6MB now.

## Development

<details>
<summary>Project layout</summary>

| Path | Purpose |
| --- | --- |
| `src/main.cpp` | Wake, refresh, scheduling and deep sleep |
| `src/auckland_council_client.*`, `src/council_parser.*` | Fetch and parse the collection day page |
| `src/weather_client.*`, `src/weather_types.h` | Midday forecast from Open-Meteo, and its weather icons |
| `src/network.*`, `src/https_client.*` | Wi-Fi, NTP and streaming HTTPS |
| `src/settings.*`, `src/config_service.*` | Settings, and the settings page's USB serial channel |
| `src/storage.*`, `src/stats.*` | Values saved in flash, and the daily battery log |
| `src/ota_updater.*` | Firmware updates from GitHub releases, with rollback |
| `src/ui/bin_screen.*` | Screen layout: plain LVGL, previewable on a computer |
| `src/ui/mono_convert.*` | Greyscale to black and white, and the 180° flip |
| `src/display_manager.*`, `src/epd_ssd1681.*` | LVGL setup and the e-paper panel driver |
| `src/shtc3.*`, `src/battery.*` | Onboard sensor and battery reading |
| `src/board_power.*`, `src/board_pins.h`, `src/Kconfig.projbuild` | Each board's pins and power control: the Waveshare board's I/O expander (panel power, battery hold, LED), or the XIAO's GPIOs and antenna switch. The board is a Kconfig choice |
| `src/config.example.h` | Default settings built into the firmware |
| `components/fonts/` | Generated fonts: Gochi Hand |
| `components/doodles/` | Generated drawings: the bubble, bins, weather, Binny and status icons |
| `docs/config/` | The settings page (Web Serial), published with GitHub Pages |
| `docs/images/`, `docs/data/` | README images, and the battery log behind the chart |
| `tests/` | Council parser tests, fixture and the live page check |
| `tools/fonts/`, `tools/doodles/` | Generators for the fonts and the drawings |
| `tools/preview/` | Renders the screen to PNGs on a computer |
| `tools/docs/` | Regenerates the README images, the battery chart and the version 2 wiring diagram |
| `.github/workflows/` | CI and releases |
| `sdkconfig.defaults`, `partitions.csv` | ESP-IDF settings and the flash layout (two 4MB app slots for updates) |
| `sdkconfig.xiao.defaults`, `partitions_4mb.csv` | The XIAO build's extra settings (board, 4MB flash, USB-only logging) and its flash layout (two 1.9MB app slots) |

</details>

<details>
<summary>Tests, CI and releases</summary>

- `tests/run.sh` runs the Council parser tests on your computer, against a saved copy of the page's markup.
- `tests/check_live.sh <assessment number>` checks the live Council page still parses, from your own connection. Run it now and then, or if boards start showing the out of date icon. The Council website refuses requests from VPNs and data centres (HTTP 406), including GitHub's servers, which is why this check isn't automated.
- **CI** (`.github/workflows/ci.yml`) runs on every push: it builds the firmware without `src/config.h`, so it's the same firmware that gets published, with no personal details. It also runs the parser tests and renders the screen previews, failing if anything is off screen. The firmware and previews are attached to each run.
- **Releases:** push a version tag to publish one, e.g. `git tag v1.0.0 && git push origin v1.0.0`. The release workflow builds the firmware, checks its version matches the tag, and attaches the app image (for over-the-air updates), a full image (for flashing from scratch) and checksums.
- The firmware's version comes from `git describe`: exactly the tag (e.g. `v1.1.0`) for release builds, otherwise something like `v1.1.0-3-gabc1234-dirty`. It's logged at boot. Boards install a release automatically only if it's newer than their version, and never replace a development build overnight; **Check for updates now** on the settings page works on any build.
- Release versions must be `vX.Y.Z`. Boards compare them numerically, so `v1.10.0` is newer than `v1.9.0`.

</details>

<details>
<summary>Previewing the screen and updating images</summary>

```sh
pio run                              # once, so LVGL is downloaded
./tools/preview/run.sh               # writes PNGs to tools/preview/out/
python3 tools/docs/make_images.py    # refreshes docs/images/ and the diagram
```
The preview uses the same layout code, fonts, drawings and black and white conversion as the firmware. It renders each screen state, each of Binny's faces and each weather icon, and warns if anything is drawn off screen. It needs a C/C++ compiler and zlib, both included with macOS.

</details>

<details>
<summary>Fonts and drawings</summary>

- The handwriting is [Gochi Hand](https://fonts.google.com/specimen/Gochi+Hand). Fonts are compiled into the firmware as bitmaps and contain only the characters the screen uses. To add characters or sizes, edit `tools/fonts/generate.sh` and run it. It needs Node.js. Then add any new font to `components/fonts/CMakeLists.txt` and `fonts.h`.
- Every drawing (the speech bubble, bins, weather, Binny and the status icons) is SVG in `tools/doodles/make_doodles.py`. It draws each line twice, slightly offset, roughens them with an SVG turbulence filter so they wobble like pen on paper, then rasterises, thresholds and writes 1-bit LVGL images with transparent backgrounds to `components/doodles/`. Edit the drawings there and run `python3 tools/doodles/make_doodles.py`; it needs macOS (Quick Look and `sips` do the rasterising).

</details>

<details>
<summary>Hardware notes</summary>

Board specs, pinout and schematic: [Waveshare docs](https://docs.waveshare.com/ESP32-C6-ePaper-1.54) and [examples](https://github.com/waveshareteam/ESP32-C6-ePaper-1.54). Details that matter to this firmware:

- The e-paper panel is powered through I/O expander pin EXIO0, and the battery power hold is on EXIO5. The expander's registers are written directly and never reset, because a reset would briefly release the power hold.
- The green LED is on EXIO4 and is active low. The red LED belongs to the charger.
- Flash layout: two 4MB app slots (`ota_0` at `0x10000`, `ota_1` at `0x410000`) and the OTA record at `0x810000`. Rollback is enabled in the bootloader.
- The PWR button (GPIO2) can wake the chip from deep sleep. BOOT (GPIO9) can't, so the firmware doesn't use it.
- The project uses ESP-IDF, not Arduino, through PlatformIO. LVGL and cJSON are ESP-IDF components; `dependencies.lock` pins their versions.

</details>

## Licences
- Project code and the drawings: MIT (see `LICENSE`)
- Gochi Hand font, copyright 2011 Juan Pablo del Peral (Huerta Tipográfica): SIL Open Font License 1.1
- Weather data: [Open-Meteo](https://open-meteo.com), CC BY 4.0, free for non-commercial use
