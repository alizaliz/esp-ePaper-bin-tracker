#pragma once

#include <cstddef>
#include <cstdint>
#include <memory>
#include <string>
#include <vector>

#include "theme.h"

// Theme packs: one file with a theme's art, lettering, wording and layout,
// built by tools/themes/build_pack.py. The format is in docs/theme-packs.md.
//
// A loaded theme points into the pack rather than copying it, so the pack's
// data must stay where it is (compiled in, or a flash partition mapped into
// memory) for as long as the theme is used. Only the small descriptors LVGL
// needs are kept in RAM, about 2KB a theme.
//
// Every offset and table is checked before use, so a damaged or hostile
// pack is refused rather than crashing the board. Plain C++ and LVGL, so the
// preview and tests can use it on a computer.
namespace theme_pack {

// A pack's key and name, read without checking the whole pack.
struct Info {
  const char* key = nullptr;
  const char* name = nullptr;
};

// Reads a pack's key and name. False if it isn't a pack this firmware reads.
bool readInfo(const uint8_t* data, size_t size, Info& info);

// A theme built from a pack.
class Loaded {
 public:
  ~Loaded();
  const Theme& theme() const { return theme_; }

  struct Font;  // a font's LVGL descriptors, defined in theme_pack.cpp

 private:
  friend std::unique_ptr<Loaded> load(const uint8_t*, size_t, std::string&);

  Theme theme_ = {};
  std::vector<lv_image_dsc_t> images_;
  std::vector<const lv_image_dsc_t*> ordinary_, tonight_, today_;
  std::vector<Theme::Element> screen_;
  std::vector<std::unique_ptr<Font>> fonts_;
};

// Checks a whole pack and builds its theme. On failure, returns nothing and
// says why in `error`.
std::unique_ptr<Loaded> load(const uint8_t* data, size_t size, std::string& error);

}  // namespace theme_pack
