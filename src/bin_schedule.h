#pragma once

#include <cstdint>

#include "collection_types.h"

// Works out pickups from rules the user sets up (each bin's interval and one
// of its pickup days) and a list of public holidays. Plain C++ with no
// ESP-IDF dependencies, so tests/bin_schedule_test.cpp runs it on a computer.

// What a public holiday does to a pickup.
enum class HolidayRule : uint8_t {
  None = 0,       // nothing: pickups go ahead on holidays
  NextDay = 1,    // a pickup that falls on a holiday moves to the next day
                  // (Auckland Council's rule)
  ShiftWeek = 2,  // a weekday holiday moves the rest of that week's pickups
                  // one day later
};
constexpr int HOLIDAY_RULE_COUNT = 3;

struct BinRule {
  uint8_t everyWeeks = 0;  // 0: this bin isn't collected
  int32_t firstDay = 0;    // one regular pickup, as days since 1970, before any holiday moves it
};
constexpr int MAX_EVERY_WEEKS = 8;

struct NextPickup {
  bool valid = false;  // false when no bin is collected
  Date date;
  bool bins[BIN_TYPE_COUNT] = {};  // which bins go out, by BinType
};

namespace bin_schedule {

// The day a regular pickup actually happens on. `holidays` are days since
// 1970, sorted.
int32_t actualDay(int32_t regular, HolidayRule rule, const int32_t* holidays, int count);

// The first pickup on or after `today`, and which bins go out then.
NextPickup next(int32_t today, const BinRule (&rules)[BIN_TYPE_COUNT], HolidayRule rule,
                const int32_t* holidays, int count);

}  // namespace bin_schedule
