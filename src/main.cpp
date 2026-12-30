#include <stdio.h>
#include <stdlib.h>
#include <sys/time.h>
#include <time.h>

#include <cmath>
#include <cstring>
#include <vector>

#include "driver/gpio.h"
#include "driver/rtc_io.h"
#include "driver/usb_serial_jtag.h"
#include "esp_app_desc.h"
#include "esp_attr.h"
#include "esp_sleep.h"
#include "esp_system.h"
#include "esp_timer.h"
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"

#include "auckland_council_client.h"
#include "holidays.h"
#include "battery.h"
#include "board_pins.h"
#include "board_power.h"
#include "config_service.h"
#include "collection_types.h"
#include "settings.h"
#include "display_manager.h"
#include "fetch_policy.h"
#include "network.h"
#include "ota_updater.h"
#include "shtc3.h"
#include "stats.h"
#include "storage.h"
#include "theme_store.h"
#include "weather_client.h"

// Auckland local time, including daylight saving.
static const char* TIMEZONE = "NZST-12NZDT,M9.5.0,M4.1.0/3";

// Wake a few minutes after midnight so "TODAY" shows for the whole pickup day.
static const int WAKE_HOUR = 0;
static const int WAKE_MINUTE = 5;

// After a failed refresh (no Wi-Fi or no schedule), retry this soon, up to
// MAX_RETRIES times, before falling back to the normal schedule.
static const int RETRY_INTERVAL_S = 60 * 60;
static const int MAX_RETRIES = 3;

// A wake that runs longer than this (e.g. a hung request) is cut short and
// the board forced into deep sleep, so it can't drain the battery.
static const int MAX_AWAKE_S = 90;


// Firmware updates: checked at most this often, and only with enough charge
// for the download, which keeps the radio on for up to a minute.
static const int UPDATE_CHECK_INTERVAL_S = 20 * 60 * 60;
static const int UPDATE_MIN_BATTERY_PERCENT = 30;
static const int UPDATE_MAX_AWAKE_S = 5 * 60;

// A schedule older than this is shown as possibly out of date.
static const int STALE_AFTER_S = 48 * 60 * 60;

// Below this, the board leaves a "charge me" screen up and switches itself
// off, so the cell isn't run down far enough to harm it. A resting LiPo at
// 3.5V has about 5% left: enough margin that the Wi-Fi current of the next
// refresh can't pull it down to the cell's own protection cutoff first.
static const int BATTERY_CUTOFF_MV = 3500;
// Below this (about 30%), wake at least this often just to read the battery,
// so the cutoff is caught in time. Near empty a LiPo can fall from 3.6V to 3V
// within a day, so the once-a-day refresh alone can miss it.
static const int BATTERY_WATCH_MV = 3700;
static const int BATTERY_WATCH_INTERVAL_S = 60 * 60;
// Boards that can't switch themselves off (no battery hold) sleep behind the
// charge screen instead, waking this often to see whether they're charging.
static const int FLAT_RECHECK_INTERVAL_S = 6 * 60 * 60;

static const int WIFI_TIMEOUT_MS = 15000;
static const int NTP_TIMEOUT_MS = 10000;

// The last schedule fetched. Kept in RTC memory across deep sleep, and saved
// to flash so it also survives power loss and reflashing. Lets the screen (and
// the readings on it) still be refreshed when a fetch fails.
struct Schedule {
  bool valid;
  Date pickup;
  bool rubbish;
  bool recycling;
  bool foodScraps;
  time_t fetchedAt;  // when it was fetched, as a time() value
};
RTC_DATA_ATTR static Schedule last_schedule = {};

// Flash key for the schedule. Change it if Schedule's layout changes, so an
// old saved copy is ignored rather than misread.
static const char* SCHEDULE_KEY = "schedule_v1";

// When the next full refresh (Wi-Fi, fetch, redraw) is due, as a time()
// value. Wakes in between only read the battery.
RTC_DATA_ATTR static time_t next_refresh = 0;
RTC_DATA_ATTR static bool battery_low = false;
// The last battery reading, in millivolts (0 if unknown).
RTC_DATA_ATTR static int last_battery_mv = 0;
// Set while the charge screen is up on a board that can't switch itself off.
RTC_DATA_ATTR static bool charge_screen_up = false;
// Whether the setup screen (shown until there's Wi-Fi and an address) is up.
RTC_DATA_ATTR static bool setup_screen_up = false;
RTC_DATA_ATTR static int failed_refreshes = 0;
// Set after a successful fetch. RTC memory is cleared by power loss, so this
// is false until the first fetch after power returns.
RTC_DATA_ATTR static bool fetched_since_power_on = false;
RTC_DATA_ATTR static time_t last_update_check = 0;
// How fast the clock runs during deep sleep, as a fraction (0.003 = 0.3% fast),
// measured at each clock sync. The chip's sleep clock is an RC oscillator
// that can be several minutes a day out, so a board that wakes at "00:05"
// could really wake before midnight. Sleeps are lengthened or shortened to
// match. Also saved in flash, so it survives power loss and reflashing:
// without it, the first wake afterwards can come minutes early, before
// midnight.
RTC_DATA_ATTR static float clock_drift = 0;
static const char* CLOCK_DRIFT_KEY = "clock_drift";
RTC_DATA_ATTR static time_t last_clock_sync = 0;

