// Tests for src/bin_schedule.cpp. Plain C++, run on a computer: tests/run.sh

#include <cstdio>
#include <vector>

#include "bin_schedule.h"

namespace {

int failures = 0;

#define CHECK(cond)                                          \
  do {                                                       \
    if (!(cond)) {                                           \
      printf("FAIL %s:%d: %s\n", __FILE__, __LINE__, #cond); \
      ++failures;                                            \
    }                                                        \
  } while (0)

int D(int y, int m, int d) { return daysFromDate(Date{y, m, d}); }

bool same(const Date& a, int y, int m, int d) { return a == Date{y, m, d}; }

// NZ public holidays for 2027 as date.nager.at gives them (observed dates),
// Auckland Anniversary included.
const std::vector<int32_t> NZ_2027 = {
    D(2027, 1, 1),  D(2027, 1, 4),  D(2027, 2, 1),  D(2027, 2, 8),   D(2027, 3, 26), D(2027, 3, 29),
    D(2027, 4, 26), D(2027, 6, 7),  D(2027, 6, 25), D(2027, 10, 25), D(2027, 12, 27), D(2027, 12, 28),
};

void testDates() {
  CHECK(D(1970, 1, 1) == 0);
  CHECK(D(2027, 1, 1) == 20819);
  CHECK(D(2000, 3, 1) - D(2000, 2, 28) == 2);  // 2000 was a leap year
  CHECK(D(2100, 3, 1) - D(2100, 2, 28) == 1);  // 2100 isn't
  for (int day = D(1999, 1, 1); day < D(2101, 1, 1); ++day) {
    if (daysFromDate(dateFromDays(day)) != day) {
      CHECK(false);
      break;
    }
  }
  CHECK(dayOfWeek(dateFromDays(0)) == 4);  // a Thursday
}

void testRegular() {
  BinRule rules[BIN_TYPE_COUNT] = {};
  rules[0] = {1, D(2027, 1, 7)};  // rubbish every Thursday
  rules[1] = {2, D(2027, 1, 14)}; // recycling every other Thursday
  rules[2] = {1, D(2027, 1, 7)};  // food scraps every Thursday

  NextPickup p = bin_schedule::next(D(2027, 3, 1), rules, HolidayRule::None, nullptr, 0);
  CHECK(p.valid && same(p.date, 2027, 3, 4));
  CHECK(p.bins[0] && !p.bins[1] && p.bins[2] && !p.bins[3]);

  p = bin_schedule::next(D(2027, 3, 5), rules, HolidayRule::None, nullptr, 0);
  CHECK(same(p.date, 2027, 3, 11));
  CHECK(p.bins[0] && p.bins[1] && p.bins[2]);

  // The pickup day itself counts as next until it's over.
  p = bin_schedule::next(D(2027, 3, 11), rules, HolidayRule::None, nullptr, 0);
  CHECK(same(p.date, 2027, 3, 11));

  // Days before the rule's own date work too.
  p = bin_schedule::next(D(2026, 12, 30), rules, HolidayRule::None, nullptr, 0);
  CHECK(same(p.date, 2026, 12, 31) && p.bins[0] && p.bins[1]);

  // Garden waste every four weeks on a different day.
  BinRule garden[BIN_TYPE_COUNT] = {};
  garden[3] = {4, D(2027, 1, 5)};
  p = bin_schedule::next(D(2027, 2, 3), garden, HolidayRule::None, nullptr, 0);
  CHECK(same(p.date, 2027, 3, 2) && p.bins[3] && !p.bins[0]);
}

void testNone() {
  BinRule rules[BIN_TYPE_COUNT] = {};
  CHECK(!bin_schedule::next(D(2027, 3, 1), rules, HolidayRule::ShiftWeek, nullptr, 0).valid);
  rules[1] = {MAX_EVERY_WEEKS + 1, D(2027, 1, 7)};  // out of range: ignored
  CHECK(!bin_schedule::next(D(2027, 3, 1), rules, HolidayRule::None, nullptr, 0).valid);
}

void testShiftWeek() {
  const int32_t* h = NZ_2027.data();
  const int n = static_cast<int>(NZ_2027.size());
  auto actual = [&](int y, int m, int d) { return dateFromDays(bin_schedule::actualDay(D(y, m, d), HolidayRule::ShiftWeek, h, n)); };

  // Easter: Good Friday 26 March, Easter Monday 29 March.
  CHECK(same(actual(2027, 3, 25), 2027, 3, 25));  // Thursday before Good Friday: no change
  CHECK(same(actual(2027, 3, 26), 2027, 3, 27));  // Friday on Good Friday: Saturday
  CHECK(same(actual(2027, 3, 29), 2027, 3, 30));  // Monday on Easter Monday: Tuesday
  CHECK(same(actual(2027, 4, 1), 2027, 4, 2));    // Thursday after Easter Monday: Friday
  CHECK(same(actual(2027, 4, 8), 2027, 4, 8));    // the week after: back to normal

  // Christmas observed Monday 27, Boxing Day Tuesday 28 December.
  CHECK(same(actual(2027, 12, 27), 2027, 12, 29));  // Monday: past both holidays
  CHECK(same(actual(2027, 12, 29), 2027, 12, 31));  // Wednesday: two days later
  CHECK(same(actual(2027, 12, 31), 2028, 1, 2));    // Friday: into the weekend

  // A Wednesday holiday (made up): Monday and Tuesday are unchanged, the
  // Wednesday to Sunday pickups are a day later.
  const int32_t wednesday[] = {D(2027, 6, 9)};
  auto shifted = [&](int d) { return dateFromDays(bin_schedule::actualDay(D(2027, 6, d), HolidayRule::ShiftWeek, wednesday, 1)); };
  CHECK(same(shifted(7), 2027, 6, 7));    // Monday
  CHECK(same(shifted(8), 2027, 6, 8));    // Tuesday
  CHECK(same(shifted(9), 2027, 6, 10));   // Wednesday, the holiday
  CHECK(same(shifted(10), 2027, 6, 11));  // Thursday
  CHECK(same(shifted(13), 2027, 6, 14));  // Sunday
  CHECK(same(shifted(14), 2027, 6, 14));  // next Monday: back to normal

  // A pickup pushed into Saturday is still next on that Saturday.
  BinRule rules[BIN_TYPE_COUNT] = {};
  rules[0] = {1, D(2027, 1, 1)};  // Fridays
  NextPickup p = bin_schedule::next(D(2027, 3, 27), rules, HolidayRule::ShiftWeek, h, n);
  CHECK(same(p.date, 2027, 3, 27));
  // The next Friday is in Easter Monday's week, so it moves too.
  p = bin_schedule::next(D(2027, 3, 28), rules, HolidayRule::ShiftWeek, h, n);
  CHECK(same(p.date, 2027, 4, 3));
  p = bin_schedule::next(D(2027, 4, 4), rules, HolidayRule::ShiftWeek, h, n);
  CHECK(same(p.date, 2027, 4, 9));
}

void testNextDay() {
  const int32_t* h = NZ_2027.data();
  const int n = static_cast<int>(NZ_2027.size());
  auto actual = [&](int y, int m, int d) { return dateFromDays(bin_schedule::actualDay(D(y, m, d), HolidayRule::NextDay, h, n)); };
  CHECK(same(actual(2027, 3, 29), 2027, 3, 30));    // on Easter Monday: Tuesday
  CHECK(same(actual(2027, 4, 1), 2027, 4, 1));      // later in the week: unchanged
  CHECK(same(actual(2027, 12, 27), 2027, 12, 29));  // two holidays in a row
  CHECK(same(dateFromDays(bin_schedule::actualDay(D(2027, 3, 29), HolidayRule::None, h, n)), 2027, 3, 29));

  // New Year 2026-27 in New Zealand: Boxing Day observed Monday 28
  // December, New Year's Day Friday 1 and the day after observed Monday 4
  // January. A Thursday pickup on the 31st isn't on a holiday, so it stays.
  const int32_t newYear[] = {D(2026, 12, 25), D(2026, 12, 28), D(2027, 1, 1), D(2027, 1, 4)};
  BinRule rules[BIN_TYPE_COUNT];
  rules[0] = {1, D(2026, 12, 31)};  // rubbish, Thursdays
  rules[3] = {2, D(2027, 1, 1)};    // garden, every other Friday
  NextPickup p = bin_schedule::next(D(2026, 12, 30), rules, HolidayRule::NextDay, newYear, 4);
  CHECK(p.valid && same(p.date, 2026, 12, 31) && p.bins[0] && !p.bins[3]);
  p = bin_schedule::next(D(2027, 1, 1), rules, HolidayRule::NextDay, newYear, 4);
  CHECK(p.valid && same(p.date, 2027, 1, 2) && p.bins[3] && !p.bins[0]);  // Friday's moves to Saturday
}

}  // namespace

int main() {
  testDates();
  testRegular();
  testNone();
  testShiftWeek();
  testNextDay();
  if (failures) {
    printf("%d bin schedule test(s) failed\n", failures);
    return 1;
  }
  printf("All bin schedule tests passed\n");
  return 0;
}
