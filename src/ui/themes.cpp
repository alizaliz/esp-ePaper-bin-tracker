#include <cstring>

#include "theme.h"

// Each theme lives in its own theme_<key>.cpp.
extern const Theme THEME_DOODLE;
extern const Theme THEME_CYBER;
extern const Theme THEME_FORMAL;
extern const Theme THEME_KAWAII;
extern const Theme THEME_MANGA;
extern const Theme THEME_ARCADE;

namespace themes {
namespace {

// Saved settings store the index, so only ever add to the end.
const Theme* const ALL[] = {&THEME_DOODLE, &THEME_CYBER, &THEME_FORMAL, &THEME_KAWAII, &THEME_MANGA, &THEME_ARCADE};
constexpr size_t COUNT = sizeof(ALL) / sizeof(ALL[0]);

}  // namespace

size_t count() { return COUNT; }

const Theme& at(size_t index) { return *ALL[index < COUNT ? index : 0]; }

int find(const char* key) {
  for (size_t i = 0; i < COUNT; ++i) {
    if (strcmp(ALL[i]->key, key) == 0) return static_cast<int>(i);
  }
  return -1;
}

}  // namespace themes
