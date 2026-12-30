// Renders the device screens on a computer and writes them as PNGs, using the
// same LVGL layout code and black and white conversion as the firmware. The
// first theme's screens go in the output folder, the others' in
// themes/<key>/ within it. Build and run with tools/preview/run.sh.

#include <zlib.h>

#include <sys/stat.h>

#include <cstdio>
#include <string>
#include <vector>

#include "lvgl.h"

#include "ui/bin_screen.h"
#include "ui/mono_convert.h"
#include "ui/theme.h"

namespace {

constexpr int WIDTH = 200;
constexpr int HEIGHT = 200;

std::vector<uint8_t> grey(WIDTH * HEIGHT);

void flush(lv_display_t* display, const lv_area_t*, uint8_t* px_map) {
  std::copy(px_map, px_map + grey.size(), grey.begin());
  lv_display_flush_ready(display);
}

void writeChunk(FILE* f, const char* type, const std::vector<uint8_t>& data) {
  const uint8_t len[4] = {uint8_t(data.size() >> 24), uint8_t(data.size() >> 16),
                          uint8_t(data.size() >> 8), uint8_t(data.size())};
  fwrite(len, 1, 4, f);
  fwrite(type, 1, 4, f);
  fwrite(data.data(), 1, data.size(), f);
  uLong crc = crc32(0, reinterpret_cast<const Bytef*>(type), 4);
  crc = crc32(crc, data.data(), data.size());
  const uint8_t c[4] = {uint8_t(crc >> 24), uint8_t(crc >> 16), uint8_t(crc >> 8), uint8_t(crc)};
  fwrite(c, 1, 4, f);
}

// Writes the 1-bit frame as a greyscale PNG, scaled up so it's easy to inspect.
void writePng(const std::string& path, const std::vector<uint8_t>& frame, int scale) {
  const int w = WIDTH * scale;
  const int h = HEIGHT * scale;
  std::vector<uint8_t> raw;
  raw.reserve((w + 1) * h);
  for (int y = 0; y < h; ++y) {
    raw.push_back(0);  // no filter
    for (int x = 0; x < w; ++x) {
      const int sx = x / scale;
      const int sy = y / scale;
      const bool white = frame[sy * (WIDTH / 8) + sx / 8] & (0x80 >> (sx % 8));
      raw.push_back(white ? 255 : 0);
    }
  }
  uLongf size = compressBound(raw.size());
  std::vector<uint8_t> idat(size);
  compress(idat.data(), &size, raw.data(), raw.size());
  idat.resize(size);

  std::vector<uint8_t> ihdr = {uint8_t(w >> 24), uint8_t(w >> 16), uint8_t(w >> 8), uint8_t(w),
                               uint8_t(h >> 24), uint8_t(h >> 16), uint8_t(h >> 8), uint8_t(h),
                               8, 0, 0, 0, 0};
  FILE* f = fopen(path.c_str(), "wb");
  const uint8_t sig[] = {0x89, 'P', 'N', 'G', '\r', '\n', 0x1A, '\n'};
  fwrite(sig, 1, sizeof(sig), f);
  writeChunk(f, "IHDR", ihdr);
  writeChunk(f, "IDAT", idat);
  writeChunk(f, "IEND", {});
  fclose(f);
}

void render(lv_display_t* display, lv_obj_t* screen, const std::string& path) {
  lv_screen_load(screen);
  lv_refr_now(display);

  // Warn about anything drawn outside the screen.
  for (uint32_t i = 0; i < lv_obj_get_child_count(screen); ++i) {
    lv_area_t a;
    lv_obj_get_coords(lv_obj_get_child(screen, i), &a);
    if (a.x1 < 0 || a.y1 < 0 || a.x2 >= WIDTH || a.y2 >= HEIGHT) {
      printf("WARNING: %s: element %u at (%d,%d)-(%d,%d) is off screen\n", path.c_str(),
             (unsigned)i, (int)a.x1, (int)a.y1, (int)a.x2, (int)a.y2);
    }
  }

  std::vector<uint8_t> frame(WIDTH * HEIGHT / 8);
  mono::threshold(grey.data(), frame.data(), WIDTH, HEIGHT);
  writePng(path, frame, 2);
  printf("wrote %s\n", path.c_str());
}

const Theme* theme = nullptr;

void render(lv_display_t* display, const BinScreenData& data, const std::string& path) {
  render(display, createBinScreen(data, *theme), path);
}

// One piece of art on its own, at the top left of a blank screen in the
// theme's colours, for the README images.
void renderPiece(lv_display_t* display, const lv_image_dsc_t* src, const std::string& path) {
  lv_obj_t* screen = lv_obj_create(nullptr);
  lv_obj_set_style_bg_color(screen, theme->paper(), 0);
  lv_obj_t* image = lv_image_create(screen);
  lv_image_set_src(image, src);
  lv_obj_set_style_image_recolor(image, theme->ink(), 0);
  lv_obj_set_style_image_recolor_opa(image, LV_OPA_COVER, 0);
  lv_obj_set_pos(image, 0, 0);
  lv_screen_load(screen);
  lv_refr_now(display);
  std::vector<uint8_t> frame(WIDTH * HEIGHT / 8);
  mono::threshold(grey.data(), frame.data(), WIDTH, HEIGHT);
  writePng(path, frame, 2);
  lv_obj_delete(screen);
}

void renderTheme(lv_display_t* display, const std::string& out);

}  // namespace

