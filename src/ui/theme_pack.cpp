#include "theme_pack.h"

#include <cstring>

namespace theme_pack {
namespace {

constexpr uint8_t MAGIC[4] = {'B', 'T', 'H', 'M'};
constexpr uint16_t FORMAT = 1;
constexpr uint32_t HEADER_SIZE = 16;
constexpr uint32_t ENTRY_SIZE = 16;
constexpr uint32_t FONT_HEADER_SIZE = 40;
constexpr uint32_t CMAP_SIZE = 20;
constexpr uint32_t IMAGE_HEADER_SIZE = 8;
constexpr uint32_t PALETTE_SIZE = 8;  // I1: two ARGB8888 colours
constexpr int MAX_IMAGE_SIDE = 400;

enum Type : uint8_t { STR = 1, INT = 2, IMAGE = 3, FONT = 4 };
enum KernType : uint8_t { KERN_NONE = 0, KERN_PAIRS = 1, KERN_CLASSES = 2 };

// The pack is little-endian, like the ESP32-C6 and the computers the
// preview runs on, but fields are read byte by byte so alignment never
// matters.
uint16_t u16(const uint8_t* p) { return static_cast<uint16_t>(p[0] | p[1] << 8); }
uint32_t u32(const uint8_t* p) {
  return p[0] | p[1] << 8 | p[2] << 16 | static_cast<uint32_t>(p[3]) << 24;
}

uint32_t crc32(const uint8_t* data, size_t size) {
  uint32_t crc = 0xFFFFFFFF;
  for (size_t i = 0; i < size; ++i) {
    crc ^= data[i];
    for (int bit = 0; bit < 8; ++bit) crc = (crc >> 1) ^ (0xEDB88320 & (0 - (crc & 1)));
  }
  return ~crc;
}

struct Entry {
  const char* name;
  uint8_t type;
  uint32_t offset;
  uint32_t size;
};

// A pack's table of entries, checked so that every name and every entry's
// data lies inside the pack.
class Reader {
 public:
  bool open(const uint8_t* data, size_t size, bool check_crc, std::string& error) {
    if (size < HEADER_SIZE) return fail(error, "too short");
    if (reinterpret_cast<uintptr_t>(data) % 4 != 0) return fail(error, "not 4-byte aligned");
    if (memcmp(data, MAGIC, 4) != 0) return fail(error, "not a theme pack");
    if (u16(data + 4) != FORMAT) return fail(error, "made for a different firmware (format " + std::to_string(u16(data + 4)) + ")");
    const uint32_t count = u16(data + 6);
    size_ = u32(data + 8);
    if (size_ < HEADER_SIZE || size_ > size) return fail(error, "cut short");
    if (count > (size_ - HEADER_SIZE) / ENTRY_SIZE) return fail(error, "entry table runs past the end");
    if (check_crc && crc32(data + HEADER_SIZE, size_ - HEADER_SIZE) != u32(data + 12)) {
      return fail(error, "damaged (checksum doesn't match)");
    }
    data_ = data;
    entries_.clear();
    entries_.reserve(count);
    for (uint32_t i = 0; i < count; ++i) {
      const uint8_t* e = data + HEADER_SIZE + i * ENTRY_SIZE;
      const uint32_t name = u32(e);
      Entry entry = {nullptr, e[4], u32(e + 8), u32(e + 12)};
      if (name >= size_ || memchr(data + name, '\0', size_ - name) == nullptr) return fail(error, "bad entry name");
      entry.name = reinterpret_cast<const char*>(data + name);
      if (!inside(entry.offset, entry.size)) return fail(error, std::string(entry.name) + " runs past the end");
      if (entry.type != STR && entry.offset % 4 != 0) return fail(error, std::string(entry.name) + " isn't aligned");
      entries_.push_back(entry);
    }
    return true;
  }

  const Entry* find(const char* name, uint8_t type) const {
    for (const Entry& e : entries_) {
      if (e.type == type && strcmp(e.name, name) == 0) return &e;
    }
    return nullptr;
  }

