#pragma once

#include <cstddef>

#include "lvgl.h"

// A theme is the art, lettering, wording and layout the screen is drawn
// with. Every theme fills the same slots, so bin_screen.cpp can draw any of
// them. Themes come from theme packs (src/ui/theme_pack.h), which point into
// the pack's data rather than copying it. The table of what each theme needs
// is in docs/themes.md.
struct Theme {
  const char* key;   // saved in settings and sent to the config page, e.g. "cyber"
  const char* name;  // shown on the config page

  // Dark themes draw light ink on a black screen. Images are recoloured to
  // the ink, so the same 1-bit art works either way round.
  bool dark;

  // Lettering. Each font only needs the characters listed.
  const lv_font_t* dayFont;          // "THU 8", and the indoor temperature: A-Z 0-9 space - °
  const lv_font_t* loudFont;         // tonight/today words: A-Z space
  const lv_font_t* temperatureFont;  // over the weather icon: 0-9 - °
  const lv_font_t* smallFont;        // everything else: letters, digits, !'.,:-° and space
  // Lines are stacked by the height of their capitals: this share of each
  // font's ascent, or 0 to measure the capital H.
  int capHeightPercent;

  // Spacing down the speech bubble, in pixels from the top of the image. An
  // ordinary day has a small intro line, the day, then the bins; tonight and
  // today have one loud word, then the bins. Gaps run from one line's
  // baseline to the top of the next line's capitals.
  struct Spacing {
    int introTop;  // top of the intro's capitals
    int introGap;  // intro to day
    int dayGap;    // day to the bins
    int loudTop;   // top of the loud word's capitals
    int loudGap;   // loud word to the bins
  } spacing;
  // Sets the intro on a patch of paper, so it can sit on the bubble's border
  // like a title.
  bool introOnBorder;

  // Where things go on the 200x200 screen. A pack can move them; these are
  // the defaults (the same as in tools/themes/build_pack.py).
  struct Layout {
    int bubbleX = 8, bubbleY = 4;
    int bubbleCentreX = 92;  // middle of the bubble's body, from its left edge
    int binStep = 42;        // between the bin icons' centres
    int mascotX = 8, mascotY = 112;
    int weatherX = 112, weatherY = 116;
    int statusX = 90, statusY = 116, statusStep = 25;  // stacked status icons
    // The forecast temperature, from the weather icon's top left. crowdedX is
    // used when a third status icon sits where the label usually starts.
    int temperatureX = -8, temperatureCrowdedX = 3, temperatureY = 46;
  } layout;

  // Art. Sizes are fixed by the layout.
  const lv_image_dsc_t* bubble;      // 184x108, around the pickup day; tail towards the mascot
  const lv_image_dsc_t* bubbleLoud;  // 184x108, filled with ink, for tonight and today
  const lv_image_dsc_t* bins[3];     // 34x34: rubbish, recycling, food scraps
  const lv_image_dsc_t* weather[8];  // 84x70, in Sky order from Clear to Thunder

  // The mascot, 84x84. Ordinary days pick from `ordinary`, never the same two
  // days running; bin night and collection day pick from their own sets.
  const lv_image_dsc_t* const* ordinary;
  size_t ordinaryCount;
  const lv_image_dsc_t* const* tonight;
  size_t tonightCount;
  const lv_image_dsc_t* const* today;
  size_t todayCount;
  const lv_image_dsc_t* worried;  // offline or out of date
  const lv_image_dsc_t* sleepy;   // low battery, and the charge screen

  // Status icons, 22x22.
  const lv_image_dsc_t* offline;
  const lv_image_dsc_t* battery;
  const lv_image_dsc_t* stale;

  // Wording, so a theme can speak in its own voice. Must fit its font.
  const char* binsOut;      // above the pickup day
  const char* lastKnown;    // above the pickup day when it may be out of date
  const char* tonightWord;  // loudFont
  const char* todayWord;    // loudFont
  const char* inside;       // below the indoor temperature
  const char* batteryFlat;  // charge screen, smallFont
  const char* charge;       // charge screen, dayFont
  const char* plugIn;       // charge screen, smallFont
  const char* usbC;         // charge screen, smallFont

  lv_color_t ink() const { return dark ? lv_color_white() : lv_color_black(); }
  lv_color_t paper() const { return dark ? lv_color_black() : lv_color_white(); }
};

namespace themes {

// Every theme this firmware knows (components/theme_packs/theme_catalog.c):
// the built-in ones, and ones it downloads (src/theme_store.h). Index 0 is
// the default, which is always built in.
size_t count();

// A theme's key and name, which are known without its pack.
const char* key(size_t index);
const char* name(size_t index);
bool isBuiltIn(size_t index);

// Index of the theme with this key, or -1.
int find(const char* key);

// Whether the theme's pack is here: built in, or downloaded and provided.
bool isAvailable(size_t index);

// Hands over a downloaded pack, which must already be checked against the
// catalogue's size and hash and stay where it is until forget(). Replaces
// any pack provided for that theme before.
void provide(size_t index, const uint8_t* data, size_t size);

// Drops a downloaded pack, before its flash is erased.
void forget(size_t index);

// A theme, loaded the first time it's asked for. Falls back to the default
// if the index is out of range, its pack isn't here, or it can't be read.
const Theme& at(size_t index);

// The theme with this key, or the default.
const Theme& get(const char* key);

}  // namespace themes
