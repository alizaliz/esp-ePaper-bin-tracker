// Manga: comic ink with screentone, a round speech balloon, a jagged shout
// for TONIGHT! and TODAY!, and a big-eyed character with manga symbols.

#include "theme.h"
#include "theme_manga.h"

namespace {

const lv_image_dsc_t* const ORDINARY[] = {
    &manga_face_happy, &manga_face_smile, &manga_face_wink, &manga_face_blush,
    &manga_face_cool, &manga_face_whistle, &manga_face_cat, &manga_face_sparkle,
};
const lv_image_dsc_t* const TONIGHT[] = {&manga_face_excited, &manga_face_hearts, &manga_face_shock};
const lv_image_dsc_t* const TODAY[] = {&manga_face_proud, &manga_face_laugh, &manga_face_shine};

}  // namespace

extern const Theme THEME_MANGA = {
    .key = "manga",
    .name = "Manga",
    .dark = false,
    .dayFont = &font_manga_34,
    .loudFont = &font_manga_34,
    .temperatureFont = &font_manga_26,
    .smallFont = &font_manga_16,
    .capHeightPercent = 0,
    .spacing = {.introTop = 9, .introGap = 4, .dayGap = 3, .loudTop = 16, .loudGap = 8},
    .introOnBorder = false,
    .bubble = &manga_balloon,
    .bubbleLoud = &manga_balloon_loud,
    .bins = {&manga_bin_rubbish, &manga_bin_recycling, &manga_bin_food},
    .weather = {&manga_weather_clear, &manga_weather_partly_cloudy, &manga_weather_cloudy,
                &manga_weather_fog, &manga_weather_drizzle, &manga_weather_rain,
                &manga_weather_snow, &manga_weather_thunder},
    .ordinary = ORDINARY,
    .ordinaryCount = sizeof(ORDINARY) / sizeof(ORDINARY[0]),
    .tonight = TONIGHT,
    .tonightCount = sizeof(TONIGHT) / sizeof(TONIGHT[0]),
    .today = TODAY,
    .todayCount = sizeof(TODAY) / sizeof(TODAY[0]),
    .worried = &manga_face_worried,
    .sleepy = &manga_face_sleepy,
    .offline = &manga_status_offline,
    .battery = &manga_status_battery,
    .stale = &manga_status_stale,
    .binsOut = "Bins out!",
    .lastKnown = "Last known...",
    .tonightWord = "TONIGHT!",
    .todayWord = "TODAY!",
    .inside = "inside",
    .batteryFlat = "Battery flat...",
    .charge = "CHARGE!",
    .plugIn = "Plug me in!",
    .usbC = "USB-C",
};
