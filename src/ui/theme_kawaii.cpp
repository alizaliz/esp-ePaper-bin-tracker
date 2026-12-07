// Kawaii pixel: chunky pixel art, a little bin creature with blushing
// cheeks, and weather with tiny faces.

#include "theme.h"
#include "theme_kawaii.h"

namespace {

const lv_image_dsc_t* const ORDINARY[] = {
    &kawaii_face_happy, &kawaii_face_smile, &kawaii_face_wink, &kawaii_face_bow,
    &kawaii_face_music, &kawaii_face_sparkle, &kawaii_face_love, &kawaii_face_shades,
};
const lv_image_dsc_t* const TONIGHT[] = {&kawaii_face_excited, &kawaii_face_hearts, &kawaii_face_party};
const lv_image_dsc_t* const TODAY[] = {&kawaii_face_proud, &kawaii_face_laugh, &kawaii_face_cheer};

}  // namespace

extern const Theme THEME_KAWAII = {
    .key = "kawaii",
    .name = "Kawaii pixel",
    .dark = false,
    .dayFont = &font_kawaii_32,
    .loudFont = &font_kawaii_24,
    .temperatureFont = &font_kawaii_24,
    .smallFont = &font_kawaii_16,
    .capHeightPercent = 0,
    .spacing = {.introTop = -2, .introGap = 10, .dayGap = 9, .loudTop = 18, .loudGap = 11},
    .introOnBorder = true,
    .bubble = &kawaii_bubble,
    .bubbleLoud = &kawaii_bubble_loud,
    .bins = {&kawaii_bin_rubbish, &kawaii_bin_recycling, &kawaii_bin_food},
    .weather = {&kawaii_weather_clear, &kawaii_weather_partly_cloudy, &kawaii_weather_cloudy,
                &kawaii_weather_fog, &kawaii_weather_drizzle, &kawaii_weather_rain,
                &kawaii_weather_snow, &kawaii_weather_thunder},
    .ordinary = ORDINARY,
    .ordinaryCount = sizeof(ORDINARY) / sizeof(ORDINARY[0]),
    .tonight = TONIGHT,
    .tonightCount = sizeof(TONIGHT) / sizeof(TONIGHT[0]),
    .today = TODAY,
    .todayCount = sizeof(TODAY) / sizeof(TODAY[0]),
    .worried = &kawaii_face_worried,
    .sleepy = &kawaii_face_sleepy,
    .offline = &kawaii_status_offline,
    .battery = &kawaii_status_battery,
    .stale = &kawaii_status_stale,
    .binsOut = "bins out!",
    .lastKnown = "last known...",
    .tonightWord = "TONIGHT!",
    .todayWord = "TODAY!",
    .inside = "inside",
    .batteryFlat = "battery flat...",
    .charge = "CHARGE",
    .plugIn = "plug me in",
    .usbC = "USB-C",
};
