#include "holidays.h"

#include <algorithm>
#include <cctype>
#include <cstdio>
#include <cstring>

#include "collection_types.h"
#include "esp_attr.h"
#include "esp_check.h"
#include "esp_log.h"
#include "https_client.h"
#include "storage.h"

namespace holidays {
namespace {

constexpr const char* TAG = "holidays";

// Flash key. Change it if Data's layout changes.
constexpr const char* KEY = "holidays_v1";

// Start asking for the next year this long before the list runs out.
constexpr int32_t REFRESH_DAYS_AHEAD = 45;

// A year of a country's holidays is a few kB of JSON.
constexpr size_t MAX_REPLY = 16 * 1024;

Data current = {};

// The day a refresh was last tried, so a failing one isn't retried on every
// wake. Kept across deep sleep.
RTC_DATA_ATTR int32_t last_attempt = 0;

void formatDay(int32_t day, char (&out)[11]) {
  const Date d = dateFromDays(day);
  snprintf(out, sizeof(out), "%04d-%02d-%02d", d.year, d.month, d.day);
}

bool validCode(const char* s, size_t min, size_t max) {
  const size_t n = strlen(s);
  if (n < min || n > max) return false;
  for (size_t i = 0; i < n; ++i) {
    if (!isupper(static_cast<unsigned char>(s[i])) && !isdigit(static_cast<unsigned char>(s[i])) && s[i] != '-') {
      return false;
    }
  }
  return true;
}

}  // namespace

void load() {
  Data saved;
  if (storage::load(KEY, &saved, sizeof(saved)) == ESP_OK && saved.count >= 0 && saved.count <= MAX_DAYS) {
    saved.country[sizeof(saved.country) - 1] = '\0';
    saved.region[sizeof(saved.region) - 1] = '\0';
    current = saved;
    ESP_LOGI(TAG, "%d holidays saved for %s %s", static_cast<int>(current.count), current.country, current.region);
  }
}

const Data& get() { return current; }

cJSON* toJson() {
  cJSON* json = cJSON_CreateObject();
  cJSON_AddStringToObject(json, "country", current.country);
  cJSON_AddStringToObject(json, "region", current.region);
  char text[11] = "";
  if (current.coveredUntil > 0) formatDay(current.coveredUntil, text);
  cJSON_AddStringToObject(json, "until", text);
  cJSON* days = cJSON_AddArrayToObject(json, "days");
  for (int i = 0; i < current.count; ++i) {
    formatDay(current.days[i], text);
    cJSON_AddItemToArray(days, cJSON_CreateString(text));
  }
  return json;
}

std::string setFromJson(const cJSON* json) {
  if (!cJSON_IsObject(json)) return "Holidays must be an object";
  Data updated = {};
  const char* country = cJSON_GetStringValue(cJSON_GetObjectItem(json, "country"));
  const char* region = cJSON_GetStringValue(cJSON_GetObjectItem(json, "region"));
  if (country == nullptr || !validCode(country, 2, 2)) return "Country must be a two-letter code";
  if (region == nullptr) region = "";
  if (region[0] != '\0' && !validCode(region, 4, sizeof(updated.region) - 1)) return "Region must be a code like NZ-AUK";
  strncpy(updated.country, country, sizeof(updated.country) - 1);
  strncpy(updated.region, region, sizeof(updated.region) - 1);
  if (!parseDay(cJSON_GetStringValue(cJSON_GetObjectItem(json, "until")), updated.coveredUntil)) {
    return "Holidays need the last day they cover";
  }
  const cJSON* days = cJSON_GetObjectItem(json, "days");
  if (!cJSON_IsArray(days)) return "Holidays need a list of days";
  if (cJSON_GetArraySize(days) > MAX_DAYS) return "Too many holidays";
  const cJSON* item = nullptr;
  cJSON_ArrayForEach(item, days) {
    int32_t day = 0;
    if (!parseDay(cJSON_GetStringValue(item), day)) return "Holidays must be dates like 2027-01-01";
    updated.days[updated.count++] = day;
  }
  std::sort(updated.days, updated.days + updated.count);
  updated.count = static_cast<int32_t>(std::unique(updated.days, updated.days + updated.count) - updated.days);
  if (storage::save(KEY, &updated, sizeof(updated)) != ESP_OK) return "Couldn't save the holidays";
  current = updated;
  last_attempt = 0;
  ESP_LOGI(TAG, "saved %d holidays", static_cast<int>(current.count));
  return "";
}

bool needsRefresh(int32_t today) {
  return current.country[0] != '\0' && today > current.coveredUntil - REFRESH_DAYS_AHEAD;
}

esp_err_t refresh(int32_t today) {
  if (!needsRefresh(today)) return ESP_OK;
  if (last_attempt == today) return ESP_ERR_INVALID_STATE;
  last_attempt = today;

  // The next year after the list ends, or this year if it ended long ago.
  const int year = std::max(dateFromDays(current.coveredUntil).year + 1, dateFromDays(today).year);
  char url[96];
  snprintf(url, sizeof(url), "https://date.nager.at/api/v3/PublicHolidays/%d/%s", year, current.country);
  std::string reply;
  const esp_err_t err = https::get(url, MAX_REPLY, [&](const char* data, size_t len) {
    reply.append(data, len);
    return true;
  });
  if (err != ESP_OK) {
    ESP_LOGW(TAG, "couldn't fetch %d's holidays: %s", year, esp_err_to_name(err));
    return err;
  }

  Data updated = current;
  // Make room: days already past are no use.
  const int32_t* keep = std::lower_bound(updated.days, updated.days + updated.count, today - 7);
  const int dropped = static_cast<int>(keep - updated.days);
  std::move(updated.days + dropped, updated.days + updated.count, updated.days);
  updated.count -= dropped;
  const int added = addFromNager(reply.c_str(), updated.region, updated);
  if (added < 0) {
    ESP_LOGW(TAG, "%d's holidays weren't a list", year);
    return ESP_ERR_INVALID_RESPONSE;
  }
  updated.coveredUntil = daysFromDate(Date{year, 12, 31});
  ESP_RETURN_ON_ERROR(storage::save(KEY, &updated, sizeof(updated)), TAG, "save");
  current = updated;
  printf("Added %d holidays for %d\n", added, year);
  return ESP_OK;
}

}  // namespace holidays
