#pragma once

#include <string>

#include "bin_schedule.h"
#include "cJSON.h"
#include "esp_err.h"

// Device settings. config.h supplies the defaults; anything saved from the
// config page (over USB) is kept in flash and overrides them, so settings
// can change without rebuilding the firmware.
struct Settings {
  char wifiSsid[33];
  char wifiPassword[65];
  bool useOnlineWeather;
  double latitude;   // NAN, with longitude, until a location is set
  double longitude;
  int binNightHour;
  bool unusedBinNightLed;  // was the bin night LED blink; kept so saved settings keep their layout
  int lowBatteryPercent;  // MIN_LOW_BATTERY_PERCENT to MAX_LOW_BATTERY_PERCENT
  bool displayFlip;
  bool displayDithering;
  float temperatureOffsetC;
  int refreshIntervalHours;
  bool stayAwakeOnUsb;
  bool autoUpdate;
  char theme[16];  // the theme's key, see src/ui/theme.h; an unknown key draws the default theme
  BinRule bins[BIN_TYPE_COUNT];  // by BinType; everyWeeks 0 for a bin that isn't collected
  HolidayRule holidayRule;
};

// The low battery warning can't be set below this: the board switches itself
// off at 3.5V (about 5%) to protect the cell, so a lower warning would come
// too late to be useful.
constexpr int MIN_LOW_BATTERY_PERCENT = 10;
constexpr int MAX_LOW_BATTERY_PERCENT = 50;

namespace settings {

// Loads the defaults, then any saved settings. Call once at boot, after
// storage::init().
void load();

const Settings& get();

// Checks and saves new settings. Returns an error message, or "" on success.
// They take effect after a restart.
std::string save(const Settings& updated);

// Forgets the saved settings, going back to the defaults built into the
// firmware. Release builds have no Wi-Fi, bins or location, so the board
// shows the setup screen until it's set up again.
esp_err_t reset();

// Whether the board has what it needs: a Wi-Fi network (for the clock) and at
// least one bin. Until then it shows the setup screen.
bool isConfigured(const Settings& s);

// Whether a weather location is set.
bool hasLocation(const Settings& s);

// The config page's address, for the setup screen's QR code.
const char* pageUrl();

// JSON for the config page. The Wi-Fi password is never included, only
// whether one is set.
cJSON* toJson(const Settings& s);

// Applies the fields present in `json` on top of `s`. Missing fields keep
// their current value, so the password can be left unchanged. Returns an
// error message, or "" on success.
std::string applyJson(const cJSON* json, Settings& s);

}  // namespace settings
