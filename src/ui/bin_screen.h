#pragma once

#include "lvgl.h"

#include "../collection_types.h"
#include "../weather_types.h"
#include "theme.h"

// Everything shown on the main screen.
struct BinScreenData {
  Date pickup;        // next collection day
  bool isToday = false;
  bool isTonight = false;  // evening before the pickup: put the bins out
  bool isStale = false;    // the schedule may be out of date (old or past)

  // Which bins go out on the pickup day
  bool rubbish = false;
  bool recycling = false;
  bool foodScraps = false;
  bool garden = false;

  bool wifiConnected = false;  // whether this refresh got online
  bool batteryLow = false;

  // The midday forecast. Without one (sky Unknown), temperatureC is the
  // onboard sensor's indoor reading, if hasTemperature.
  Sky sky = Sky::Unknown;
  bool hasTemperature = false;
  int temperatureC = 0;

  // Changes once a day (e.g. days since 1970), to vary the mascot's face.
  // 0 if the date isn't known.
  int dayNumber = 0;
};

// Builds the main screen for a 200x200 display, in the given theme. Plain
// LVGL with no ESP-IDF dependencies, so tools/preview can render it on a
// computer.
lv_obj_t* createBinScreen(const BinScreenData& data, const Theme& theme);

// The screen left up when the battery is flat.
lv_obj_t* createChargeScreen(const Theme& theme);

// The screen shown until the board has Wi-Fi and an address: a QR code for
// the config page at `url`.
lv_obj_t* createSetupScreen(const char* url);