// Wakes that come straight back after a redraw. Something other than the
// timer or a real PWR press can wake or reset the board just after it goes to
// sleep (a floating button pin, a reset from USB); redrawing and fetching on
// each one would flash the screen every few seconds and drain the battery.
// A wake within QUICK_WAKE_S of the last redraw goes back to sleep instead.
static const int QUICK_WAKE_S = 2 * 60;
// After this many quick PWR wakes in a row, the button stops waking the board
// until the next timer wake.
static const int QUICK_BUTTON_WAKES_MAX = 3;
// When the screen was last redrawn, as a time() value (0 for never).
RTC_DATA_ATTR static time_t last_redraw = 0;
RTC_DATA_ATTR static int quick_wakes = 0;         // in a row
RTC_DATA_ATTR static int quick_button_wakes = 0;  // in a row
RTC_DATA_ATTR static bool button_wake_off = false;

static esp_timer_handle_t awake_cap_timer = nullptr;

// One display for the whole wake: it sets up the SPI bus and LVGL once, so a
// wake can draw more than one screen.
static DisplayManager& display(void) {
  static DisplayManager manager;
  return manager;
}

// Onboard sensor reading, shown when there's no forecast.
struct IndoorReading {
  bool valid;
  float temperatureC;
};

// The screen shows the next midday: today's until FORECAST_SWITCH_HOUR, then
// tomorrow's (so the bin night reminder shows collection day's weather).
// Both are fetched together and reused by later wakes (bin night, retries,
// PWR presses).
static const int FORECAST_SWITCH_HOUR = 14;
RTC_DATA_ATTR static weather::Midday cached_forecast[2] = {};
// After a failed forecast fetch, don't ask again before this time() value
// (an hour, or the server's Retry-After if longer), so refreshes in between
// (PWR presses, bin night) use the cache or the sensor instead.
RTC_DATA_ATTR static time_t weather_retry_at = 0;
static const int WEATHER_RETRY_S = 60 * 60;

static const char* reset_reason_name(esp_reset_reason_t reason) {
  switch (reason) {
    case ESP_RST_POWERON: return "power on";
    case ESP_RST_EXT: return "external pin";
    case ESP_RST_SW: return "software restart";
    case ESP_RST_PANIC: return "crash";
    case ESP_RST_INT_WDT: return "interrupt watchdog";
    case ESP_RST_TASK_WDT: return "task watchdog";
    case ESP_RST_WDT: return "other watchdog";
    case ESP_RST_DEEPSLEEP: return "deep sleep wake";
    case ESP_RST_BROWNOUT: return "brownout";
    case ESP_RST_SDIO: return "SDIO";
    case ESP_RST_USB: return "USB";
    case ESP_RST_JTAG: return "JTAG";
    case ESP_RST_EFUSE: return "eFuse error";
    case ESP_RST_PWR_GLITCH: return "power glitch";
    case ESP_RST_CPU_LOCKUP: return "CPU lockup";
    default: return "unknown";
  }
}

static void log_wakeup_cause(void) {
  const uint32_t causes = esp_sleep_get_wakeup_causes();
  if (causes & BIT(ESP_SLEEP_WAKEUP_EXT1)) {
    printf("Woke by the button\n");
  } else if (causes & BIT(ESP_SLEEP_WAKEUP_TIMER)) {
    printf("Woke from deep sleep (timer)\n");
  } else {
    printf("Cold boot or reset (%s)\n", reset_reason_name(esp_reset_reason()));
  }
}

static bool pwr_button_pressed(void) {
  return gpio_get_level(PWR_BUTTON_PIN) == 0;
}

// Lets a press of PWR wake the board from deep sleep. The XIAO also keeps the
// internal pull-up on while asleep, as a backup to its resistor (it doesn't
// hold on its own).
static void enable_button_wake(void) {
  if (button_wake_off) return;
  esp_sleep_enable_ext1_wakeup_io(1ULL << PWR_BUTTON_PIN, ESP_EXT1_WAKEUP_ANY_LOW);
#if PWR_BUTTON_INTERNAL_PULLUP
  esp_sleep_pd_config(ESP_PD_DOMAIN_RTC_PERIPH, ESP_PD_OPTION_ON);
  rtc_gpio_pullup_en(PWR_BUTTON_PIN);
  rtc_gpio_pulldown_dis(PWR_BUTTON_PIN);
#endif
}

// The system clock keeps running through deep sleep once it has been set by
// NTP. Before that it starts at 1970.
static bool clock_is_set(void) {
  return time(nullptr) > 1735689600;  // 2025-01-01
}

static Date local_date(time_t t) {
  struct tm local;
  localtime_r(&t, &local);
  return {local.tm_year + 1900, local.tm_mon + 1, local.tm_mday};
}

static Date local_today(void) { return local_date(time(nullptr)); }

// Year to resolve the Council's year-less dates against: the clock's year, or
// the firmware build year if the clock hasn't been set.
static int reference_year(void) {
  if (clock_is_set()) return local_today().year;
  return atoi(__DATE__ + strlen(__DATE__) - 4);  // "Mmm dd yyyy"
}

// The next WAKE_HOUR:WAKE_MINUTE local time after now, plus this board's own
// offset (up to an hour), so boards don't all call the Council site at once.
static time_t next_wake_time(void) {
  const time_t now = time(nullptr);
  struct tm wake;
  localtime_r(&now, &wake);
  wake.tm_hour = WAKE_HOUR;
  wake.tm_min = WAKE_MINUTE;
  wake.tm_sec = fetch_policy::boardOffsetSeconds();  // mktime carries it into minutes
  wake.tm_isdst = -1;
  time_t next = mktime(&wake);
  if (next <= now) {
    wake.tm_mday += 1;
    wake.tm_isdst = -1;
    next = mktime(&wake);
  }
  return next;
}

