#pragma once

#include <cstdint>

// The parts of holidays.h with no ESP-IDF dependencies beyond cJSON, so
// tests/holidays_test.cpp can run them on a computer.
namespace holidays {

constexpr int MAX_DAYS = 64;  // about three years of one region's holidays

struct Data {
  char country[3];      // ISO 3166-1 code, e.g. "NZ"; empty until set up
  char region[8];       // ISO 3166-2 code for regional days, e.g. "NZ-AUK"; may be empty
  int32_t coveredUntil;  // the last day the list covers, as days since 1970
  int32_t count;
  int32_t days[MAX_DAYS];  // sorted, days since 1970
};

// Adds the holidays in a date.nager.at PublicHolidays reply that apply to
// `region` (national ones, and regional ones listing it) to `data`, keeping
// it sorted and within MAX_DAYS. Returns how many it added, or -1 if the
// reply isn't a list. Separate so tests can run it on a computer.
int addFromNager(const char* reply, const char* region, Data& data);

// "YYYY-MM-DD" as days since 1970; false if it isn't a valid date.
bool parseDay(const char* text, int32_t& day);

}  // namespace holidays
