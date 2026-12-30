#include "bin_schedule.h"

#include <algorithm>

namespace bin_schedule {
namespace {

bool isHoliday(int32_t day, const int32_t* holidays, int count) {
  return std::binary_search(holidays, holidays + count, day);
}

// Monday = 0 ... Sunday = 6. 1970-01-01 was a Thursday.
int weekday(int32_t day) { return static_cast<int>(((day + 3) % 7 + 7) % 7); }

// Floor division, for days before firstDay.
int32_t floorDiv(int32_t a, int32_t b) { return a / b - ((a % b != 0) && ((a < 0) != (b < 0)) ? 1 : 0); }

}  // namespace

int32_t actualDay(int32_t regular, HolidayRule rule, const int32_t* holidays, int count) {
  switch (rule) {
    case HolidayRule::None:
      return regular;
    case HolidayRule::NextDay: {
      int32_t day = regular;
      for (int i = 0; i < 7 && isHoliday(day, holidays, count); ++i) ++day;
      return day;
    }
    case HolidayRule::ShiftWeek: {
      // Each weekday holiday from the Monday up to the pickup moves it a day.
      // A move can reach another holiday (Christmas then Boxing Day), so
      // count again until it settles.
      const int32_t monday = regular - weekday(regular);
      int32_t day = regular;
      for (int pass = 0; pass < 7; ++pass) {
        int shift = 0;
        for (int32_t d = monday; d <= day; ++d) {
          if (weekday(d) < 5 && isHoliday(d, holidays, count)) ++shift;
        }
        if (regular + shift == day) break;
        day = regular + shift;
      }
      return day;
    }
  }
  return regular;
}

NextPickup next(int32_t today, const BinRule (&rules)[BIN_TYPE_COUNT], HolidayRule rule,
                const int32_t* holidays, int count) {
  int32_t when[BIN_TYPE_COUNT];
  int32_t soonest = INT32_MAX;
  for (int i = 0; i < BIN_TYPE_COUNT; ++i) {
    when[i] = INT32_MAX;
    const BinRule& r = rules[i];
    if (r.everyWeeks == 0 || r.everyWeeks > MAX_EVERY_WEEKS) continue;
    const int32_t period = 7 * r.everyWeeks;
    // Start a week back: a holiday can push last week's pickup into today.
    int32_t regular = r.firstDay + floorDiv(today - 7 - r.firstDay, period) * period;
    for (int step = 0; step < 4; ++step, regular += period) {
      const int32_t day = actualDay(regular, rule, holidays, count);
      if (day >= today) {
        when[i] = day;
        break;
      }
    }
    soonest = std::min(soonest, when[i]);
  }

  NextPickup out;
  if (soonest == INT32_MAX) return out;
  out.valid = true;
  out.date = dateFromDays(soonest);
  for (int i = 0; i < BIN_TYPE_COUNT; ++i) out.bins[i] = when[i] == soonest;
  return out;
}

}  // namespace bin_schedule