// Local time on a date. mktime normalises out-of-range days, so
// {y, m, d - 1} gives the day before.
static time_t local_time_on(const Date& date, int hour, int minute) {
  struct tm t = {};
  t.tm_year = date.year - 1900;
  t.tm_mon = date.month - 1;
  t.tm_mday = date.day;
  t.tm_hour = hour;
  t.tm_min = minute;
  t.tm_isdst = -1;
  return mktime(&t);
}

// BIN_NIGHT_HOUR on the evening before the next pickup.
static time_t bin_night_start(void) {
  const Date& p = last_schedule.pickup;
  return local_time_on({p.year, p.month, p.day - 1}, settings::get().binNightHour, 0);
}

// From BIN_NIGHT_HOUR the evening before a pickup until midnight.
static bool is_bin_night(void) {
  if (!clock_is_set() || !last_schedule.valid) return false;
  const time_t now = time(nullptr);
  return now >= bin_night_start() && now < local_time_on(last_schedule.pickup, 0, 0);
}

// When the refresh after this one should happen: just after midnight, or the
// bin night reminder if that comes first. After a failed refresh, retry
// sooner, a limited number of times.
static time_t schedule_next_refresh(bool refresh_ok) {
  const time_t now = time(nullptr);
  time_t next;
  if (clock_is_set()) {
    next = next_wake_time();
    if (last_schedule.valid) {
      const time_t bin_night = bin_night_start();
      if (bin_night > now && bin_night < next) next = bin_night;
    }
  } else {
    // Without the time of day, fall back to a fixed interval. time() still
    // counts up through deep sleep even when it hasn't been set.
    next = now + (time_t)settings::get().refreshIntervalHours * 60 * 60;
  }

  if (!refresh_ok && failed_refreshes <= MAX_RETRIES) {
    // Spread retries out by board too.
    const time_t retry = now + RETRY_INTERVAL_S + fetch_policy::boardOffsetSeconds() % 600;
    if (retry < next) {
      printf("Refresh failed (%d in a row); retrying in %d minutes\n", failed_refreshes,
             RETRY_INTERVAL_S / 60);
      next = retry;
    }
  }
  return next;
}

// Runs if a wake goes on too long. Sleeps as if the refresh had failed, so a
// retry is due when the board next wakes.
static void awake_cap_expired(void*) {
  printf("Awake for more than %d s: forcing deep sleep\n", MAX_AWAKE_S);
  config_service::stop();
  failed_refreshes++;
  next_refresh = time(nullptr) + RETRY_INTERVAL_S;
  enable_button_wake();
  esp_sleep_enable_timer_wakeup((uint64_t)RETRY_INTERVAL_S * 1000000ULL);
  esp_deep_sleep_start();
}

// Gives a long-running task, like a firmware download, more time before the
// awake time limit forces deep sleep.
static void extend_awake_cap(int seconds) {
  if (awake_cap_timer == nullptr) return;
  esp_timer_stop(awake_cap_timer);
  esp_timer_start_once(awake_cap_timer, (uint64_t)seconds * 1000000ULL);
}

static void start_awake_cap(void) {
  esp_timer_create_args_t args = {};
  args.callback = awake_cap_expired;
  args.name = "awake_cap";
  if (esp_timer_create(&args, &awake_cap_timer) == ESP_OK) {
    esp_timer_start_once(awake_cap_timer, (uint64_t)MAX_AWAKE_S * 1000000ULL);
  }
}

// Deep sleep turns off the USB port, so a sleeping board can't be flashed or
// monitored. While a computer is connected over USB, stay awake instead and
// sleep once it's unplugged. A USB charger or power bank doesn't count as
// connected, so battery behaviour is unchanged.
// Waits up to `ms` for a computer to be polling the USB port.
static bool usb_host_present(int ms) {
  for (int waited = 0; !usb_serial_jtag_is_connected(); waited += 100) {
    if (waited >= ms) return false;
    vTaskDelay(pdMS_TO_TICKS(100));
  }
  return true;
}

