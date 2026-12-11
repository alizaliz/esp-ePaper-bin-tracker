#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <memory>
#include <vector>

#include "theme.h"
#include "theme_pack.h"
#include "theme_packs.h"

// The themes built into the firmware, from the packs in components/
// theme_packs/. Each is loaded the first time it's drawn and kept.
namespace themes {
namespace {

std::vector<std::unique_ptr<theme_pack::Loaded>>& cache() {
  static std::vector<std::unique_ptr<theme_pack::Loaded>> loaded(theme_pack_count);
  return loaded;
}

theme_pack::Info info(size_t index) {
  theme_pack::Info info;
  if (index >= theme_pack_count ||
      !theme_pack::readInfo(theme_packs[index]->data, theme_packs[index]->size, info)) {
    return {"", ""};
  }
  return info;
}

const theme_pack::Loaded* load(size_t index) {
  auto& loaded = cache()[index];
  if (!loaded) {
    std::string error;
    loaded = theme_pack::load(theme_packs[index]->data, theme_packs[index]->size, error);
    if (!loaded) printf("themes: can't load built-in theme %u: %s\n", static_cast<unsigned>(index), error.c_str());
  }
  return loaded.get();
}

}  // namespace

size_t count() { return theme_pack_count; }

const char* key(size_t index) { return info(index).key; }

const char* name(size_t index) { return info(index).name; }

int find(const char* key) {
  for (size_t i = 0; i < theme_pack_count; ++i) {
    if (strcmp(info(i).key, key) == 0) return static_cast<int>(i);
  }
  return -1;
}

const Theme& at(size_t index) {
  if (index < theme_pack_count) {
    if (const theme_pack::Loaded* theme = load(index)) return theme->theme();
  }
  // The default is checked by the preview on every build, so it should never
  // fail; without it there's nothing to draw with.
  const theme_pack::Loaded* fallback = load(0);
  if (fallback == nullptr) abort();
  return fallback->theme();
}

const Theme& get(const char* key) {
  const int index = find(key);
  return at(index < 0 ? 0 : static_cast<size_t>(index));
}

}  // namespace themes