  // A NUL-terminated string entry, or nullptr.
  const char* text(const char* name) const {
    const Entry* e = find(name, STR);
    if (e == nullptr || e->size == 0 || data_[e->offset + e->size - 1] != '\0') return nullptr;
    return reinterpret_cast<const char*>(data_ + e->offset);
  }

  int number(const char* name, int fallback) const {
    const Entry* e = find(name, INT);
    if (e == nullptr || e->size != 4) return fallback;
    return static_cast<int32_t>(u32(data_ + e->offset));
  }

  bool inside(uint32_t offset, uint64_t length) const { return offset <= size_ && length <= size_ - offset; }

  const uint8_t* data() const { return data_; }
  const std::vector<Entry>& entries() const { return entries_; }

  static bool fail(std::string& error, const std::string& why) {
    error = why;
    return false;
  }

 private:
  const uint8_t* data_ = nullptr;
  uint32_t size_ = 0;
  std::vector<Entry> entries_;
};

// Whether [offset, offset + length) lies inside the entry, with the given
// alignment.
bool within(const Entry& e, uint32_t offset, uint64_t length, uint32_t align = 1) {
  return offset >= e.offset && offset % align == 0 && offset - e.offset <= e.size &&
         length <= e.size - (offset - e.offset);
}

bool readImage(const Reader& pack, const Entry& e, lv_image_dsc_t& out, std::string& error) {
  if (e.size < IMAGE_HEADER_SIZE + PALETTE_SIZE) return Reader::fail(error, std::string(e.name) + " is too short");
  const uint8_t* h = pack.data() + e.offset;
  const uint32_t w = u16(h), height = u16(h + 2), cf = h[4], stride = u16(h + 6);
  if (cf != LV_COLOR_FORMAT_I1) return Reader::fail(error, std::string(e.name) + " has an unknown colour format");
  if (w == 0 || height == 0 || w > MAX_IMAGE_SIDE || height > MAX_IMAGE_SIDE || stride < (w + 7) / 8) {
    return Reader::fail(error, std::string(e.name) + " has a bad size");
  }
  const uint32_t data_size = PALETTE_SIZE + stride * height;
  if (e.size != IMAGE_HEADER_SIZE + data_size) return Reader::fail(error, std::string(e.name) + " is the wrong length");
  out = {};
  out.header.magic = LV_IMAGE_HEADER_MAGIC;
  out.header.cf = LV_COLOR_FORMAT_I1;
  out.header.w = w;
  out.header.h = height;
  out.header.stride = stride;
  out.data_size = data_size;
  out.data = h + IMAGE_HEADER_SIZE;
  return true;
}


const char* const BIN_NAMES[BIN_TYPE_COUNT] = {"rubbish", "recycling", "food", "garden"};
const char* const SKY_NAMES[] = {"clear", "partly_cloudy", "cloudy", "fog", "drizzle", "rain", "snow", "thunder"};
constexpr int MAX_ELEMENTS = 64;
constexpr int MAX_COORDINATE = 400;  // well off the 200x200 screen either way

// Looks a name up in a list, giving its index or -1.
template <size_t N>
int indexOf(const char* const (&names)[N], const char* name) {
  for (size_t i = 0; i < N; ++i) {
    if (name != nullptr && strcmp(names[i], name) == 0) return static_cast<int>(i);
  }
  return -1;
}

const char* const KINDS[] = {"panel", "heading", "bins", "mascot", "status", "weather", "sky", "text", "art"};
const char* const STATES[] = {"tonight", "today", "loud", "stale", "offline", "lowBattery", "forecast", "problem"};
const char* const ALIGNS[] = {"left", "centre", "right"};
const char* const FONT_SLOTS[] = {"day", "loud", "temperature", "small"};

// A comma-separated list of states, such as "loud,forecast", as bits.
bool readStates(const char* list, uint16_t& bits) {
  bits = 0;
  if (list == nullptr) return true;
  std::string name;
  for (const char* c = list;; ++c) {
    if (*c == ',' || *c == '\0') {
      const int state = indexOf(STATES, name.c_str());
      if (state < 0) return false;
      bits |= 1 << state;
      name.clear();
      if (*c == '\0') return true;
    } else {
      name += *c;
    }
  }
}

// The screen's parts, screen.0 to screen.<count - 1>, each checked so the
// screen code can draw it without further checks.
template <typename ImageFn>
bool readScreen(const Reader& pack, std::vector<Theme::Element>& screen, const Theme& t, ImageFn& image,
                std::string& error) {
  using Element = Theme::Element;
  const int count = pack.number("screen.count", 0);
  if (count < 1 || count > MAX_ELEMENTS) return Reader::fail(error, "bad screen.count");
  screen.assign(count, Element{});
  bool has[9] = {};
  for (int i = 0; i < count; ++i) {
    Element& e = screen[i];
    const std::string at = "screen." + std::to_string(i) + ".";
    auto fail = [&](const char* why) { return Reader::fail(error, at + why); };
    auto number = [&](const char* name, int fallback, int limit, int& out) {
      out = pack.number((at + name).c_str(), fallback);
      return out >= -limit && out <= limit;
    };
    const int kind = indexOf(KINDS, pack.text((at + "draw").c_str()));
    if (kind < 0) return fail("draw: unknown part");
    e.kind = static_cast<Element::Kind>(kind);
    has[kind] = true;
    int x, y, step_x, step_y, dx, dy, crowded_x, below, labels, cut_out;
    if (!number("x", 0, MAX_COORDINATE, x) || !number("y", 0, MAX_COORDINATE, y) ||
        !number("stepX", 0, MAX_COORDINATE, step_x) || !number("stepY", 0, MAX_COORDINATE, step_y) ||
        !number("dx", 0, MAX_COORDINATE, dx) || !number("dy", 0, MAX_COORDINATE, dy) ||
        !number("crowdedX", 0, MAX_COORDINATE, crowded_x) || !number("belowHeading", 0, 1, below) ||
        !number("labels", 0, 1, labels) || !number("cutOut", 0, 1, cut_out)) {
      return fail("a position is out of range");
    }
    e.x = x, e.y = y, e.stepX = step_x, e.stepY = step_y, e.dx = dx, e.dy = dy, e.crowdedX = crowded_x;
    e.belowHeading = below, e.labels = labels, e.cutOut = cut_out;
    if (!readStates(pack.text((at + "when").c_str()), e.when) ||
        !readStates(pack.text((at + "unless").c_str()), e.unless)) {
      return fail("unknown state");
    }
    const char* align = pack.text((at + "align").c_str());
    const char* font = pack.text((at + "font").c_str());
    const int a = align == nullptr ? Element::Centre : indexOf(ALIGNS, align);
    const int f = font == nullptr ? Element::SmallFont : indexOf(FONT_SLOTS, font);
    if (a < 0) return fail("align: unknown");
    if (f < 0) return fail("font: unknown");
    e.align = static_cast<Element::Align>(a);
    e.font = static_cast<Element::FontSlot>(f);

    // What each part needs from the rest of the pack.
    if (e.kind == Element::Text) {
      const char* phrase = pack.text((at + "text").c_str());
      e.text = phrase == nullptr ? nullptr : pack.text((std::string("text.") + phrase).c_str());
      if (e.text == nullptr) return fail("text: no such phrase");
    } else if (e.kind == Element::Art) {
      const char* name = pack.text((at + "image").c_str());
      if (name == nullptr) return fail("image: missing");
      e.image = image(std::string("img.art.") + name);
      if (e.image == nullptr) return false;
    } else if (e.kind == Element::Bins && e.labels) {
      for (const char* label : t.binLabels) {
        if (label == nullptr) return fail("labels: needs every bin's label (text.bins.*)");
      }
    } else if (e.kind == Element::Sky) {
      for (const char* words : t.skyWords) {
        if (words == nullptr) return fail("needs every sky's words (text.skies.*)");
      }
    }
  }
  // The charge screen reuses these parts' positions.
  if (!has[Element::Panel] || !has[Element::Heading] || !has[Element::Mascot] || !has[Element::Weather]) {
    return Reader::fail(error, "the screen needs a panel, heading, mascot and weather");
  }
  return true;
}

}  // namespace

// A font's LVGL descriptors. The glyph table, bitmaps, lists and kerning
// values stay in the pack.
struct Loaded::Font {
  uint32_t offset = 0;
  lv_font_t font = {};
  lv_font_fmt_txt_dsc_t dsc = {};
  std::vector<lv_font_fmt_txt_cmap_t> cmaps;
  lv_font_fmt_txt_kern_pair_t pairs = {};
  lv_font_fmt_txt_kern_classes_t classes = {};
};

Loaded::~Loaded() = default;

namespace {

static_assert(sizeof(lv_font_fmt_txt_glyph_dsc_t) == 8, "theme packs need LV_FONT_FMT_TXT_LARGE off");

bool fontError(std::string& error, const Entry& e, const char* why) {
  return Reader::fail(error, std::string(e.name) + ": " + why);
}

bool readFont(const Reader& pack, const Entry& e, Loaded::Font& f, std::string& error) {
  if (e.size < FONT_HEADER_SIZE) return fontError(error, e, "too short");
  const uint8_t* base = pack.data();
  const uint8_t* h = base + e.offset;
  const int line_height = static_cast<int16_t>(u16(h));
  const int base_line = static_cast<int16_t>(u16(h + 2));
  const int bpp = h[6];
  const uint32_t cmap_count = u16(h + 10), glyph_count = u16(h + 12);
  const uint8_t kern_type = h[14];
  const uint32_t glyph_at = u32(h + 16), bitmap_at = u32(h + 20), bitmap_size = u32(h + 24);
  const uint32_t cmap_at = u32(h + 28), kern_at = u32(h + 32);
  if (line_height <= 0 || line_height > 255 || base_line < -line_height || base_line > line_height) {
    return fontError(error, e, "bad line height");
  }
  if (bpp != 1 && bpp != 2 && bpp != 4 && bpp != 8) return fontError(error, e, "bad bits per pixel");
  if (h[7] != 0) return fontError(error, e, "compressed fonts aren't supported");
  if (glyph_count == 0 || !within(e, glyph_at, uint64_t(glyph_count) * 8, 4)) return fontError(error, e, "bad glyph table");
  if (!within(e, bitmap_at, bitmap_size)) return fontError(error, e, "bad bitmaps");
  if (!within(e, cmap_at, uint64_t(cmap_count) * CMAP_SIZE)) return fontError(error, e, "bad character map");

  // The glyph table is used in place, so check LVGL reads it as written:
  // a 20-bit bitmap index and 12-bit advance, then the box.
  const auto* glyphs = reinterpret_cast<const lv_font_fmt_txt_glyph_dsc_t*>(base + glyph_at);
  for (uint32_t i = 0; i < glyph_count; ++i) {
    const uint8_t* g = base + glyph_at + i * 8;
    const uint32_t index = u32(g) & 0xFFFFF;
    if (glyphs[i].bitmap_index != index || glyphs[i].adv_w != (u32(g) >> 20) || glyphs[i].box_w != g[4] ||
        glyphs[i].box_h != g[5]) {
      return fontError(error, e, "glyph table doesn't match this build of LVGL");
    }
    const uint64_t bytes = (uint64_t(g[4]) * g[5] * bpp + 7) / 8;
    if (index > bitmap_size || bytes > bitmap_size - index) return fontError(error, e, "glyph bitmap out of range");
  }

  f.cmaps.resize(cmap_count);
  for (uint32_t i = 0; i < cmap_count; ++i) {
    const uint8_t* c = base + cmap_at + i * CMAP_SIZE;
    lv_font_fmt_txt_cmap_t& cmap = f.cmaps[i];
    cmap.range_start = u32(c);
    cmap.range_length = u16(c + 4);
    cmap.glyph_id_start = u16(c + 6);
    cmap.list_length = u16(c + 8);
    const uint8_t type = c[10];
    const uint32_t unicode_at = u32(c + 12), ofs_at = u32(c + 16);
    const uint32_t start = cmap.glyph_id_start, length = cmap.list_length;
    switch (type) {
      case LV_FONT_FMT_TXT_CMAP_FORMAT0_TINY:
        if (start + cmap.range_length > glyph_count) return fontError(error, e, "character map out of range");
        break;
      case LV_FONT_FMT_TXT_CMAP_FORMAT0_FULL: {
        if (!within(e, ofs_at, cmap.range_length)) return fontError(error, e, "bad glyph offsets");
        for (uint32_t j = 0; j < cmap.range_length; ++j) {
          if (start + base[ofs_at + j] >= glyph_count) return fontError(error, e, "character map out of range");
        }
        cmap.glyph_id_ofs_list = base + ofs_at;
        break;
      }
      case LV_FONT_FMT_TXT_CMAP_SPARSE_TINY:
        if (!within(e, unicode_at, uint64_t(length) * 2, 2)) return fontError(error, e, "bad character list");
        if (start + length > glyph_count) return fontError(error, e, "character map out of range");
        cmap.unicode_list = reinterpret_cast<const uint16_t*>(base + unicode_at);
        break;
      case LV_FONT_FMT_TXT_CMAP_SPARSE_FULL: {
        if (!within(e, unicode_at, uint64_t(length) * 2, 2) || !within(e, ofs_at, uint64_t(length) * 2, 2)) {
          return fontError(error, e, "bad character list");
        }
        for (uint32_t j = 0; j < length; ++j) {
          if (start + u16(base + ofs_at + j * 2) >= glyph_count) return fontError(error, e, "character map out of range");
        }
        cmap.unicode_list = reinterpret_cast<const uint16_t*>(base + unicode_at);
        cmap.glyph_id_ofs_list = base + ofs_at;
        break;
      }
      default:
        return fontError(error, e, "unknown character map type");
    }
    cmap.type = static_cast<lv_font_fmt_txt_cmap_type_t>(type);
  }

  const void* kern = nullptr;
  if (kern_type == KERN_CLASSES) {
    if (!within(e, kern_at, 16, 4)) return fontError(error, e, "bad kerning");
    const uint8_t* k = base + kern_at;
    const uint32_t left = k[0], right = k[1], values = u32(k + 4), left_map = u32(k + 8), right_map = u32(k + 12);
    if (!within(e, values, uint64_t(left) * right) || !within(e, left_map, glyph_count) ||
        !within(e, right_map, glyph_count)) {
      return fontError(error, e, "bad kerning");
    }
    for (uint32_t i = 0; i < glyph_count; ++i) {
      if (base[left_map + i] > left || base[right_map + i] > right) return fontError(error, e, "kerning out of range");
    }
    f.classes.class_pair_values = reinterpret_cast<const int8_t*>(base + values);
    f.classes.left_class_mapping = base + left_map;
    f.classes.right_class_mapping = base + right_map;
    f.classes.left_class_cnt = left;
    f.classes.right_class_cnt = right;
    kern = &f.classes;
  } else if (kern_type == KERN_PAIRS) {
    if (!within(e, kern_at, 16, 4)) return fontError(error, e, "bad kerning");
    const uint8_t* k = base + kern_at;
    const uint32_t count = u32(k), wide = k[4], ids = u32(k + 8), values = u32(k + 12);
    if (wide > 1 || count >= (1u << 30) || !within(e, ids, uint64_t(count) * 2 * (wide + 1), wide + 1) ||
        !within(e, values, count)) {
      return fontError(error, e, "bad kerning");
    }
    f.pairs.glyph_ids = base + ids;
    f.pairs.values = reinterpret_cast<const int8_t*>(base + values);
    f.pairs.pair_cnt = count;
    f.pairs.glyph_ids_size = wide;
    kern = &f.pairs;
  } else if (kern_type != KERN_NONE) {
    return fontError(error, e, "unknown kerning type");
  }

  f.offset = e.offset;
  f.dsc.glyph_bitmap = base + bitmap_at;
  f.dsc.glyph_dsc = glyphs;
  f.dsc.cmaps = f.cmaps.data();
  f.dsc.kern_dsc = kern;
  f.dsc.kern_scale = u16(h + 8);
  f.dsc.cmap_num = cmap_count;
  f.dsc.bpp = bpp;
  f.dsc.kern_classes = kern_type == KERN_CLASSES;
  f.dsc.bitmap_format = LV_FONT_FMT_TXT_PLAIN;
  f.font.get_glyph_dsc = lv_font_get_glyph_dsc_fmt_txt;
  f.font.get_glyph_bitmap = lv_font_get_bitmap_fmt_txt;
  f.font.line_height = line_height;
  f.font.base_line = base_line;
  f.font.subpx = LV_FONT_SUBPX_NONE;
  f.font.underline_position = static_cast<int8_t>(h[4]);
  f.font.underline_thickness = h[5];
  f.font.dsc = &f.dsc;
  return true;
}

}  // namespace

bool readInfo(const uint8_t* data, size_t size, Info& info) {
  Reader pack;
  std::string error;
  if (!pack.open(data, size, false, error)) return false;
  info.key = pack.text("key");
  info.name = pack.text("name");
  return info.key != nullptr && info.name != nullptr;
}

std::unique_ptr<Loaded> load(const uint8_t* data, size_t size, std::string& error) {
  Reader pack;
  if (!pack.open(data, size, true, error)) return nullptr;
  std::unique_ptr<Loaded> loaded(new Loaded());
  Theme& t = loaded->theme_;

  // Text
  t.key = pack.text("key");
  t.name = pack.text("name");
  if (t.key == nullptr || t.name == nullptr) return Reader::fail(error, "no key or name"), nullptr;
  struct {
    const char* name;
    const char** field;
  } const phrases[] = {
      {"text.binsOut", &t.binsOut},         {"text.lastKnown", &t.lastKnown}, {"text.tonightWord", &t.tonightWord},
      {"text.todayWord", &t.todayWord},     {"text.inside", &t.inside},       {"text.batteryFlat", &t.batteryFlat},
      {"text.charge", &t.charge},           {"text.plugIn", &t.plugIn},       {"text.usbC", &t.usbC},
  };
  for (const auto& p : phrases) {
    *p.field = pack.text(p.name);
    if (*p.field == nullptr) return Reader::fail(error, std::string("missing ") + p.name), nullptr;
  }
  for (int i = 0; i < BIN_TYPE_COUNT; ++i) t.binLabels[i] = pack.text((std::string("text.bins.") + BIN_NAMES[i]).c_str());
  for (int i = 0; i < 8; ++i) t.skyWords[i] = pack.text((std::string("text.skies.") + SKY_NAMES[i]).c_str());

  // Numbers, with the defaults for anything left out
  t.dark = pack.number("dark", 0) != 0;
  t.capHeightPercent = pack.number("capHeightPercent", 0);
  t.introOnBorder = pack.number("layout.introOnBorder", 0) != 0;
  Theme::Spacing& s = t.spacing;
  s.introTop = pack.number("layout.spacing.introTop", 0);
  s.introGap = pack.number("layout.spacing.introGap", 0);
  s.dayGap = pack.number("layout.spacing.dayGap", 0);
  s.loudTop = pack.number("layout.spacing.loudTop", 0);
  s.loudGap = pack.number("layout.spacing.loudGap", 0);
  // Fonts. Slots can share one font, such as the day font doubling for the
  // loud words.
  struct {
    const char* name;
    const lv_font_t** field;
  } const fonts[] = {{"font.day", &t.dayFont},
                     {"font.loud", &t.loudFont},
                     {"font.temperature", &t.temperatureFont},
                     {"font.small", &t.smallFont}};
  for (const auto& slot : fonts) {
    const Entry* e = pack.find(slot.name, FONT);
    if (e == nullptr) return Reader::fail(error, std::string("missing ") + slot.name), nullptr;
    Loaded::Font* font = nullptr;
    for (auto& existing : loaded->fonts_) {
      if (existing->offset == e->offset) font = existing.get();
    }
    if (font == nullptr) {
      loaded->fonts_.push_back(std::make_unique<Loaded::Font>());
      font = loaded->fonts_.back().get();
      if (!readFont(pack, *e, *font, error)) return nullptr;
    }
    *slot.field = &font->font;
  }

  // Images. The vector is sized up front, so pointers into it stay put.
  size_t image_count = 0;
  for (const Entry& e : pack.entries()) image_count += e.type == IMAGE;
  loaded->images_.reserve(image_count);
  auto image = [&](const std::string& name) -> const lv_image_dsc_t* {
    const Entry* e = pack.find(name.c_str(), IMAGE);
    if (e == nullptr) {
      error = "missing " + name;
      return nullptr;
    }
    lv_image_dsc_t dsc;
    if (!readImage(pack, *e, dsc, error)) return nullptr;
    // An image used twice (art placed in two parts) is read once.
    for (const lv_image_dsc_t& existing : loaded->images_) {
      if (existing.data == dsc.data) return &existing;
    }
    // Growing the vector would move images already handed out.
    if (loaded->images_.size() == loaded->images_.capacity()) return Reader::fail(error, "too many images"), nullptr;
    loaded->images_.push_back(dsc);
    return &loaded->images_.back();
  };
  struct {
    const char* name;
    const lv_image_dsc_t** field;
  } const singles[] = {
      {"img.bubble", &t.bubble},
      {"img.bubbleLoud", &t.bubbleLoud},
      {"img.bin.rubbish", &t.bins[0]},
      {"img.bin.recycling", &t.bins[1]},
      {"img.bin.food", &t.bins[2]},
      {"img.bin.garden", &t.bins[3]},
      {"img.weather.clear", &t.weather[0]},
      {"img.weather.partly_cloudy", &t.weather[1]},
      {"img.weather.cloudy", &t.weather[2]},
      {"img.weather.fog", &t.weather[3]},
      {"img.weather.drizzle", &t.weather[4]},
      {"img.weather.rain", &t.weather[5]},
      {"img.weather.snow", &t.weather[6]},
      {"img.weather.thunder", &t.weather[7]},
      {"img.mascot.worried", &t.worried},
      {"img.mascot.sleepy", &t.sleepy},
      {"img.status.offline", &t.offline},
      {"img.status.battery", &t.battery},
      {"img.status.stale", &t.stale},
  };
  for (const auto& slot : singles) {
    *slot.field = image(slot.name);
    if (*slot.field == nullptr) return nullptr;
  }
  // Each mood's faces are numbered from 0, in the order they're picked.
  struct {
    const char* mood;
    std::vector<const lv_image_dsc_t*>* list;
  } const moods[] = {{"ordinary", &loaded->ordinary_}, {"tonight", &loaded->tonight_}, {"today", &loaded->today_}};
  for (const auto& mood : moods) {
    for (int n = 0;; ++n) {
      const std::string name = std::string("img.mascot.") + mood.mood + "." + std::to_string(n);
      if (pack.find(name.c_str(), IMAGE) == nullptr) break;
      const lv_image_dsc_t* face = image(name);
      if (face == nullptr) return nullptr;
      mood.list->push_back(face);
    }
    if (mood.list->empty()) return Reader::fail(error, std::string("no ") + mood.mood + " faces"), nullptr;
  }
  t.ordinary = loaded->ordinary_.data();
  t.ordinaryCount = loaded->ordinary_.size();
  t.tonight = loaded->tonight_.data();
  t.tonightCount = loaded->tonight_.size();
  t.today = loaded->today_.data();
  t.todayCount = loaded->today_.size();

  if (!readScreen(pack, loaded->screen_, t, image, error)) return nullptr;
  t.screen = loaded->screen_.data();
  t.screenCount = loaded->screen_.size();
  return loaded;
}

}  // namespace theme_pack
