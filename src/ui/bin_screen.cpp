#include "bin_screen.h"

#include <algorithm>
#include <cstdio>
#include <cstring>

namespace {

// The theme supplies the art, lettering and wording, and the screen as a
// list of parts (Theme::Element) drawn in order. Every theme so far uses the
// same list: a speech bubble with the pickup day and the bins going out, then
// the mascot "saying" it, with the midday forecast beside it and status
// icons between them.

const char* const DAYS[] = {"SUN", "MON", "TUE", "WED", "THU", "FRI", "SAT"};

lv_obj_t* addLabel(lv_obj_t* parent, const char* text, const lv_font_t* font, lv_color_t color) {
  lv_obj_t* label = lv_label_create(parent);
  lv_label_set_text(label, text);
  lv_obj_set_style_text_font(label, font, 0);
  lv_obj_set_style_text_color(label, color, 0);
  return label;
}

// Art is 1-bit with a transparent background, drawn in the given colour.
lv_obj_t* addImage(lv_obj_t* parent, const lv_image_dsc_t* src, int x, int y, lv_color_t color) {
  lv_obj_t* image = lv_image_create(parent);
  lv_image_set_src(image, src);
  lv_obj_set_pos(image, x, y);
  lv_obj_set_style_image_recolor(image, color, 0);
  lv_obj_set_style_image_recolor_opa(image, LV_OPA_COVER, 0);
  return image;
}

int widthOf(lv_obj_t* obj) {
  lv_obj_update_layout(obj);
  return lv_obj_get_width(obj);
}

// Height of capital letters above the baseline. Display fonts often leave a
// lot of room above the capitals, so rows are stacked by their ink rather
// than their line boxes. The theme gives it as a share of the ascent, or
// it's measured from "H" ("8" in digit-only fonts).
int capHeight(const lv_font_t* font, const Theme& theme) {
  const int ascent = font->line_height - font->base_line;
  if (theme.capHeightPercent > 0) return ascent * theme.capHeightPercent / 100;
  lv_font_glyph_dsc_t glyph;
  if (lv_font_get_glyph_dsc(font, &glyph, 'H', 0) || lv_font_get_glyph_dsc(font, &glyph, '8', 0)) {
    return glyph.box_h + glyph.ofs_y;
  }
  return ascent * 3 / 4;
}

// Puts a patch of paper behind a label, so it reads over lines and art.
void addPatch(lv_obj_t* label, const Theme& theme, int padding, int radius) {
  lv_obj_set_style_bg_color(label, theme.paper(), 0);
  lv_obj_set_style_bg_opa(label, LV_OPA_COVER, 0);
  lv_obj_set_style_pad_hor(label, padding, 0);
  lv_obj_set_style_radius(label, radius, 0);
}

// The small line above the day, or on the bubble's border if the theme says.
lv_obj_t* addIntro(lv_obj_t* screen, const char* text, const Theme& theme, lv_color_t color) {
  lv_obj_t* label = addLabel(screen, text, theme.smallFont, color);
  if (theme.introOnBorder) addPatch(label, theme, 4, 0);
  return label;
}

// Places a line of text centred on centre_x with the top of its capitals at
// cap_top. Returns the y just below the baseline.
int placeText(lv_obj_t* label, const Theme& theme, int centre_x, int cap_top) {
  const lv_font_t* font = lv_obj_get_style_text_font(label, LV_PART_MAIN);
  const int ascent = font->line_height - font->base_line;
  const int cap = capHeight(font, theme);
  lv_obj_set_pos(label, centre_x - widthOf(label) / 2, cap_top - (ascent - cap));
  return cap_top + cap;
}

// A well-mixed number for a day, so picks look random but the same day always
// gets the same face and redraws agree.
uint32_t scramble(int day) {
  uint32_t h = static_cast<uint32_t>(day) * 2654435761u;
  return h ^ (h >> 15);
}

// An ordinary day's face, never the same as the day before. Each day steps on
// from the previous one by a scrambled amount, replayed from day 0 (about
// 20,000 steps, well under a millisecond).
const lv_image_dsc_t* ordinaryFace(const Theme& theme, int day) {
  const int count = static_cast<int>(theme.ordinaryCount);
  if (count < 2) return theme.ordinary[0];
  int pick = 0;
  for (int d = 1; d <= day; ++d) {
    pick = (pick + 1 + static_cast<int>(scramble(d) % (count - 1))) % count;
  }
  return theme.ordinary[pick];
}

const lv_image_dsc_t* mascotFace(const BinScreenData& data, const Theme& theme) {
  if (!data.wifiConnected || data.isStale) return theme.worried;
  if (data.batteryLow) return theme.sleepy;
  if (data.isTonight) return theme.tonight[scramble(data.dayNumber) % theme.tonightCount];
  if (data.isToday) return theme.today[scramble(data.dayNumber) % theme.todayCount];
  return ordinaryFace(theme, data.dayNumber);
}

const lv_image_dsc_t* weatherIcon(const Theme& theme, Sky sky) {
  if (sky == Sky::Unknown) return nullptr;
  const int index = static_cast<int>(sky) - static_cast<int>(Sky::Clear);
  return index >= 0 && index < 8 ? theme.weather[index] : nullptr;
}

using Element = Theme::Element;

const lv_font_t* fontFor(const Theme& theme, Element::FontSlot slot) {
  switch (slot) {
    case Element::DayFont: return theme.dayFont;
    case Element::LoudFont: return theme.loudFont;
    case Element::TemperatureFont: return theme.temperatureFont;
    default: return theme.smallFont;
  }
}

// Places a line of text with the top of its capitals at cap_top, its left
// edge, centre or right edge at x.
int placeAligned(lv_obj_t* label, const Theme& theme, Element::Align align, int x, int cap_top) {
  if (align == Element::Centre) return placeText(label, theme, x, cap_top);
  const int width = widthOf(label);
  return placeText(label, theme, align == Element::Left ? x + width / 2 : x - width + width / 2, cap_top);
}

// The first part of a kind, for the charge screen, which reuses the main
// screen's positions. Every pack has a panel, heading, mascot and weather.
const Element& first(const Theme& theme, Element::Kind kind) {
  for (size_t i = 0; i < theme.screenCount; ++i) {
    if (theme.screen[i].kind == kind) return theme.screen[i];
  }
  return theme.screen[0];  // not reached: theme_pack checks
}

// Middle of the weather icon, where the indoor temperature goes without one.
int weatherCentre(const Theme& theme, const Element& at) { return at.x + theme.weather[0]->header.w / 2; }

uint16_t statesOf(const BinScreenData& data) {
  uint16_t states = 0;
  if (data.isTonight) states |= Element::Tonight;
  if (data.isToday) states |= Element::Today;
  if (data.isTonight || data.isToday) states |= Element::Loud;
  if (data.isStale) states |= Element::Stale;
  if (!data.wifiConnected) states |= Element::Offline;
  if (data.batteryLow) states |= Element::LowBattery;
  if (data.sky != Sky::Unknown) states |= Element::Forecast;
  if (data.isStale || !data.wifiConnected || data.batteryLow) states |= Element::Problem;
  return states;
}

// The intro and day, or the loud word. Returns the y just below the last
// baseline, where the bins go.
int addHeading(lv_obj_t* screen, const BinScreenData& data, const Theme& theme, const Element& at, lv_color_t ink) {
  const Theme::Spacing& space = theme.spacing;
  if (data.isTonight || data.isToday) {
    lv_obj_t* word = addLabel(screen, data.isTonight ? theme.tonightWord : theme.todayWord, theme.loudFont, ink);
    return placeText(word, theme, at.x, at.y + space.loudTop) + space.loudGap;
  }
  char day[12];
  snprintf(day, sizeof(day), "%s %d", DAYS[dayOfWeek(data.pickup)], data.pickup.day);
  lv_obj_t* intro = addIntro(screen, data.isStale ? theme.lastKnown : theme.binsOut, theme, ink);
  const int below = placeText(intro, theme, at.x, at.y + space.introTop);
  return placeText(addLabel(screen, day, theme.dayFont, ink), theme, at.x, below + space.introGap) + space.dayGap;
}

// The bins going out, in a centred row, and their names if the theme says.
void addBins(lv_obj_t* screen, const BinScreenData& data, const Theme& theme, const Element& at, int y,
             lv_color_t ink) {
  int which[BIN_TYPE_COUNT];
  int count = 0;
  if (data.rubbish) which[count++] = 0;
  if (data.recycling) which[count++] = 1;
  if (data.foodScraps) which[count++] = 2;
  if (data.garden) which[count++] = 3;
  for (int i = 0; i < count; ++i) {
    const lv_image_dsc_t* bin = theme.bins[which[i]];
    const int cx = at.x + (2 * i - (count - 1)) * at.stepX / 2;
    const int cy = y + (2 * i - (count - 1)) * at.stepY / 2;
    addImage(screen, bin, cx - bin->header.w / 2, cy, ink);
    if (at.labels) {
      lv_obj_t* label = addLabel(screen, theme.binLabels[which[i]], fontFor(theme, at.font), ink);
      placeText(label, theme, cx, cy + bin->header.h + at.dy);
    }
  }
}

// Status icons, only when something needs attention, each one step on from
// the last. Returns how many were drawn.
int statusCount(const BinScreenData& data) {
  return !data.wifiConnected + data.batteryLow + data.isStale;
}

void addStatus(lv_obj_t* screen, const BinScreenData& data, const Theme& theme, const Element& at) {
  int count = 0;
  auto add = [&](const lv_image_dsc_t* icon) {
    addImage(screen, icon, at.x + count * at.stepX, at.y + count * at.stepY, theme.ink());
    ++count;
  };
  if (!data.wifiConnected) add(theme.offline);
  if (data.batteryLow) add(theme.battery);
  if (data.isStale) add(theme.stale);
}

// The midday forecast: an icon with the temperature written small over it.
// Without a forecast, the indoor temperature, large.
void addWeather(lv_obj_t* screen, const BinScreenData& data, const Theme& theme, const Element& at) {
  char temperature[12];
  if (data.hasTemperature) {
    snprintf(temperature, sizeof(temperature), "%d\xC2\xB0", std::clamp(data.temperatureC, -9, 99));
  } else {
    snprintf(temperature, sizeof(temperature), "--\xC2\xB0");
  }

  const lv_image_dsc_t* icon = weatherIcon(theme, data.sky);
  if (icon == nullptr) {
    const int centre = weatherCentre(theme, at);
    const int below =
        placeText(addLabel(screen, temperature, theme.dayFont, theme.ink()), theme, centre, at.y + 12);
    if (data.hasTemperature) {
      placeText(addLabel(screen, theme.inside, theme.smallFont, theme.ink()), theme, centre, below + 10);
    }
    return;
  }

  addImage(screen, icon, at.x, at.y, theme.ink());
  lv_obj_t* label = addLabel(screen, temperature, theme.temperatureFont, theme.ink());
  addPatch(label, theme, 3, 6);
  // Usually offset left of the icon so most of it stays visible, unless a
  // third status icon sits there.
  lv_obj_set_pos(label, at.x + (statusCount(data) >= 3 ? at.crowdedX : at.dx), at.y + at.dy);
}

lv_obj_t* createBlankScreen(const Theme& theme) {
  lv_obj_t* screen = lv_obj_create(nullptr);
  lv_obj_set_style_bg_color(screen, theme.paper(), 0);
  lv_obj_set_style_bg_opa(screen, LV_OPA_COVER, 0);
  lv_obj_set_style_text_color(screen, theme.ink(), 0);
  lv_obj_set_scrollable(screen, false);
  return screen;
}

}  // namespace

