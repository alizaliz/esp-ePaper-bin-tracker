#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <memory>
#include <vector>

#include "theme.h"
#include "theme_pack.h"
#include "theme_packs.h"

// Every theme in the catalogue, with where its pack is: compiled in, or
// provided by the theme store after a download. Each is loaded the first
// time it's drawn and kept until its pack is forgotten.
namespace themes {
namespace {

struct Slot {
  const uint8_t* data = nullptr;
  size_t size = 0;
  std::unique_ptr<theme_pack::Loaded> loaded;
};

std::vector<Slot>& slots() {
  static std::vector<Slot> all = [] {
    std::vector<Slot> list(theme_catalog_count);
    for (size_t i = 0; i < theme_catalog_count; ++i) {
      if (const theme_pack_t* pack = theme_catalog[i].pack) {
        list[i].data = pack->data;
        list[i].size = pack->size;
      }
    }
    return list;
  }();
  return all;
}

const theme_pack::Loaded* load(size_t index) {
  Slot& slot = slots()[index];
  if (!slot.loaded && slot.data != nullptr) {
    std::string error;
    slot.loaded = theme_pack::load(slot.data, slot.size, error);
    if (!slot.loaded) printf("themes: can't load %s: %s\n", theme_catalog[index].key, error.c_str());
  }
  return slot.loaded.get();
}

}  // namespace

size_t count() { return theme_catalog_count; }

const char* key(size_t index) { return index < theme_catalog_count ? theme_catalog[index].key : ""; }

const char* name(size_t index) { return index < theme_catalog_count ? theme_catalog[index].name : ""; }

bool isBuiltIn(size_t index) { return index < theme_catalog_count && theme_catalog[index].builtIn; }

int find(const char* key) {
  for (size_t i = 0; i < theme_catalog_count; ++i) {
    if (strcmp(theme_catalog[i].key, key) == 0) return static_cast<int>(i);
  }
  return -1;
}

bool isAvailable(size_t index) { return index < theme_catalog_count && slots()[index].data != nullptr; }

void provide(size_t index, const uint8_t* data, size_t size) {
  if (index >= theme_catalog_count || theme_catalog[index].builtIn) return;
  Slot& slot = slots()[index];
  slot.loaded.reset();
  slot.data = data;
  slot.size = size;
}

void forget(size_t index) {
  if (index >= theme_catalog_count || theme_catalog[index].builtIn) return;
  Slot& slot = slots()[index];
  slot.loaded.reset();
  slot.data = nullptr;
  slot.size = 0;
}

const Theme& at(size_t index) {
  if (index < theme_catalog_count) {
    if (const theme_pack::Loaded* theme = load(index)) return theme->theme();
  }
  // The default is built in and checked by the preview and tests on every
  // build, so it should never fail; without it there's nothing to draw with.
  const theme_pack::Loaded* fallback = load(0);
  if (fallback == nullptr) abort();
  return fallback->theme();
}

const Theme& get(const char* key) {
  const int index = find(key);
  return at(index < 0 ? 0 : static_cast<size_t>(index));
}

}  // namespace themes
