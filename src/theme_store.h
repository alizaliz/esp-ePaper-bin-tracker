#pragma once

#include "esp_err.h"

// Downloaded themes. Only the default theme is built into the firmware; the
// others are downloaded from this firmware's GitHub release when chosen, and
// kept in the "themes" flash partition (partitions*.csv), one at a time.
//
// A download must match the size and SHA-256 in the firmware's theme
// catalogue (components/theme_packs/theme_catalog.c), so the board only ever
// draws the exact packs released with it. After a firmware update with
// changed packs, the stored one no longer matches and is downloaded again.
// Until a theme is here, the board draws the default.
namespace theme_store {

// Finds the store and hands its theme, if it checks out, to themes::. Boards
// set up before the store existed don't have it in their partition table
// (an update can't change that), so it's added at the same place, which is
// unused flash on those boards. Call once at boot.
esp_err_t init();

// Downloads the theme with this key unless it's built in or already here.
// Needs Wi-Fi. Replaces whatever theme was stored. Returns ESP_OK if the
// theme is ready to draw (or unknown, so there's nothing to fetch).
esp_err_t ensure(const char* key);

}  // namespace theme_store