static void stay_awake_while_usb_connected(void) {
  if (!settings::get().stayAwakeOnUsb) return;
  // A reset from the computer (flashing, the serial monitor) can briefly drop
  // the USB connection while the firmware starts, and a quick refresh can
  // finish before the computer reconnects. After a reset or power on, give it
  // a few seconds; timer and PWR wakes, the normal case on battery, only need
  // a short check.
  const uint32_t causes = esp_sleep_get_wakeup_causes();
  const bool woke_from_sleep =
      causes & (BIT(ESP_SLEEP_WAKEUP_TIMER) | BIT(ESP_SLEEP_WAKEUP_EXT1));
  if (!usb_host_present(woke_from_sleep ? 300 : 3000)) return;
  // The config page channel may not have started if USB was down at boot.
  config_service::start();

  // Staying awake is intended here, so the awake time cap no longer applies.
  if (awake_cap_timer != nullptr) esp_timer_stop(awake_cap_timer);

  printf("Computer connected over USB: staying awake for flashing, logs and the config "
         "page. Unplug to sleep, or press the button to restart.\n");
  // Only act on a press that starts while awake, not one still held from
  // waking the board.
  bool armed = !pwr_button_pressed();
  while (usb_serial_jtag_is_connected()) {
    if (config_service::takeUpdateRequest()) {
      // Asked for by the config page, which shows each step. Development
      // builds can be updated this way too.
      auto event = [](const char* state, const char* version, int percent) {
        cJSON* json = cJSON_CreateObject();
        cJSON_AddStringToObject(json, "event", "update");
        cJSON_AddStringToObject(json, "state", state);
        if (version) cJSON_AddStringToObject(json, "version", version);
        if (strcmp(state, "downloading") == 0) cJSON_AddNumberToObject(json, "percent", percent);
        config_service::sendEvent(json);
      };
      printf("Checking for a firmware update...\n");
      event("checking", nullptr, 0);
      if (network::connect(WIFI_TIMEOUT_MS) == ESP_OK) {
        const esp_err_t err = ota::checkAndInstall(true, event);
        network::disconnect();
        if (err == ESP_OK) {
          printf("Update installed: restarting\n");
          event("restarting", nullptr, 0);
          vTaskDelay(pdMS_TO_TICKS(300));  // let the message reach the page
          esp_restart();
        }
        printf(err == ESP_ERR_NOT_FOUND ? "Firmware is up to date (%s)\n"
                                        : "Firmware update failed (running %s)\n",
               ota::currentVersion());
      } else {
        printf("Firmware update check failed: no Wi-Fi\n");
        event("failed", "no Wi-Fi connection", 0);
      }
    }
    if (!pwr_button_pressed()) {
      armed = true;
    } else if (armed) {
      printf("PWR pressed: restarting\n");
      esp_restart();
    }
    vTaskDelay(pdMS_TO_TICKS(100));
  }
}

static void enter_deep_sleep(void) {
  const time_t now = time(nullptr);
  int64_t sleep_s = next_refresh > now ? next_refresh - now : 60;
  if (last_battery_mv > 0 && last_battery_mv < BATTERY_WATCH_MV &&
      sleep_s > BATTERY_WATCH_INTERVAL_S) {
    sleep_s = BATTERY_WATCH_INTERVAL_S;
  }
  // A press of PWR wakes the board, which restarts the firmware and runs a
  // full refresh. Wait for release first so a held button doesn't wake it
  // straight back up.
  while (pwr_button_pressed()) {
    vTaskDelay(pdMS_TO_TICKS(50));
  }
  enable_button_wake();

  printf("Awake for %lld ms; deep sleeping for %lld minutes%s\n", esp_timer_get_time() / 1000,
         sleep_s / 60, button_wake_off ? " (PWR button wake off)" : "");
  config_service::stop();
  // A clock that runs fast in deep sleep also ends the sleep early, so
  // stretch the sleep by the measured drift to wake on time.
  const double sleep_us = sleep_s * 1e6 * (1.0 + clock_drift);
  esp_sleep_enable_timer_wakeup((uint64_t)sleep_us);
  esp_deep_sleep_start();
}

// Reads the battery and updates battery_low (shown on screen as the low
// battery icon and a sleepy Binny), with 5% hysteresis so it doesn't
// flip back and forth around the threshold. Returns the charge, or -1, and
// sets millivolts (0 if the read failed).
static int check_battery(int& millivolts) {
  float volts = 0;
  millivolts = 0;
  if (battery::readVoltage(volts) != ESP_OK) {
    printf("Failed to read the battery voltage\n");
    return -1;
  }
  millivolts = (int)lroundf(volts * 1000);
  last_battery_mv = millivolts;
  const int percent = battery::percentFromVoltage(volts);
  if (percent < settings::get().lowBatteryPercent) {
    battery_low = true;
  } else if (percent > settings::get().lowBatteryPercent + 5) {
    battery_low = false;
  }
  printf("Battery: %.2f V, %d %%%s\n", volts, percent, battery_low ? " (low)" : "");
  if (clock_is_set()) stats::recordBattery(local_today(), millivolts, percent);
  return percent;
}

// For boards that can't switch themselves off: with the battery nearly flat,
// leaves the charge screen up and deep sleeps, waking every few hours for a
// moment (no Wi-Fi, no redraw) to see whether it's being charged. A charging
// cell soon reads above BATTERY_WATCH_MV, and then the board carries on as
// normal. The cell's own protection circuit is the last line of defence.
static void sleep_while_battery_flat(int millivolts) {
  const int resume_mv = charge_screen_up ? BATTERY_WATCH_MV : BATTERY_CUTOFF_MV;
  if (millivolts >= resume_mv) {
    if (charge_screen_up) printf("Battery charging: carrying on\n");
    charge_screen_up = false;
    return;
  }
  if (usb_serial_jtag_is_connected()) {
    printf("Battery flat, but a computer is connected: carrying on while it charges\n");
    charge_screen_up = false;
    return;
  }
  if (!charge_screen_up) {
    printf("Battery at %.2f V, below %.2f V: showing the charge screen\n", millivolts / 1000.0,
           BATTERY_CUTOFF_MV / 1000.0);
    if (display().showChargeScreen() != ESP_OK) {
      printf("Failed to update the display\n");
    }
    charge_screen_up = true;
    setup_screen_up = false;  // it replaced the setup screen, if that was up
  }
  if (clock_is_set()) {
    stats::endWake(local_today(), (uint32_t)(esp_timer_get_time() / 1000), false);
  }
  while (pwr_button_pressed()) {
    vTaskDelay(pdMS_TO_TICKS(50));
  }
  printf("Battery flat: sleeping for %d hours\n", FLAT_RECHECK_INTERVAL_S / 3600);
  config_service::stop();
  enable_button_wake();
  esp_sleep_enable_timer_wakeup((uint64_t)FLAT_RECHECK_INTERVAL_S * 1000000ULL);
  esp_deep_sleep_start();
}

