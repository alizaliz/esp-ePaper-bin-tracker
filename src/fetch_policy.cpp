#include "fetch_policy.h"

#include <cstdint>
#include <cstdio>

#include "esp_mac.h"
#include "storage.h"

namespace fetch_policy {
namespace {

// Attempts allowed in a day, counting retries, PWR presses and restarts. A
// normal day needs one. Kept in flash, so resets can't get round it.
constexpr int MAX_ATTEMPTS_PER_DAY = 4;
// After a refusal, wait this many days before asking again, doubling with
// each refusal in a row up to the maximum.
constexpr int FIRST_BACKOFF_DAYS = 1;
constexpr int MAX_BACKOFF_DAYS = 7;
// Wide enough to spread boards out, short enough that the screen still
// changes over soon after midnight.
constexpr int OFFSET_RANGE_S = 60 * 60;

// Flash key. Change it if State's layout changes.
constexpr const char* KEY = "council_v1";

struct State {
  int32_t year, month, day;  // the day `attempts` counts
  int32_t attempts;
  int32_t refusals;          // in a row
  int64_t blockedUntil;      // time() value; 0 if not backing off
  uint32_t addressHash;      // the address last fetched successfully
};

uint32_t hash(const uint8_t* data, size_t len, uint32_t h = 2166136261u) {  // FNV-1a
  for (size_t i = 0; i < len; ++i) h = (h ^ data[i]) * 16777619u;
  return h;
}

uint32_t hashText(const char* text) {
  uint32_t h = 2166136261u;
  for (; *text; ++text) h = (h ^ (uint8_t)*text) * 16777619u;
  return h;
}

State load() {
  State s = {};
  if (storage::load(KEY, &s, sizeof(s)) != ESP_OK) s = {};
  return s;
}

bool sameDay(const State& s, const Date& d) {
  return s.year == d.year && s.month == d.month && s.day == d.day;
}

Date localDate(time_t t) {
  struct tm local;
  localtime_r(&t, &local);
  return {local.tm_year + 1900, local.tm_mon + 1, local.tm_mday};
}

void printTime(const char* prefix, time_t t) {
  struct tm local;
  localtime_r(&t, &local);
  printf("%s %04d-%02d-%02d %02d:%02d\n", prefix, local.tm_year + 1900, local.tm_mon + 1,
         local.tm_mday, local.tm_hour, local.tm_min);
}

}  // namespace

int boardOffsetSeconds() {
  static int offset = -1;
  if (offset < 0) {
    uint8_t mac[6] = {};
    esp_efuse_mac_get_default(mac);
    offset = (int)(hash(mac, sizeof(mac)) % OFFSET_RANGE_S);
  }
  return offset;
}

bool isRefusal(int http_status) {
  return http_status == 403 || http_status == 406 || http_status == 429;
}

bool shouldFetch(const Date& today, const char* address, time_t fetched_at, const Date& pickup,
                 bool must_check) {
  const State s = load();
  const time_t now = time(nullptr);
  if (s.blockedUntil > now) {
    printTime("The Council site refused recent requests; not asking again until",
              (time_t)s.blockedUntil);
    return false;
  }
  if (sameDay(s, today) && s.attempts >= MAX_ATTEMPTS_PER_DAY) {
    printf("Already asked the Council site %d times today; trying again tomorrow\n",
           (int)s.attempts);
    return false;
  }
  const bool same_address = s.addressHash == hashText(address);
  if (!must_check && same_address && fetched_at > 0 && localDate(fetched_at) == today &&
      !(pickup < today)) {
    printf("Schedule already fetched today; not asking the Council site again\n");
    return false;
  }
  return true;
}

void recordAttempt(const Date& today, const char* address, int http_status, int retry_after_s) {
  State s = load();
  if (!sameDay(s, today)) {
    s.year = today.year;
    s.month = today.month;
    s.day = today.day;
    s.attempts = 0;
  }
  s.attempts++;
  if (isRefusal(http_status)) {
    s.refusals++;
    int days = FIRST_BACKOFF_DAYS;
    for (int i = 1; i < s.refusals && days < MAX_BACKOFF_DAYS; ++i) days *= 2;
    if (days > MAX_BACKOFF_DAYS) days = MAX_BACKOFF_DAYS;
    // A little under whole days, so the board's usual nightly slot falls
    // just after it.
    s.blockedUntil = (int64_t)time(nullptr) + (int64_t)days * 24 * 60 * 60 - 2 * 60 * 60;
    if (retry_after_s <= 0) {
      printf("The Council site refused the request (HTTP %d, %d in a row): backing off for %d "
             "day%s\n", http_status, (int)s.refusals, days, days == 1 ? "" : "s");
    }
  }
  if (http_status != 200 && retry_after_s > 0) {
    const int64_t wait = retry_after_s < MAX_BACKOFF_DAYS * 24 * 60 * 60
                             ? retry_after_s : (int64_t)MAX_BACKOFF_DAYS * 24 * 60 * 60;
    s.blockedUntil = (int64_t)time(nullptr) + wait;
    printf("The Council site asked to wait %d s before trying again (HTTP %d)\n", (int)wait,
           http_status);
  } else if (http_status == 200) {
    s.refusals = 0;
    s.blockedUntil = 0;
    s.addressHash = hashText(address);
  }
  storage::save(KEY, &s, sizeof(s));
}

}  // namespace fetch_policy
