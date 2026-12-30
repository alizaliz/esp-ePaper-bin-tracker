#include "settings.h"

#include <algorithm>
#include <cmath>
#include <cstdio>
#include <cstring>

#include "esp_log.h"
#include "nvs.h"

// src/config.h is optional and git-ignored; without it, use the example's
// defaults (no Wi-Fi or address, so the board is set up from the config page).
#if __has_include("config.h")
#include "config.h"
#else
#include "config.example.h"
#endif
// Older copies of config.h don't define it.
#ifndef SETTINGS_PAGE_URL
#define SETTINGS_PAGE_URL "https://alizaliz.github.io/esp-ePaper-bin-tracker/config/"
#endif
#include "holidays_parse.h"
#include "storage.h"
#include "ui/theme.h"

namespace settings {
namespace {

constexpr const char* TAG = "settings";

// Flash key. Change it when Settings' layout changes, and convert the old
// layout in load(), so saved settings aren't lost.
constexpr const char* KEY = "settings_v5";

// Layout saved by firmware that fetched the schedule from the Council's
// website, which needed the address's Assessment number.
constexpr const char* KEY_V4 = "settings_v4";
struct SettingsV4 {
  char wifiSsid[33];
  char wifiPassword[65];
  char councilAddressId[24];
  bool useOnlineWeather;
  double latitude;
  double longitude;
  int binNightHour;
  bool unusedBinNightLed;
  int lowBatteryPercent;
  bool displayFlip;
  bool displayDithering;
  float temperatureOffsetC;
  int refreshIntervalHours;
  bool stayAwakeOnUsb;
  bool autoUpdate;
  char theme[16];
};

// Bin keys in the config page's JSON, by BinType. Theme packs use the same
// names for their bin images.
const char* const BIN_KEYS[BIN_TYPE_COUNT] = {"rubbish", "recycling", "food", "garden"};
const char* const HOLIDAY_RULE_KEYS[HOLIDAY_RULE_COUNT] = {"none", "nextDay", "shiftWeek"};

// Layout saved by firmware that kept the theme's position in a fixed list,
// before themes became packs.
constexpr const char* KEY_V3 = "settings_v3";
struct SettingsV3 {
  char wifiSsid[33];
  char wifiPassword[65];
  char councilAddressId[24];
  bool useOnlineWeather;
  double latitude;
  double longitude;
  int binNightHour;
  bool unusedBinNightLed;
  int lowBatteryPercent;
  bool displayFlip;
  bool displayDithering;
  float temperatureOffsetC;
  int refreshIntervalHours;
  bool stayAwakeOnUsb;
  bool autoUpdate;
  int theme;
};
// The v3 theme positions. Never change this list.
// Some of these themes have since been removed; their keys fall back to
// the default theme when loaded.
const char* const V3_THEMES[] = {"doodle", "cyber", "formal", "kawaii", "manga", "arcade"};

// Layout saved by firmware before themes were added.
constexpr const char* KEY_V2 = "settings_v2";
struct SettingsV2 {
  char wifiSsid[33];
  char wifiPassword[65];
  char councilAddressId[24];
  bool useOnlineWeather;
  double latitude;
  double longitude;
  int binNightHour;
  bool unusedBinNightLed;
  int lowBatteryPercent;
  bool displayFlip;
  bool displayDithering;
  float temperatureOffsetC;
  int refreshIntervalHours;
  bool stayAwakeOnUsb;
  bool autoUpdate;
};

// Layout saved by firmware before automatic updates were added.
constexpr const char* KEY_V1 = "settings_v1";
struct SettingsV1 {
  char wifiSsid[33];
  char wifiPassword[65];
  char councilAddressId[24];
  bool useOnlineWeather;
  double latitude;
  double longitude;
  int binNightHour;
  bool binNightLed;
  int lowBatteryPercent;
  bool displayFlip;
  bool displayDithering;
  float temperatureOffsetC;
  int refreshIntervalHours;
  bool stayAwakeOnUsb;
};

Settings current;

Settings defaults() {
  Settings s = {};
  strncpy(s.wifiSsid, WIFI_SSID, sizeof(s.wifiSsid) - 1);
  strncpy(s.wifiPassword, WIFI_PASSWORD, sizeof(s.wifiPassword) - 1);
  s.useOnlineWeather = USE_ONLINE_WEATHER;
  s.latitude = WEATHER_LATITUDE;
  s.longitude = WEATHER_LONGITUDE;
  s.binNightHour = BIN_NIGHT_HOUR;
  s.lowBatteryPercent = LOW_BATTERY_PERCENT;
  s.displayFlip = DISPLAY_FLIP;
  s.displayDithering = DISPLAY_DITHERING;
  s.temperatureOffsetC = TEMPERATURE_OFFSET_C;
  s.refreshIntervalHours = REFRESH_INTERVAL_HOURS;
  s.stayAwakeOnUsb = STAY_AWAKE_ON_USB;
  s.autoUpdate = AUTO_UPDATE;
  strncpy(s.theme, themes::key(0), sizeof(s.theme) - 1);
  s.holidayRule = HolidayRule::ShiftWeek;  // Auckland Council's rule
  return s;
}

// Saved settings can name a theme this firmware doesn't have (a newer
// firmware's, once themes can be downloaded). The board draws the default
// instead, so validate() doesn't reject it and lose the rest of the
// settings; only the config page refuses an unknown theme. This just makes
// sure the saved name ends.
void ensureTerminated(Settings& s) { s.theme[sizeof(s.theme) - 1] = '\0'; }

std::string validate(const Settings& s) {
  const size_t ssid = strlen(s.wifiSsid);
  const size_t password = strlen(s.wifiPassword);
  if (ssid > 32) return "Wi-Fi name must be at most 32 characters";
  if (password != 0 && (password < 8 || password > 63)) {
    return "Wi-Fi password must be 8 to 63 characters, or empty for an open network";
  }
  for (const BinRule& bin : s.bins) {
    if (bin.everyWeeks > MAX_EVERY_WEEKS) return "Bins go out at most every " + std::to_string(MAX_EVERY_WEEKS) + " weeks";
  }
  if (static_cast<int>(s.holidayRule) >= HOLIDAY_RULE_COUNT) return "Unknown holiday rule";
  // No location (both NAN) is allowed: the board just skips the forecast.
  if (std::isnan(s.latitude) != std::isnan(s.longitude)) {
    return "Set both latitude and longitude, or neither";
  }
  if (!std::isnan(s.latitude)) {
    if (!std::isfinite(s.latitude) || s.latitude < -90 || s.latitude > 90) {
      return "Latitude must be between -90 and 90";
    }
    if (!std::isfinite(s.longitude) || s.longitude < -180 || s.longitude > 180) {
      return "Longitude must be between -180 and 180";
    }
  }
  if (s.binNightHour < 0 || s.binNightHour > 23) return "Bin night hour must be 0 to 23";
  if (s.lowBatteryPercent < MIN_LOW_BATTERY_PERCENT || s.lowBatteryPercent > MAX_LOW_BATTERY_PERCENT) {
    return "Low battery warning must be " + std::to_string(MIN_LOW_BATTERY_PERCENT) + " to " +
           std::to_string(MAX_LOW_BATTERY_PERCENT) + "%";
  }
  if (!std::isfinite(s.temperatureOffsetC) || std::fabs(s.temperatureOffsetC) > 20) {
    return "Temperature offset must be between -20 and 20";
  }
  if (s.refreshIntervalHours < 1 || s.refreshIntervalHours > 168) {
    return "Refresh interval must be 1 to 168 hours";
  }
  return "";
}

std::string copyString(const cJSON* item, char* dest, size_t size, const char* name) {
  if (!cJSON_IsString(item)) return std::string(name) + " must be text";
  if (strlen(item->valuestring) >= size) return std::string(name) + " is too long";
  strncpy(dest, item->valuestring, size - 1);
  dest[size - 1] = '\0';
  return "";
}

}  // namespace

void load() {
  current = defaults();
  Settings saved;
  if (storage::load(KEY, &saved, sizeof(saved)) == ESP_OK) {
    ensureTerminated(saved);
    // Settings saved before the reminder had a floor could have it lower
    // (0 used to turn it off). Raise it rather than reject the whole set.
    if (saved.lowBatteryPercent < MIN_LOW_BATTERY_PERCENT) {
      saved.lowBatteryPercent = MIN_LOW_BATTERY_PERCENT;
    }
    if (validate(saved).empty()) {
      current = saved;
      ESP_LOGI(TAG, "using saved settings");
      return;
    }
  }

  // Convert settings saved in an older layout, keeping the new fields at
  // their defaults, and save them in the current one.
  // The Council address has no equivalent: the bins start empty, so the board
  // shows the setup screen until they're set on the config page.
  SettingsV4 v4;
  if (storage::load(KEY_V4, &v4, sizeof(v4)) == ESP_OK) {
    Settings converted = defaults();
    memcpy(converted.wifiSsid, v4.wifiSsid, sizeof(v4.wifiSsid));
    memcpy(converted.wifiPassword, v4.wifiPassword, sizeof(v4.wifiPassword));
    converted.useOnlineWeather = v4.useOnlineWeather;
    converted.latitude = v4.latitude;
    converted.longitude = v4.longitude;
    converted.binNightHour = v4.binNightHour;
    converted.lowBatteryPercent = std::max<int>(v4.lowBatteryPercent, MIN_LOW_BATTERY_PERCENT);
    converted.displayFlip = v4.displayFlip;
    converted.displayDithering = v4.displayDithering;
    converted.temperatureOffsetC = v4.temperatureOffsetC;
    converted.refreshIntervalHours = v4.refreshIntervalHours;
    converted.stayAwakeOnUsb = v4.stayAwakeOnUsb;
    converted.autoUpdate = v4.autoUpdate;
    memcpy(converted.theme, v4.theme, sizeof(v4.theme));
    ensureTerminated(converted);
    // The old copy stays, so a rollback to the previous firmware keeps its
    // settings. reset() clears it.
    if (validate(converted).empty()) {
      current = converted;  // even if saving fails, rather than lose Wi-Fi
      if (save(converted).empty()) ESP_LOGI(TAG, "converted saved settings to the current format");
    }
    return;
  }

  SettingsV3 v3;
  if (storage::load(KEY_V3, &v3, sizeof(v3)) == ESP_OK) {
    Settings converted = defaults();
    memcpy(converted.wifiSsid, v3.wifiSsid, sizeof(v3.wifiSsid));
    memcpy(converted.wifiPassword, v3.wifiPassword, sizeof(v3.wifiPassword));
    converted.useOnlineWeather = v3.useOnlineWeather;
    converted.latitude = v3.latitude;
    converted.longitude = v3.longitude;
    converted.binNightHour = v3.binNightHour;
    converted.lowBatteryPercent = std::max<int>(v3.lowBatteryPercent, MIN_LOW_BATTERY_PERCENT);
    converted.displayFlip = v3.displayFlip;
    converted.displayDithering = v3.displayDithering;
    converted.temperatureOffsetC = v3.temperatureOffsetC;
    converted.refreshIntervalHours = v3.refreshIntervalHours;
    converted.stayAwakeOnUsb = v3.stayAwakeOnUsb;
    converted.autoUpdate = v3.autoUpdate;
    if (v3.theme >= 0 && v3.theme < static_cast<int>(sizeof(V3_THEMES) / sizeof(V3_THEMES[0]))) {
      strncpy(converted.theme, V3_THEMES[v3.theme], sizeof(converted.theme) - 1);
    }
    // The old copy stays, so a rollback to the previous firmware keeps its
    // settings. reset() clears it.
    if (validate(converted).empty()) {
      current = converted;  // even if saving fails, rather than lose Wi-Fi
      if (save(converted).empty()) ESP_LOGI(TAG, "converted saved settings to the current format");
    }
    return;
  }

  SettingsV2 v2;
  if (storage::load(KEY_V2, &v2, sizeof(v2)) == ESP_OK) {
    Settings converted = defaults();
    memcpy(converted.wifiSsid, v2.wifiSsid, sizeof(v2.wifiSsid));
    memcpy(converted.wifiPassword, v2.wifiPassword, sizeof(v2.wifiPassword));
    converted.useOnlineWeather = v2.useOnlineWeather;
    converted.latitude = v2.latitude;
    converted.longitude = v2.longitude;
    converted.binNightHour = v2.binNightHour;
    converted.lowBatteryPercent = std::max<int>(v2.lowBatteryPercent, MIN_LOW_BATTERY_PERCENT);
    converted.displayFlip = v2.displayFlip;
    converted.displayDithering = v2.displayDithering;
    converted.temperatureOffsetC = v2.temperatureOffsetC;
    converted.refreshIntervalHours = v2.refreshIntervalHours;
    converted.stayAwakeOnUsb = v2.stayAwakeOnUsb;
    converted.autoUpdate = v2.autoUpdate;
    // The old copy stays, so a rollback to the previous firmware keeps its
    // settings. reset() clears it.
    if (validate(converted).empty()) {
      current = converted;  // even if saving fails, rather than lose Wi-Fi
      if (save(converted).empty()) ESP_LOGI(TAG, "converted saved settings to the current format");
    }
    return;
  }

  SettingsV1 old;
  if (storage::load(KEY_V1, &old, sizeof(old)) == ESP_OK) {
    Settings converted = defaults();
    memcpy(converted.wifiSsid, old.wifiSsid, sizeof(old.wifiSsid));
    memcpy(converted.wifiPassword, old.wifiPassword, sizeof(old.wifiPassword));
    converted.useOnlineWeather = old.useOnlineWeather;
    converted.latitude = old.latitude;
    converted.longitude = old.longitude;
    converted.binNightHour = old.binNightHour;
    converted.lowBatteryPercent = std::max<int>(old.lowBatteryPercent, MIN_LOW_BATTERY_PERCENT);
    converted.displayFlip = old.displayFlip;
    converted.displayDithering = old.displayDithering;
    converted.temperatureOffsetC = old.temperatureOffsetC;
    converted.refreshIntervalHours = old.refreshIntervalHours;
    converted.stayAwakeOnUsb = old.stayAwakeOnUsb;
    if (validate(converted).empty() && save(converted).empty()) {
      storage::erase(KEY_V1);
      ESP_LOGI(TAG, "converted saved settings to the current format");
    }
    return;
  }

  // Nothing saved. If this build has Wi-Fi and bins built in (from a
  // local src/config.h), save them, so an update to a release build, which
  // has none, doesn't lose them.
  if (isConfigured(current) && save(current).empty()) {
    ESP_LOGI(TAG, "saved the built-in settings");
  }
}

const Settings& get() { return current; }

bool isConfigured(const Settings& s) {
  if (s.wifiSsid[0] == '\0') return false;
  for (const BinRule& bin : s.bins) {
    if (bin.everyWeeks > 0) return true;
  }
  return false;
}

bool hasLocation(const Settings& s) { return !std::isnan(s.latitude) && !std::isnan(s.longitude); }

const char* pageUrl() { return SETTINGS_PAGE_URL; }

std::string save(const Settings& updated) {
  std::string error = validate(updated);
  if (!error.empty()) return error;
  if (storage::save(KEY, &updated, sizeof(updated)) != ESP_OK) return "Couldn't save to flash";
  current = updated;
  return "";
}

esp_err_t reset() {
  current = defaults();
  storage::erase(KEY_V1);
  storage::erase(KEY_V2);
  storage::erase(KEY_V3);
  storage::erase(KEY_V4);
  return storage::erase(KEY);
}

cJSON* toJson(const Settings& s) {
  cJSON* json = cJSON_CreateObject();
  cJSON_AddStringToObject(json, "wifiSsid", s.wifiSsid);
  cJSON_AddBoolToObject(json, "wifiPasswordSet", s.wifiPassword[0] != '\0');
  cJSON_AddBoolToObject(json, "useOnlineWeather", s.useOnlineWeather);
  // null when no location is set
  if (hasLocation(s)) {
    cJSON_AddNumberToObject(json, "latitude", s.latitude);
    cJSON_AddNumberToObject(json, "longitude", s.longitude);
  } else {
    cJSON_AddNullToObject(json, "latitude");
    cJSON_AddNullToObject(json, "longitude");
  }
  cJSON_AddNumberToObject(json, "binNightHour", s.binNightHour);
  cJSON_AddNumberToObject(json, "lowBatteryPercent", s.lowBatteryPercent);
  cJSON_AddBoolToObject(json, "displayFlip", s.displayFlip);
  cJSON_AddBoolToObject(json, "displayDithering", s.displayDithering);
  cJSON_AddNumberToObject(json, "temperatureOffsetC", s.temperatureOffsetC);
  cJSON_AddNumberToObject(json, "refreshIntervalHours", s.refreshIntervalHours);
  cJSON_AddBoolToObject(json, "stayAwakeOnUsb", s.stayAwakeOnUsb);
  cJSON_AddBoolToObject(json, "autoUpdate", s.autoUpdate);
  // The bins collected: [{"type", "everyWeeks", "date": one regular pickup}]
  cJSON* bins = cJSON_AddArrayToObject(json, "bins");
  for (int i = 0; i < BIN_TYPE_COUNT; ++i) {
    if (s.bins[i].everyWeeks == 0) continue;
    cJSON* bin = cJSON_CreateObject();
    cJSON_AddStringToObject(bin, "type", BIN_KEYS[i]);
    cJSON_AddNumberToObject(bin, "everyWeeks", s.bins[i].everyWeeks);
    const Date d = dateFromDays(s.bins[i].firstDay);
    char date[11];
    snprintf(date, sizeof(date), "%04d-%02d-%02d", d.year, d.month, d.day);
    cJSON_AddStringToObject(bin, "date", date);
    cJSON_AddItemToArray(bins, bin);
  }
  cJSON_AddStringToObject(json, "holidayRule", HOLIDAY_RULE_KEYS[static_cast<int>(s.holidayRule)]);
  // The theme being drawn: the default if the saved one isn't here.
  cJSON_AddStringToObject(json, "theme", themes::find(s.theme) >= 0 ? s.theme : themes::key(0));
  // The themes this firmware has, for the config page's list.
  cJSON* list = cJSON_AddArrayToObject(json, "themes");
  for (size_t i = 0; i < themes::count(); ++i) {
    cJSON* theme = cJSON_CreateObject();
    cJSON_AddStringToObject(theme, "key", themes::key(i));
    cJSON_AddStringToObject(theme, "name", themes::name(i));
    // Others are downloaded when chosen (src/theme_store.h).
    cJSON_AddBoolToObject(theme, "builtIn", themes::isBuiltIn(i));
    cJSON_AddItemToArray(list, theme);
  }
  return json;
}

std::string applyJson(const cJSON* json, Settings& s) {
  if (!cJSON_IsObject(json)) return "settings must be an object";
  std::string error;
  const cJSON* item;

  struct TextField {
    const char* name;
    char* dest;
    size_t size;
  };
  const TextField text[] = {
      {"wifiSsid", s.wifiSsid, sizeof(s.wifiSsid)},
      {"wifiPassword", s.wifiPassword, sizeof(s.wifiPassword)},
  };
  for (const TextField& f : text) {
    if ((item = cJSON_GetObjectItem(json, f.name)) != nullptr) {
      if (!(error = copyString(item, f.dest, f.size, f.name)).empty()) return error;
    }
  }

  struct BoolField {
    const char* name;
    bool* dest;
  };
  const BoolField bools[] = {
      {"useOnlineWeather", &s.useOnlineWeather}, {"displayFlip", &s.displayFlip},
      {"displayDithering", &s.displayDithering}, {"stayAwakeOnUsb", &s.stayAwakeOnUsb},
      {"autoUpdate", &s.autoUpdate},
  };
  for (const BoolField& f : bools) {
    if ((item = cJSON_GetObjectItem(json, f.name)) != nullptr) {
      if (!cJSON_IsBool(item)) return std::string(f.name) + " must be true or false";
      *f.dest = cJSON_IsTrue(item);
    }
  }

  struct NumberField {
    const char* name;
    double* asDouble;
    float* asFloat;
    int* asInt;
  };
  const NumberField numbers[] = {
      {"latitude", &s.latitude, nullptr, nullptr},
      {"longitude", &s.longitude, nullptr, nullptr},
      {"temperatureOffsetC", nullptr, &s.temperatureOffsetC, nullptr},
      {"binNightHour", nullptr, nullptr, &s.binNightHour},
      {"lowBatteryPercent", nullptr, nullptr, &s.lowBatteryPercent},
      {"refreshIntervalHours", nullptr, nullptr, &s.refreshIntervalHours},
  };
  for (const NumberField& f : numbers) {
    if ((item = cJSON_GetObjectItem(json, f.name)) != nullptr) {
      // null clears the location
      if (f.asDouble && cJSON_IsNull(item)) {
        *f.asDouble = NAN;
        continue;
      }
      if (!cJSON_IsNumber(item)) return std::string(f.name) + " must be a number";
      if (f.asDouble) *f.asDouble = item->valuedouble;
      if (f.asFloat) *f.asFloat = static_cast<float>(item->valuedouble);
      if (f.asInt) *f.asInt = static_cast<int>(lround(item->valuedouble));
    }
  }

  // The whole list of bins: any bin left out isn't collected.
  if ((item = cJSON_GetObjectItem(json, "bins")) != nullptr) {
    if (!cJSON_IsArray(item)) return "bins must be a list";
    BinRule bins[BIN_TYPE_COUNT] = {};
    const cJSON* bin = nullptr;
    cJSON_ArrayForEach(bin, item) {
      const char* type = cJSON_GetStringValue(cJSON_GetObjectItem(bin, "type"));
      int index = -1;
      for (int i = 0; i < BIN_TYPE_COUNT; ++i) {
        if (type != nullptr && strcmp(type, BIN_KEYS[i]) == 0) index = i;
      }
      if (index < 0) return "Unknown bin type";
      if (bins[index].everyWeeks != 0) return "Each bin can only be listed once";
      const cJSON* every = cJSON_GetObjectItem(bin, "everyWeeks");
      if (!cJSON_IsNumber(every) || every->valueint < 1 || every->valueint > MAX_EVERY_WEEKS) {
        return "Bins go out every 1 to " + std::to_string(MAX_EVERY_WEEKS) + " weeks";
      }
      int32_t day = 0;
      if (!holidays::parseDay(cJSON_GetStringValue(cJSON_GetObjectItem(bin, "date")), day)) {
        return "Each bin needs a pickup date like 2027-01-07";
      }
      bins[index].everyWeeks = static_cast<uint8_t>(every->valueint);
      bins[index].firstDay = day;
    }
    memcpy(s.bins, bins, sizeof(bins));
  }

  if ((item = cJSON_GetObjectItem(json, "holidayRule")) != nullptr) {
    int index = -1;
    for (int i = 0; i < HOLIDAY_RULE_COUNT; ++i) {
      if (cJSON_IsString(item) && strcmp(item->valuestring, HOLIDAY_RULE_KEYS[i]) == 0) index = i;
    }
    if (index < 0) return "Unknown holiday rule";
    s.holidayRule = static_cast<HolidayRule>(index);
  }

  if ((item = cJSON_GetObjectItem(json, "theme")) != nullptr) {
    const int index = cJSON_IsString(item) ? themes::find(item->valuestring) : -1;
    if (index < 0) return "Unknown theme";
    memset(s.theme, 0, sizeof(s.theme));
    strncpy(s.theme, themes::key(index), sizeof(s.theme) - 1);
  }
  return "";
}

}  // namespace settings