// With the battery nearly flat, leaves a "charge me" screen up and switches
// the board off completely by releasing the battery hold. Only the PWR button
// or plugging in USB turns it back on. On USB power the board keeps running
// after the release; then it re-latches the hold and carries on as normal.
// Boards without a battery hold sleep instead (see sleep_while_battery_flat).
static void power_off_if_battery_flat(int millivolts) {
  if (millivolts <= 0) return;
  if (!board_power::canSwitchOff()) {
    sleep_while_battery_flat(millivolts);
    return;
  }
  if (millivolts >= BATTERY_CUTOFF_MV) return;
  printf("Battery at %.2f V, below %.2f V: showing the charge screen and switching off\n",
         millivolts / 1000.0, BATTERY_CUTOFF_MV / 1000.0);
  if (display().showChargeScreen() != ESP_OK) {
    printf("Failed to update the display\n");
  }
  if (clock_is_set()) {
    stats::endWake(local_today(), (uint32_t)(esp_timer_get_time() / 1000), true);
  }
  // Wait for PWR to be released: while it's held, it keeps the board on.
  while (pwr_button_pressed()) {
    vTaskDelay(pdMS_TO_TICKS(50));
  }
  fflush(stdout);
  board_power::setBatteryHold(false);
  vTaskDelay(pdMS_TO_TICKS(2000));
  // Still running, so the board is on USB power.
  board_power::setBatteryHold(true);
  printf("Still powered, so USB must be connected: carrying on while it charges\n");
}

// Onboard SHTC3 sensor (Waveshare board only). Read straight after waking, before Wi-Fi and the
// display warm the board.
static IndoorReading read_sensor(void) {
  IndoorReading reading = {};
#if !BOARD_HAS_INDOOR_SENSOR
  return reading;  // no sensor on this board
#endif
  float humidity_pct;
  if (shtc3::read(reading.temperatureC, humidity_pct) == ESP_OK) {
    reading.valid = true;
    reading.temperatureC += settings::get().temperatureOffsetC;
    printf("Sensor: %.1f C, %.1f %%\n", reading.temperatureC, humidity_pct);
  } else {
    printf("Failed to read the temperature and humidity sensor\n");
  }
  return reading;
}

// The midday forecast to show (see FORECAST_SWITCH_HOUR), from the cache if
// it has it.
static weather::Midday cached_midday(void) {
  if (!clock_is_set()) return {};
  time_t t = time(nullptr);
  struct tm local;
  localtime_r(&t, &local);
  if (local.tm_hour >= FORECAST_SWITCH_HOUR) t += 24 * 60 * 60;
  const Date wanted = local_date(t);
  for (const auto& day : cached_forecast) {
    if (day.valid && day.date == wanted) return day;
  }
  return {};
}

// The forecast needs turning on and a location.
static bool wants_forecast(void) {
  return settings::get().useOnlineWeather && settings::hasLocation(settings::get());
}

// The forecast to show: from the cache when it covers the right day (one
// fetch covers today and tomorrow), so it's normally fetched once a day.
// Sets `reached` when the weather server answered.
static weather::Midday fetch_weather(bool& reached) {
  reached = false;
  weather::Midday midday = cached_midday();
  if (midday.valid) return midday;
  const time_t now = time(nullptr);
  if (clock_is_set() && weather_retry_at > now) {
    printf("Forecast fetch failed recently; not asking again for %lld minutes\n",
           (long long)(weather_retry_at - now) / 60);
    return {};
  }
  weather::Midday days[2];
  https::Response response;
  const esp_err_t err =
      weather::fetchMidday(settings::get().latitude, settings::get().longitude, days, &response);
  reached = response.status != 0;
  if (err != ESP_OK) {
    const int wait = response.retryAfterS > WEATHER_RETRY_S ? response.retryAfterS : WEATHER_RETRY_S;
    weather_retry_at = time(nullptr) + wait;
    printf("Failed to fetch the weather (HTTP %d); next try in %d minutes at the earliest\n",
           response.status, wait / 60);
    return {};
  }
  weather_retry_at = 0;
  for (const auto& day : days) {
    if (day.valid) {
      printf("Forecast for %04d-%02d-%02d 12:00: %.1f C, %s\n", day.date.year, day.date.month,
             day.date.day, day.temperatureC, skyName(day.sky));
    }
  }
  if (!clock_is_set()) return days[0];
  cached_forecast[0] = days[0];
  cached_forecast[1] = days[1];
  return cached_midday();
}

// Fetches the schedule and works out the next pickup day and which bins go out.
static bool fetch_schedule(Schedule& schedule, https::Response* response) {
  std::vector<CollectionDay> days;
  if (!auckland_council::fetchCollectionDays(settings::get().councilAddressId, reference_year(), days,
                                             response)) {
    printf("Failed to fetch collection dates for address ID %s\n", settings::get().councilAddressId);
    return false;
  }

  Date next = days.front().date;
  for (const auto& day : days) {
    if (day.date < next) next = day.date;
  }

  schedule = {};
  schedule.valid = true;
  schedule.pickup = next;
  for (const auto& day : days) {
    if (!(day.date == next)) continue;
    switch (day.type) {
      case BinType::Rubbish: schedule.rubbish = true; break;
      case BinType::Recycling: schedule.recycling = true; break;
      case BinType::FoodScraps: schedule.foodScraps = true; break;
      case BinType::Garden: break;  // the Council page doesn't list it
    }
  }
  printf("Next pickup %04d-%02d-%02d: rubbish %d, recycling %d, food scraps %d\n", next.year,
         next.month, next.day, schedule.rubbish, schedule.recycling, schedule.foodScraps);
  return true;
}

