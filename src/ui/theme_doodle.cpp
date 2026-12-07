// The original look: pen doodles and Gochi Hand handwriting, with Binny the
// smiley as the mascot.

#include "doodles.h"
#include "fonts.h"
#include "theme.h"

namespace {

const lv_image_dsc_t* const ORDINARY[] = {
    &doodle_face_happy,   &doodle_face_grin,  &doodle_face_wink,    &doodle_face_blush,
    &doodle_face_whistle, &doodle_face_melty, &doodle_face_glasses, &doodle_face_hot,
};
const lv_image_dsc_t* const TONIGHT[] = {&doodle_face_excited, &doodle_face_party, &doodle_face_hearts};
const lv_image_dsc_t* const TODAY[] = {&doodle_face_proud, &doodle_face_laugh, &doodle_face_halo};

}  // namespace

extern const Theme THEME_DOODLE = {
    .key = "doodle",
    .name = "Doodle",
    .dark = false,
    .dayFont = &font_hand_42,
    .loudFont = &font_hand_38,
    .temperatureFont = &font_hand_24,
    .smallFont = &font_hand_20,
    .capHeightPercent = 72,  // tuned by eye for Gochi Hand
    .spacing = {.introTop = 9, .introGap = 10, .dayGap = 7, .loudTop = 14, .loudGap = 12},
    .introOnBorder = false,
    .bubble = &doodle_bubble,
    .bubbleLoud = &doodle_bubble_loud,
    .bins = {&doodle_bin_rubbish, &doodle_bin_recycling, &doodle_bin_food},
    .weather = {&doodle_weather_clear, &doodle_weather_partly_cloudy, &doodle_weather_cloudy,
                &doodle_weather_fog, &doodle_weather_drizzle, &doodle_weather_rain,
                &doodle_weather_snow, &doodle_weather_thunder},
    .ordinary = ORDINARY,
    .ordinaryCount = sizeof(ORDINARY) / sizeof(ORDINARY[0]),
    .tonight = TONIGHT,
    .tonightCount = sizeof(TONIGHT) / sizeof(TONIGHT[0]),
    .today = TODAY,
    .todayCount = sizeof(TODAY) / sizeof(TODAY[0]),
    .worried = &doodle_face_worried,
    .sleepy = &doodle_face_sleepy,
    .offline = &doodle_status_offline,
    .battery = &doodle_status_battery,
    .stale = &doodle_status_stale,
    .binsOut = "Bins out",
    .lastKnown = "Last known",
    .tonightWord = "TONIGHT",
    .todayWord = "TODAY",
    .inside = "inside",
    .batteryFlat = "Battery flat",
    .charge = "CHARGE",
    .plugIn = "Plug in",
    .usbC = "USB-C",
};
