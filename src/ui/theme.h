#pragma once

#include <cstddef>
#include <cstdint>

#include "../collection_types.h"
#include "lvgl.h"

// A theme is the art, lettering, wording and layout the screen is drawn
// with. Every theme fills the same slots, so bin_screen.cpp can draw any of
// them. Themes come from theme packs (src/ui/theme_pack.h), which point into
// the pack's data rather than copying it. The table of what each theme needs
// is in docs/themes.md.
struct Theme {
  const char* key;   // saved in settings and sent to the config page, e.g. "kawaii"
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

  // The main screen, as a list of parts drawn in order, later ones on top.
  // Each part can be limited to some states (`when`). Positions are in
  // pixels on the 200x200 screen. The default list, which every theme used
  // before themes could set their own, is in tools/themes/build_pack.py.
  struct Element {
    enum Kind : uint8_t {
      Panel,    // the speech panel (bubble or bubbleLoud) with its top left at x, y
      Heading,  // intro and day, or the loud word: centred on x, spaced from y (Spacing)
      Bins,     // the bins going out, centred on x; at y, or below the heading
      Mascot,   // the day's face, top left at x, y
      Status,   // status icons that apply, from x, y, each one step on
      Weather,  // forecast icon at x, y, its temperature at dx, dy from it
      Sky,      // the forecast in words (skyWords)
      Text,     // a fixed phrase
      Art,      // a fixed image, top left at x, y
    };
    // States, for `when` and `unless`.
    enum State : uint16_t {
      Tonight = 1 << 0,     // bin night
      Today = 1 << 1,       // collection day
      Loud = 1 << 2,        // tonight or today
      Stale = 1 << 3,       // the schedule may be out of date
      Offline = 1 << 4,     // this refresh didn't get online
      LowBattery = 1 << 5,
      Forecast = 1 << 6,    // there's a forecast (otherwise the indoor temperature)
      Problem = 1 << 7,     // offline, low battery or stale: a status icon shows
    };
    // Text alignment for Sky and Text, and the bin labels: x is the left
    // edge, the centre or the right edge; the top of the capitals is at y.
    enum Align : uint8_t { Left, Centre, Right };
    enum FontSlot : uint8_t { DayFont, LoudFont, TemperatureFont, SmallFont };

    Kind kind;
    uint16_t when;    // drawn only if all these states hold
    uint16_t unless;  // and none of these
    int16_t x, y;
    // Bins: between icons' centres. Status: from one icon to the next.
    int16_t stepX, stepY;
    // Weather: the temperature, from the icon's top left; crowdedX is used
    // instead of dx when three status icons are showing. Bins: the label's
    // capitals start dy below the icons.
    int16_t dx, dy, crowdedX;
    bool belowHeading;  // Bins: y is from the heading's last baseline
    bool labels;        // Bins: name each bin below it (binLabels)
    bool cutOut;        // Heading, Bins: in the paper colour on loud days, cut out of the loud panel
    Align align;
    FontSlot font;
    const char* text;             // Text
    const lv_image_dsc_t* image;  // Art
  };
  const Element* screen;
  size_t screenCount;

  // Art. Sizes are the theme's own (the defaults are in docs/themes.md),
  // but each group's images share one size.
  const lv_image_dsc_t* bubble;      // around the pickup day; tail towards the mascot
  const lv_image_dsc_t* bubbleLoud;  // filled with ink, for tonight and today
  const lv_image_dsc_t* bins[BIN_TYPE_COUNT];  // in BinType order: rubbish, recycling, food scraps, garden
  const lv_image_dsc_t* weather[8];  // in Sky order from Clear to Thunder

  // The mascot. Ordinary days pick from `ordinary`, never the same two
  // days running; bin night and collection day pick from their own sets.
  const lv_image_dsc_t* const* ordinary;
  size_t ordinaryCount;
  const lv_image_dsc_t* const* tonight;
  size_t tonightCount;
  const lv_image_dsc_t* const* today;
  size_t todayCount;
  const lv_image_dsc_t* worried;  // offline or out of date
  const lv_image_dsc_t* sleepy;   // low battery, and the charge screen

  // Status icons.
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
  // Optional words, needed only by a theme whose screen shows them: the
  // bins' names (in bins order) and the forecast (in weather order).
  const char* binLabels[BIN_TYPE_COUNT];
  const char* skyWords[8];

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
