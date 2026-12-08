// Arcade: an original 80s arcade look, light on a black screen. A cabinet
// frame, a sprite hero with power-ups, and 8-bit weather.

#include "theme.h"
#include "theme_arcade.h"

namespace {

const lv_image_dsc_t* const ORDINARY[] = {
    &arcade_face_smile, &arcade_face_happy, &arcade_face_wink, &arcade_face_grin,
    &arcade_face_cool, &arcade_face_coin, &arcade_face_whistle, &arcade_face_power,
};
const lv_image_dsc_t* const TONIGHT[] = {&arcade_face_alert, &arcade_face_level_up, &arcade_face_lives};
const lv_image_dsc_t* const TODAY[] = {&arcade_face_trophy, &arcade_face_crown, &arcade_face_sparkle};

}  // namespace

extern const Theme THEME_ARCADE = {
    .key = "arcade",
    .name = "Arcade",
    .dark = true,
    .dayFont = &font_arcade_24,
    .loudFont = &font_arcade_24,
    .temperatureFont = &font_arcade_16,
    .smallFont = &font_arcade_8,
    .capHeightPercent = 0,
    .spacing = {.introTop = 1, .introGap = 7, .dayGap = 5, .loudTop = 16, .loudGap = 9},
    .introOnBorder = true,
    .bubble = &arcade_frame,
    .bubbleLoud = &arcade_frame_loud,
    .bins = {&arcade_bin_rubbish, &arcade_bin_recycling, &arcade_bin_food},
    .weather = {&arcade_weather_clear, &arcade_weather_partly_cloudy, &arcade_weather_cloudy,
                &arcade_weather_fog, &arcade_weather_drizzle, &arcade_weather_rain,
                &arcade_weather_snow, &arcade_weather_thunder},
    .ordinary = ORDINARY,
    .ordinaryCount = sizeof(ORDINARY) / sizeof(ORDINARY[0]),
    .tonight = TONIGHT,
    .tonightCount = sizeof(TONIGHT) / sizeof(TONIGHT[0]),
    .today = TODAY,
    .todayCount = sizeof(TODAY) / sizeof(TODAY[0]),
    .worried = &arcade_face_worried,
    .sleepy = &arcade_face_sleepy,
    .offline = &arcade_status_offline,
    .battery = &arcade_status_battery,
    .stale = &arcade_status_stale,
    .binsOut = "NEXT STAGE",
    .lastKnown = "CONTINUE?",
    .tonightWord = "TONIGHT",
    .todayWord = "TODAY",
    .inside = "INSIDE",
    .batteryFlat = "GAME OVER",
    .charge = "CHARGE",
    .plugIn = "INSERT",
    .usbC = "USB-C",
};