lv_obj_t* createChargeScreen(const Theme& theme) {
  // The main screen's panel, heading, mascot and weather positions.
  lv_obj_t* screen = createBlankScreen(theme);
  const lv_color_t ink = theme.ink();
  const Element& panel = first(theme, Element::Panel);
  const Element& heading = first(theme, Element::Heading);
  const Element& mascot = first(theme, Element::Mascot);
  const Element& weather = first(theme, Element::Weather);
  addImage(screen, theme.bubble, panel.x, panel.y, ink);
  const Theme::Spacing& space = theme.spacing;
  const int below =
      placeText(addIntro(screen, theme.batteryFlat, theme, ink), theme, heading.x, heading.y + space.introTop);
  const int bottom =
      placeText(addLabel(screen, theme.charge, theme.dayFont, ink), theme, heading.x, below + space.introGap);
  addImage(screen, theme.battery, heading.x - theme.battery->header.w / 2, bottom + 9, ink);
  addImage(screen, theme.sleepy, mascot.x, mascot.y, ink);
  // Where the weather usually goes.
  const int centre = weatherCentre(theme, weather);
  const int next = placeText(addLabel(screen, theme.plugIn, theme.smallFont, ink), theme, centre, weather.y + 14);
  placeText(addLabel(screen, theme.usbC, theme.smallFont, ink), theme, centre, next + 10);
  return screen;
}