// Whether the schedule shown may be out of date: the pickup day has passed,
// or the last successful fetch was more than STALE_AFTER_S ago. Without a set
// clock neither can be checked, so it counts as stale unless it was fetched
// since power on.
static bool schedule_is_stale(void) {
  if (!last_schedule.valid) return false;
  if (!clock_is_set()) return !fetched_since_power_on;
  if (last_schedule.pickup < local_today()) return true;
  // A fetch made before the clock was set has no usable timestamp; rely on
  // the pickup date check above.
  const time_t fetched = last_schedule.fetchedAt;
  return fetched > 1735689600 && time(nullptr) - fetched > STALE_AFTER_S;
}

// Redraws the screen.
static void refresh_display(bool online, const weather::Midday& forecast,
                            const IndoorReading& indoor) {
  if (!last_schedule.valid) {
    printf("No schedule yet; leaving the display unchanged\n");
    return;
  }

  BinScreenData data;
  data.pickup = last_schedule.pickup;
  // TODAY and TONIGHT can't be trusted from out-of-date data.
  data.isStale = schedule_is_stale();
  data.isToday = !data.isStale && clock_is_set() && local_today() == last_schedule.pickup;
  data.isTonight = !data.isStale && !data.isToday && is_bin_night();
  if (data.isStale) printf("Schedule may be out of date\n");
  data.rubbish = last_schedule.rubbish;
  data.recycling = last_schedule.recycling;
  data.foodScraps = last_schedule.foodScraps;
  data.wifiConnected = online;
  data.batteryLow = battery_low;
  // Advances by one each night, so the mascot's face varies day to day.
  data.dayNumber = clock_is_set() ? (int)(time(nullptr) / 86400) : 0;
  if (forecast.valid && forecast.sky != Sky::Unknown) {
    data.sky = forecast.sky;
    data.hasTemperature = true;
    data.temperatureC = (int)lroundf(forecast.temperatureC);
  } else if (indoor.valid) {
    data.hasTemperature = true;
    data.temperatureC = (int)lroundf(indoor.temperatureC);
  }

  if (display().show(data) != ESP_OK) {
    printf("Failed to update the display\n");
  }
}

// Checks for and installs a firmware update, at most once every
// UPDATE_CHECK_INTERVAL_S. Must be called while online. Restarts into the new
// firmware if one was installed.
static void maybe_update_firmware(int battery_pct) {
  if (!settings::get().autoUpdate) return;
  const time_t now = time(nullptr);
  if (last_update_check != 0 && now - last_update_check < UPDATE_CHECK_INTERVAL_S &&
      now >= last_update_check) {
    return;
  }
  if (battery_pct >= 0 && battery_pct < UPDATE_MIN_BATTERY_PERCENT) {
    printf("Battery at %d%%: skipping the firmware update check\n", battery_pct);
    return;
  }
  last_update_check = now;
  extend_awake_cap(UPDATE_MAX_AWAKE_S);
  if (ota::checkAndInstall(false) == ESP_OK) {
    network::disconnect();
    printf("Firmware update installed: restarting\n");
    esp_restart();
  }
  extend_awake_cap(MAX_AWAKE_S);
}

// Reads the sensor, goes online for the clock, weather and schedule, and
// redraws the screen.
// The chosen theme is downloaded the first time it's needed (see
// theme_store.h). If that fails, the default theme is drawn and the download
// isn't tried again for a while, unless a different theme is chosen.
RTC_DATA_ATTR static time_t theme_retry_at = 0;
RTC_DATA_ATTR static char theme_retry_key[16] = "";
static const int THEME_RETRY_S = 6 * 60 * 60;

static void maybe_download_theme() {
  const char* key = settings::get().theme;
  const time_t now = time(nullptr);
  if (strcmp(theme_retry_key, key) == 0 && theme_retry_at > now) return;
  if (theme_store::ensure(key) == ESP_OK) {
    theme_retry_at = 0;
    theme_retry_key[0] = '\0';
  } else {
    theme_retry_at = now + THEME_RETRY_S;
    strlcpy(theme_retry_key, key, sizeof(theme_retry_key));
    printf("Drawing the default theme; trying the download again in %d hours\n", THEME_RETRY_S / 3600);
  }
}