int main(int argc, char** argv) {
  const std::string out = argc > 1 ? argv[1] : ".";

  lv_init();
  lv_display_t* display = lv_display_create(WIDTH, HEIGHT);
  lv_display_set_color_format(display, LV_COLOR_FORMAT_L8);
  static std::vector<uint8_t> buf(WIDTH * HEIGHT);
  lv_display_set_buffers(display, buf.data(), nullptr, buf.size(), LV_DISPLAY_RENDER_MODE_FULL);
  lv_display_set_flush_cb(display, flush);

  for (size_t i = 0; i < themes::count(); ++i) {
    theme = &themes::at(i);
    std::string dir = out;
    if (i > 0) {
      mkdir((out + "/themes").c_str(), 0755);
      dir = out + "/themes/" + theme->key;
      mkdir(dir.c_str(), 0755);
    }
    renderTheme(display, dir);
  }
  // Not set up yet: the same in every theme.
  render(display, createSetupScreen("https://alizaliz.github.io/esp-ePaper-bin-tracker/config/"), out + "/setup.png");
  return 0;
}

namespace {

void renderTheme(lv_display_t* display, const std::string& out) {
  BinScreenData upcoming;
  upcoming.pickup = {2026, 10, 8};
  upcoming.rubbish = true;
  upcoming.foodScraps = true;
  upcoming.wifiConnected = true;
  upcoming.sky = Sky::PartlyCloudy;
  upcoming.hasTemperature = true;
  upcoming.temperatureC = 18;
  render(display, upcoming, out + "/upcoming.png");

  BinScreenData next_day = upcoming;  // the daily face change
  next_day.dayNumber = 1;
  render(display, next_day, out + "/upcoming_next_day.png");

  BinScreenData tonight = upcoming;
  tonight.isTonight = true;
  tonight.recycling = true;
  tonight.sky = Sky::Rain;
  tonight.temperatureC = 12;
  render(display, tonight, out + "/tonight.png");

  BinScreenData today = tonight;
  today.isTonight = false;
  today.isToday = true;
  today.sky = Sky::Clear;
  today.temperatureC = 21;
  render(display, today, out + "/today.png");

  BinScreenData widest = upcoming;  // widest date text and temperature, every bin
  widest.pickup = {2026, 9, 30};
  widest.recycling = true;
  widest.garden = true;
  widest.sky = Sky::Snow;
  widest.temperatureC = -9;
  render(display, widest, out + "/widest.png");

  BinScreenData stale = upcoming;  // schedule out of date
  stale.isStale = true;
  render(display, stale, out + "/stale.png");

  BinScreenData low = upcoming;  // low battery
  low.batteryLow = true;
  render(display, low, out + "/low_battery.png");

  BinScreenData indoor = upcoming;  // no forecast: the onboard sensor's reading
  indoor.sky = Sky::Unknown;
  indoor.temperatureC = 9;
  render(display, indoor, out + "/indoor.png");

  BinScreenData offline = indoor;  // every problem at once
  offline.wifiConnected = false;
  offline.batteryLow = true;
  offline.isStale = true;
  render(display, offline, out + "/offline.png");

  BinScreenData problems_forecast = upcoming;  // every problem, with a forecast cached
  problems_forecast.wifiConnected = false;
  problems_forecast.batteryLow = true;
  problems_forecast.isStale = true;
  render(display, problems_forecast, out + "/offline_forecast.png");

  BinScreenData nothing = offline;  // no forecast and no sensor
  nothing.hasTemperature = false;
  render(display, nothing, out + "/no_temperature.png");

  render(display, createChargeScreen(*theme), out + "/charge.png");  // battery flat

  // The mascot's faces and the weather icons on their own.
  auto pieces = [&](const char* prefix, const lv_image_dsc_t* const* images, size_t count) {
    for (size_t n = 0; n < count; ++n) {
      renderPiece(display, images[n], out + "/face_" + prefix + "_" + std::to_string(n) + ".png");
    }
  };
  pieces("ordinary", theme->ordinary, theme->ordinaryCount);
  pieces("tonight", theme->tonight, theme->tonightCount);
  pieces("today", theme->today, theme->todayCount);
  renderPiece(display, theme->worried, out + "/face_worried.png");
  renderPiece(display, theme->sleepy, out + "/face_sleepy.png");
  const char* const skies[] = {"clear", "partly_cloudy", "cloudy", "fog", "drizzle", "rain", "snow", "thunder"};
  for (int n = 0; n < 8; ++n) {
    renderPiece(display, theme->weather[n], out + "/weather_" + skies[n] + ".png");
  }

  // Every font with the text it has to show, for the theme sheets: the big
  // lettering, then the temperature and small lettering.
  const std::string loud = std::string(theme->tonightWord) + " " + theme->todayWord;
  const std::string small = std::string(theme->binsOut) + "  " + theme->lastKnown + "  " + theme->inside + "  " +
                            theme->batteryFlat + "  " + theme->plugIn + "  " + theme->usbC;
  struct Sample {
    const lv_font_t* font;
    std::string text;
  };
  const std::vector<Sample> sheets[] = {
      {{theme->dayFont, "WED 30"}, {theme->dayFont, std::string(theme->charge) + " -9\xC2\xB0"}, {theme->loudFont, loud}},
      {{theme->temperatureFont, "-9\xC2\xB0\n18\xC2\xB0"}, {theme->smallFont, small}},
  };
  for (int n = 0; n < 2; ++n) {
    lv_obj_t* screen = lv_obj_create(nullptr);
    lv_obj_set_style_bg_color(screen, theme->paper(), 0);
    lv_obj_set_style_text_color(screen, theme->ink(), 0);
    lv_obj_set_scrollable(screen, false);
    lv_obj_set_flex_flow(screen, LV_FLEX_FLOW_COLUMN);
    lv_obj_set_style_pad_all(screen, 4, 0);
    lv_obj_set_style_pad_row(screen, 4, 0);
    for (const Sample& sample : sheets[n]) {
      lv_obj_t* label = lv_label_create(screen);
      lv_label_set_text(label, sample.text.c_str());
      lv_obj_set_style_text_font(label, sample.font, 0);
      lv_obj_set_width(label, WIDTH - 8);
      lv_label_set_long_mode(label, LV_LABEL_LONG_WRAP);
    }
    lv_screen_load(screen);
    lv_refr_now(display);
    std::vector<uint8_t> frame(WIDTH * HEIGHT / 8);
    mono::threshold(grey.data(), frame.data(), WIDTH, HEIGHT);
    writePng(out + "/lettering_" + std::to_string(n + 1) + ".png", frame, 2);
    lv_obj_delete(screen);
  }
}

}  // namespace
