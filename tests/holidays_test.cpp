// Tests for src/holidays_parse.cpp. Plain C++, run on a computer: tests/run.sh

#include <cstdio>
#include <fstream>
#include <sstream>
#include <string>

#include "holidays_parse.h"
#include "collection_types.h"

namespace {

int failures = 0;

#define CHECK(cond)                                          \
  do {                                                       \
    if (!(cond)) {                                           \
      printf("FAIL %s:%d: %s\n", __FILE__, __LINE__, #cond); \
      ++failures;                                            \
    }                                                        \
  } while (0)

std::string readFile(const char* path) {
  std::ifstream f(path, std::ios::binary);
  std::stringstream ss;
  ss << f.rdbuf();
  return ss.str();
}

int D(int y, int m, int d) { return daysFromDate(Date{y, m, d}); }

bool has(const holidays::Data& data, int day) {
  for (int i = 0; i < data.count; ++i) {
    if (data.days[i] == day) return true;
  }
  return false;
}

bool sorted(const holidays::Data& data) {
  for (int i = 1; i < data.count; ++i) {
    if (data.days[i - 1] >= data.days[i]) return false;
  }
  return true;
}

}  // namespace

int main() {
  // A saved date.nager.at reply: NZ's 2027 holidays, national and regional.
  const std::string reply = readFile("tests/fixtures/nager_nz_2027.json");
  CHECK(!reply.empty());

  holidays::Data auckland = {};
  CHECK(holidays::addFromNager(reply.c_str(), "NZ-AUK", auckland) == 12);  // 11 national + Auckland Anniversary
  CHECK(has(auckland, D(2027, 2, 1)) && has(auckland, D(2027, 12, 28)) && !has(auckland, D(2027, 1, 25)));
  CHECK(sorted(auckland));

  holidays::Data wellington = {};
  CHECK(holidays::addFromNager(reply.c_str(), "NZ-WGN", wellington) == 12);
  CHECK(has(wellington, D(2027, 1, 25)) && !has(wellington, D(2027, 2, 1)));

  holidays::Data national = {};
  CHECK(holidays::addFromNager(reply.c_str(), "", national) == 11);

  // Adding the same year again adds nothing.
  CHECK(holidays::addFromNager(reply.c_str(), "NZ-AUK", auckland) == 0);
  CHECK(auckland.count == 12);

  // Never more than MAX_DAYS.
  holidays::Data full = {};
  for (int i = 0; i < holidays::MAX_DAYS; ++i) full.days[full.count++] = D(2020, 1, 1) + i;
  CHECK(holidays::addFromNager(reply.c_str(), "NZ-AUK", full) == 0 && full.count == holidays::MAX_DAYS);

  holidays::Data none = {};
  CHECK(holidays::addFromNager("{\"status\": 404}", "NZ-AUK", none) == -1);
  CHECK(holidays::addFromNager("not json", "NZ-AUK", none) == -1);

  int32_t day = 0;
  CHECK(holidays::parseDay("2027-02-01", day) && day == D(2027, 2, 1));
  CHECK(!holidays::parseDay("2027-02-30", day));
  CHECK(!holidays::parseDay("2027-2-1", day));
  CHECK(!holidays::parseDay(nullptr, day));

  if (failures) {
    printf("%d holiday test(s) failed\n", failures);
    return 1;
  }
  printf("All holiday tests passed\n");
  return 0;
}
