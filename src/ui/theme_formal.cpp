// Formal: a ruled panel, serif lettering, solid pictograms, and a seal with a
// symbol for the day instead of a face.

#include "theme.h"
#include "theme_formal.h"

namespace {

const lv_image_dsc_t* const ORDINARY[] = {&formal_seal_calendar};
const lv_image_dsc_t* const TONIGHT[] = {&formal_seal_bell};
const lv_image_dsc_t* const TODAY[] = {&formal_seal_tick};

}  // namespace

extern const Theme THEME_FORMAL = {
    .key = "formal",
    .name = "Formal",
    .dark = false,
    .dayFont = &font_formal_32,
    .loudFont = &font_formal_32,
    .temperatureFont = &font_formal_22,
    .smallFont = &font_formal_14,
    .capHeightPercent = 0,
    .spacing = {.introTop = 2, .introGap = 9, .dayGap = 7, .loudTop = 20, .loudGap = 9},
    .introOnBorder = true,
    .bubble = &formal_panel,
    .bubbleLoud = &formal_panel_loud,
    .bins = {&formal_bin_rubbish, &formal_bin_recycling, &formal_bin_food},
    .weather = {&formal_weather_clear, &formal_weather_partly_cloudy, &formal_weather_cloudy,
                &formal_weather_fog, &formal_weather_drizzle, &formal_weather_rain,
                &formal_weather_snow, &formal_weather_thunder},
    .ordinary = ORDINARY,
    .ordinaryCount = sizeof(ORDINARY) / sizeof(ORDINARY[0]),
    .tonight = TONIGHT,
    .tonightCount = sizeof(TONIGHT) / sizeof(TONIGHT[0]),
    .today = TODAY,
    .todayCount = sizeof(TODAY) / sizeof(TODAY[0]),
    .worried = &formal_seal_warning,
    .sleepy = &formal_seal_battery,
    .offline = &formal_status_offline,
    .battery = &formal_status_battery,
    .stale = &formal_status_stale,
    .binsOut = "NEXT COLLECTION",
    .lastKnown = "LAST KNOWN",
    .tonightWord = "TONIGHT",
    .todayWord = "TODAY",
    .inside = "Indoors",
    .batteryFlat = "BATTERY FLAT",
    .charge = "CHARGE",
    .plugIn = "Connect",
    .usbC = "USB-C",
};
