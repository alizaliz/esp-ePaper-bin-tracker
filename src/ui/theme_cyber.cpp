// Cyber: a HUD panel, terminal lettering and a robot whose face is LED
// pixels on its visor, light on a black screen.

#include "theme.h"
#include "theme_cyber.h"

namespace {

const lv_image_dsc_t* const ORDINARY[] = {
    &cyber_face_happy,  &cyber_face_wink,  &cyber_face_grin,   &cyber_face_scan,
    &cyber_face_shades, &cyber_face_music, &cyber_face_glitch, &cyber_face_hot,
};
const lv_image_dsc_t* const TONIGHT[] = {&cyber_face_excited, &cyber_face_alarm, &cyber_face_hearts};
const lv_image_dsc_t* const TODAY[] = {&cyber_face_proud, &cyber_face_laugh, &cyber_face_victory};

}  // namespace

extern const Theme THEME_CYBER = {
    .key = "cyber",
    .name = "Cyber",
    .dark = true,
    .dayFont = &font_cyber_34,
    .loudFont = &font_cyber_34,
    .temperatureFont = &font_cyber_24,
    .smallFont = &font_cyber_15,
    .capHeightPercent = 0,
    .spacing = {.introTop = 0, .introGap = 8, .dayGap = 6, .loudTop = 18, .loudGap = 8},
    .introOnBorder = true,
    .bubble = &cyber_panel,
    .bubbleLoud = &cyber_panel_loud,
    .bins = {&cyber_bin_rubbish, &cyber_bin_recycling, &cyber_bin_food},
    .weather = {&cyber_weather_clear, &cyber_weather_partly_cloudy, &cyber_weather_cloudy,
                &cyber_weather_fog, &cyber_weather_drizzle, &cyber_weather_rain,
                &cyber_weather_snow, &cyber_weather_thunder},
    .ordinary = ORDINARY,
    .ordinaryCount = sizeof(ORDINARY) / sizeof(ORDINARY[0]),
    .tonight = TONIGHT,
    .tonightCount = sizeof(TONIGHT) / sizeof(TONIGHT[0]),
    .today = TODAY,
    .todayCount = sizeof(TODAY) / sizeof(TODAY[0]),
    .worried = &cyber_face_worried,
    .sleepy = &cyber_face_sleepy,
    .offline = &cyber_status_offline,
    .battery = &cyber_status_battery,
    .stale = &cyber_status_stale,
    .binsOut = "> NEXT PICKUP",
    .lastKnown = "> CACHED DATA",
    .tonightWord = "TONIGHT",
    .todayWord = "TODAY",
    .inside = "INDOOR",
    .batteryFlat = "> BATTERY FLAT",
    .charge = "CHARGE",
    .plugIn = "CONNECT",
    .usbC = "USB-C",
};