static void full_refresh(int battery_pct) {
  // Time each phase for the log, to see where a wake's time (and battery)
  // goes.
  int64_t mark = esp_timer_get_time();
  auto lap = [&mark]() {
    const int64_t now = esp_timer_get_time();
    const int ms = (int)((now - mark) / 1000);
    mark = now;
    return ms;
  };
  int wifi_ms = 0, clock_ms = 0, weather_ms = 0, schedule_ms = 0, update_ms = 0, theme_ms = 0;
  // Set when the schedule wasn't fetched on purpose (already fetched today, or
  // the Council site is refusing requests), so there's nothing to retry.
  bool no_retry = false;

  const IndoorReading sensor = read_sensor();
  weather::Midday forecast;

  // Wi-Fi is only on for as long as the fetches take.
  lap();
  const bool online = network::connect(WIFI_TIMEOUT_MS) == ESP_OK;
  wifi_ms = lap();
  bool fetched = false;
  if (online) {
    if (clock_is_set()) stats::recordWifi(local_today(), network::lastConnectMs());
    // Log how far the clock drifted since the last sync, to judge whether
    // syncing on every wake is needed.
    const bool had_clock = clock_is_set();
    struct timeval before;
    gettimeofday(&before, nullptr);
    const int64_t before_us = esp_timer_get_time();
    if (network::syncTime(NTP_TIMEOUT_MS) != ESP_OK) {
      printf("Failed to sync the clock\n");
    } else if (had_clock) {
      struct timeval after;
      gettimeofday(&after, nullptr);
      const int64_t expected_us = (int64_t)before.tv_sec * 1000000 + before.tv_usec +
                                  (esp_timer_get_time() - before_us);
      const int64_t actual_us = (int64_t)after.tv_sec * 1000000 + after.tv_usec;
      const double correction_s = (actual_us - expected_us) / 1e6;
      printf("Clock corrected by %+.2f s\n", correction_s);
      // Only measure over a long gap (mostly deep sleep), so the result is
      // the sleep clock's error and isn't swamped by NTP's own precision.
      const double elapsed_s = (double)after.tv_sec - last_clock_sync;
      if (last_clock_sync != 0 && elapsed_s > 6 * 60 * 60) {
        const double drift = -correction_s / elapsed_s;  // positive: the clock ran fast
        if (fabs(drift) < 0.02) {
          clock_drift = (float)drift;
          storage::save(CLOCK_DRIFT_KEY, &clock_drift, sizeof(clock_drift));
          printf("Sleep clock drift: %+.0f ppm\n", drift * 1e6);
        }
      }
    }
    if (clock_is_set()) last_clock_sync = time(nullptr);
    clock_ms = lap();
    bool weather_reached = false;
    if (wants_forecast()) {
      forecast = fetch_weather(weather_reached);
    }
    weather_ms = lap();
    // The Council site is asked at most once a day when all is well (see
    // fetch_policy). New firmware always checks, to prove it can.
    const Date today = clock_is_set() ? local_today() : Date{};
    const char* address = settings::get().councilAddressId;
    Schedule schedule;
    bool council_answered = false;
    if (fetch_policy::shouldFetch(today, address, last_schedule.valid ? last_schedule.fetchedAt : 0,
                                  last_schedule.pickup, ota::isPendingVerify())) {
      https::Response response;
      fetched = fetch_schedule(schedule, &response);
      fetch_policy::recordAttempt(today, address, response.status, response.retryAfterS);
      const bool refused = fetch_policy::isRefusal(response.status);
      if (clock_is_set()) stats::recordCouncilRequest(today, refused);
      // Any answer other than a page without dates (which may be this
      // firmware's parser) proves Wi-Fi, DNS and TLS work.
      council_answered = response.status != 0 && response.status != 200;
      no_retry = !fetched && (refused || response.retryAfterS > 0);
    } else {
      no_retry = true;
    }
    schedule_ms = lap();
    // New firmware is kept once it has shown it works: it fetched the
    // schedule, or a server answered when the Council site refused it or
    // wasn't asked. Otherwise the previous version is restored on the next
    // restart. A refusal from the Council shouldn't roll back a good update.
    if (fetched || council_answered || (no_retry && weather_reached)) {
      ota::markHealthy();
    }
    if (fetched) {
      maybe_update_firmware(battery_pct);
      update_ms = lap();
      schedule.fetchedAt = time(nullptr);
      last_schedule = schedule;
      fetched_since_power_on = true;
      if (storage::save(SCHEDULE_KEY, &last_schedule, sizeof(last_schedule)) != ESP_OK) {
        printf("Failed to save the schedule to flash\n");
      }
    } else if (last_schedule.valid) {
      printf("Using the last fetched schedule\n");
    }
    lap();
    maybe_download_theme();
    theme_ms = lap();
    network::disconnect();
  } else {
    printf("Offline; using the last fetched schedule if there is one\n");
  }

  if (clock_is_set()) {
    const Date today = local_today();
    printf("Today is %04d-%02d-%02d\n", today.year, today.month, today.day);
  }

  // Offline, or the fetch failed: a forecast fetched earlier may still cover
  // the right day.
  if (!forecast.valid && wants_forecast()) forecast = cached_midday();

  lap();
  refresh_display(online, forecast, sensor);
  const int display_ms = lap();
  printf("Timing (ms): Wi-Fi %d, clock %d, weather %d, schedule %d, update check %d, theme %d, display %d\n",
         wifi_ms, clock_ms, weather_ms, schedule_ms, update_ms, theme_ms, display_ms);

  if (!fetched && ota::isPendingVerify()) {
    printf("New firmware %s couldn't fetch the schedule; the previous version will be "
           "restored on the next restart\n", ota::currentVersion());
  }
  const bool ok = fetched || no_retry;
  failed_refreshes = ok ? 0 : failed_refreshes + 1;
  next_refresh = schedule_next_refresh(ok);
  struct tm next;
  localtime_r(&next_refresh, &next);
  printf("Next refresh at %04d-%02d-%02d %02d:%02d\n", next.tm_year + 1900, next.tm_mon + 1,
         next.tm_mday, next.tm_hour, next.tm_min);
}

