#pragma once

#include <cstdint>
#include <string>

#include "cJSON.h"
#include "esp_err.h"
#include "holidays_parse.h"

// Public holidays, for moving pickups (src/bin_schedule.h). The config page
// fetches them during setup and sends them over; when they're about to run
// out, the board fetches the next year's from date.nager.at itself.
namespace holidays {

// Loads the saved list. Call once at boot, after storage::init().
void load();

const Data& get();

// {"country", "region", "until": "YYYY-MM-DD", "days": ["YYYY-MM-DD", ...]}
cJSON* toJson();

// Replaces the list with the config page's, in toJson()'s format, and saves
// it. Returns an error message, or "" on success.
std::string setFromJson(const cJSON* json);

// Whether the list is about to run out (or has) on `today`.
bool needsRefresh(int32_t today);

// Fetches the year after the list ends and adds it, dropping days already
// past. Needs Wi-Fi. Tries at most once a day.
esp_err_t refresh(int32_t today);

}  // namespace holidays