lv_obj_t* createSetupScreen(const char* url) {
  // Just the QR code, as big as the screen allows. Always black on white,
  // whatever the theme, since not every phone reads a light-on-dark code.
  // lv_qrcode draws whole pixels per module and centres the code, so the
  // settings page's address (33 modules) gets 6px modules: 198px, with the
  // white screen edge as the quiet zone.
  lv_obj_t* screen = lv_obj_create(nullptr);
  lv_obj_set_style_bg_color(screen, lv_color_white(), 0);
  lv_obj_set_style_bg_opa(screen, LV_OPA_COVER, 0);
  lv_obj_set_scrollable(screen, false);
  lv_obj_t* code = lv_qrcode_create(screen);
  lv_qrcode_set_size(code, 200);
  lv_qrcode_set_dark_color(code, lv_color_black());
  lv_qrcode_set_light_color(code, lv_color_white());
  lv_qrcode_update(code, url, strlen(url));
  lv_obj_set_pos(code, 0, 0);
  return screen;
}

lv_obj_t* createBinScreen(const BinScreenData& data, const Theme& theme) {
  lv_obj_t* screen = createBlankScreen(theme);
  const uint16_t states = statesOf(data);
  const bool loud = data.isTonight || data.isToday;
  int below_heading = 0;
  for (size_t i = 0; i < theme.screenCount; ++i) {
    const Element& at = theme.screen[i];
    if ((states & at.when) != at.when || (states & at.unless) != 0) continue;
    // Text and bins on the loud panel are cut out of its fill.
    const lv_color_t ink = at.cutOut && loud ? theme.paper() : theme.ink();
    switch (at.kind) {
      case Element::Panel:
        addImage(screen, loud ? theme.bubbleLoud : theme.bubble, at.x, at.y, theme.ink());
        break;
      case Element::Heading:
        below_heading = addHeading(screen, data, theme, at, ink);
        break;
      case Element::Bins:
        addBins(screen, data, theme, at, at.belowHeading ? below_heading + at.y : at.y, ink);
        break;
      case Element::Mascot:
        addImage(screen, mascotFace(data, theme), at.x, at.y, theme.ink());
        break;
      case Element::Status:
        addStatus(screen, data, theme, at);
        break;
      case Element::Weather:
        addWeather(screen, data, theme, at);
        break;
      case Element::Sky: {
        const lv_image_dsc_t* icon = weatherIcon(theme, data.sky);
        if (icon == nullptr) break;
        const char* words = theme.skyWords[static_cast<int>(data.sky) - static_cast<int>(Sky::Clear)];
        placeAligned(addLabel(screen, words, fontFor(theme, at.font), ink), theme, at.align, at.x, at.y);
        break;
      }
      case Element::Text:
        placeAligned(addLabel(screen, at.text, fontFor(theme, at.font), ink), theme, at.align, at.x, at.y);
        break;
      case Element::Art:
        addImage(screen, at.image, at.x, at.y, ink);
        break;
    }
  }
  return screen;
}