// For a wake that isn't the timer: whether it came too soon after the last
// redraw to be worth another (see QUICK_WAKE_S), so the board should go
// straight back to sleep. Power on, a held PWR button and a computer that
// keeps the board awake (flashing, the config page) always get a refresh.
static bool check_quick_wake(bool button_wake) {
  const esp_reset_reason_t reason = esp_reset_reason();
  const time_t now = time(nullptr);
  const bool soon = reason != ESP_RST_POWERON && clock_is_set() && last_redraw > 0 &&
                    now >= last_redraw && now - last_redraw < QUICK_WAKE_S;
  if (!soon || (button_wake && pwr_button_pressed())) {
    quick_wakes = quick_button_wakes = 0;
    return false;
  }
  // Waiting for USB also lets a computer see the log of a quick wake.
  if (usb_host_present(1500) && settings::get().stayAwakeOnUsb) {
    quick_wakes = quick_button_wakes = 0;
    return false;
  }
  quick_wakes++;
  printf("Quick wake %d in a row, %lld s after the last redraw (%s, PWR %s): back to sleep\n",
         quick_wakes, (long long)(now - last_redraw),
         button_wake ? "PWR button wake" : reset_reason_name(reason),
         pwr_button_pressed() ? "held" : "released");
  if (button_wake && ++quick_button_wakes >= QUICK_BUTTON_WAKES_MAX && !button_wake_off) {
    button_wake_off = true;
    printf("PWR keeps waking the board without being held: button wake off until the next "
           "timer wake\n");
  }
  return true;
}

extern "C" void app_main(void) {
  // The version comes from `git describe` at build time: the release tag
  // (e.g. v1.0.0) for release builds, otherwise a commit hash.
  printf("ESP32-C6 ePaper tracker %s booting...\n", esp_app_get_description()->version);
  log_wakeup_cause();
  start_awake_cap();

  // Latch the battery power hold first, so the board stays on when running
  // from battery even if nothing else below succeeds.
  if (board_power::init() != ESP_OK) {
    printf("Board power init failed\n");
  }

  setenv("TZ", TIMEZONE, 1);
  tzset();

  if (storage::init() != ESP_OK) {
    printf("Flash storage init failed\n");
  }
  settings::load();
  holidays::load();
  theme_store::init();
  config_service::start();
  // RTC memory is cleared by power loss and reflashing; fall back to the
  // copies in flash.
  if (clock_drift == 0) {
    storage::load(CLOCK_DRIFT_KEY, &clock_drift, sizeof(clock_drift));
  }
  if (!last_schedule.valid) {
    Schedule saved;
    if (storage::load(SCHEDULE_KEY, &saved, sizeof(saved)) == ESP_OK && saved.valid) {
      last_schedule = saved;
      printf("Loaded the last schedule from flash (pickup %04d-%02d-%02d)\n", saved.pickup.year,
             saved.pickup.month, saved.pickup.day);
    }
  }

  gpio_config_t button = {};
  button.pin_bit_mask = 1ULL << PWR_BUTTON_PIN;
  button.mode = GPIO_MODE_INPUT;
  // Both boards have a pull-up resistor; the XIAO also turns on the internal one.
  button.pull_up_en = PWR_BUTTON_INTERNAL_PULLUP ? GPIO_PULLUP_ENABLE : GPIO_PULLUP_DISABLE;
  gpio_config(&button);

  int battery_mv = 0;
  const int battery_pct = check_battery(battery_mv);
  power_off_if_battery_flat(battery_mv);

  // A timer wake before the refresh is due only reads the battery (the hourly
  // checks near empty, above). Any other wake (PWR button, power on, reset,
  // flashing) refreshes, unless it's a quick wake (see QUICK_WAKE_S).
  const uint32_t causes = esp_sleep_get_wakeup_causes();
  const bool timer_wake = causes & BIT(ESP_SLEEP_WAKEUP_TIMER);
  const bool button_wake = causes & BIT(ESP_SLEEP_WAKEUP_EXT1);
  if (timer_wake) {
    quick_wakes = quick_button_wakes = 0;
    button_wake_off = false;
  } else if (check_quick_wake(button_wake)) {
    if (clock_is_set()) stats::endWake(local_today(), (uint32_t)(esp_timer_get_time() / 1000), false);
    enter_deep_sleep();
  }

  bool refreshed = false;
  if (!settings::isConfigured(settings::get())) {
    // Nothing to fetch until it's set up on the config page, which restarts
    // the board. Keep the setup screen up and check the battery daily.
    printf("Not set up yet: no Wi-Fi network or Council address. Showing the setup screen.\n");
    if (!timer_wake || !setup_screen_up) {
      if (display().showSetupScreen() == ESP_OK) {
        setup_screen_up = true;
        last_redraw = time(nullptr);
      } else {
        printf("Failed to update the display\n");
      }
    }
    next_refresh = time(nullptr) + 24 * 60 * 60;
  } else if (!timer_wake || time(nullptr) >= next_refresh) {
    setup_screen_up = false;
    full_refresh(battery_pct);
    refreshed = true;
    last_redraw = time(nullptr);
  }

  // Log this wake's working time, before any time spent staying awake for a
  // computer.
  if (clock_is_set()) {
    stats::endWake(local_today(), (uint32_t)(esp_timer_get_time() / 1000), refreshed);
  }
  stay_awake_while_usb_connected();
  enter_deep_sleep();
}
