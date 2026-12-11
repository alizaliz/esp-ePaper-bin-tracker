#pragma once

// Default settings, built into the firmware. Settings saved from the config
// page (docs/config/index.html, over USB) override these and are kept in
// flash, so you normally don't need to edit this file.
//
// Optional: to build your own values in as defaults, copy this file to
// src/config.h and edit it. src/config.h is git-ignored, so credentials are
// never committed. Without it, the build uses this file.

// Wi-Fi network (2.4GHz) used to fetch the schedule and weather and set the clock.
#define WIFI_SSID ""
#define WIFI_PASSWORD ""

// Auckland Council address ID. Look your address up at
// https://www.aucklandcouncil.govt.nz/en/rubbish-recycling/rubbish-recycling-collections/rubbish-recycling-collection-days.html
// The results page URL ends in /<address ID>.html.
#define COUNCIL_ADDRESS_ID ""

// 1: show the midday weather forecast from Open-Meteo, falling back to the
// onboard sensor's temperature if there's no forecast. 0: always show the
// onboard sensor's temperature (indoors).
#define USE_ONLINE_WEATHER 1

// Location for the online weather, in decimal degrees. NAN for none: the
// board shows the indoor temperature until it's set on the config page.
#define WEATHER_LATITUDE NAN
#define WEATHER_LONGITUDE NAN

// The evening before a pickup, the device wakes at this hour (24h, local
// time) and shows TONIGHT as a reminder to put the bins out.
#define BIN_NIGHT_HOUR 18

// The device wakes just after midnight each day once its clock has been set.
// If the clock has never been set (no Wi-Fi time sync yet), it sleeps for this
// many hours instead.
#define REFRESH_INTERVAL_HOURS 24

// 0: convert the screen to black and white with a plain threshold (crisp text).
// 1: use Floyd-Steinberg dithering so greyscale images show as shading.
#define DISPLAY_DITHERING 0

// 1: rotate the image 180 degrees so the USB-C and LED end of the board is at
// the top. 0: the panel's native orientation, with that end at the bottom.
#define DISPLAY_FLIP 1

// Added to the onboard sensor's temperature to correct for the board warming
// it. The device is only awake for a few seconds per wake, so this is usually
// 0. Waveshare's examples use -6 for a board that runs continuously.
#define TEMPERATURE_OFFSET_C 0.0f

// 1: check GitHub for new firmware during the nightly refresh and install
// it automatically.
#define AUTO_UPDATE 1

// GitHub repository whose releases provide firmware updates. Not a setting
// on the config page; change it here if you publish your own fork.
#define UPDATE_REPOSITORY "alizaliz/esp-ePaper-bin-tracker"

// For testing theme downloads before a release: where to fetch <key>.theme
// from instead of the release, e.g. a computer on the same network running
// `python3 -m http.server` in a folder made by
// `tools/themes/build_pack.py --export`. Leave it out normally.
// #define THEME_DOWNLOAD_URL "http://192.168.1.10:8000/"

// The config page, shown as a QR code on the setup screen until the board has
// Wi-Fi and an address. Change it if you publish your own fork.
#define SETTINGS_PAGE_URL "https://alizaliz.github.io/esp-ePaper-bin-tracker/config/"

// 1: stay awake while a computer is connected over USB, so the board can be
// flashed and monitored without entering download mode. Set to 0 to test real
// deep sleep while plugged in. Chargers and power banks never keep it awake.
#define STAY_AWAKE_ON_USB 1

// Below this charge (%), the screen shows the low battery icon and a sleepy
// Binny, until the charge is back above LOW_BATTERY_PERCENT + 5. 10 to 50;
// the board switches itself off at 3.5V (about 5%) to protect the battery.
#define LOW_BATTERY_PERCENT 10
