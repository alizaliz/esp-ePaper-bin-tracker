#include <algorithm>
#include <cstdio>
#include <cstring>

#include "collection_types.h"
#include "holidays_parse.h"

#include "cJSON.h"

namespace holidays {

bool parseDay(const char* text, int32_t& day) {
  if (text == nullptr || strlen(text) != 10 || text[4] != '-' || text[7] != '-') return false;
  int y = 0, m = 0, d = 0;
  if (sscanf(text, "%4d-%2d-%2d", &y, &m, &d) != 3) return false;
  if (y < 2000 || y > 2200 || m < 1 || m > 12 || d < 1 || d > 31) return false;
  const Date date{y, m, d};
  day = daysFromDate(date);
  return dateFromDays(day) == date;  // rejects 31 February and the like
}

int addFromNager(const char* reply, const char* region, Data& data) {
  cJSON* root = cJSON_Parse(reply);
  if (!cJSON_IsArray(root)) {
    cJSON_Delete(root);
    return -1;
  }
  int added = 0;
  const cJSON* item = nullptr;
  cJSON_ArrayForEach(item, root) {
    int32_t day = 0;
    if (!parseDay(cJSON_GetStringValue(cJSON_GetObjectItem(item, "date")), day)) continue;
    // Nager lists some days twice (two regions' anniversaries on one date).
    if (std::binary_search(data.days, data.days + data.count, day)) continue;
    bool applies = cJSON_IsTrue(cJSON_GetObjectItem(item, "global"));
    const cJSON* counties = cJSON_GetObjectItem(item, "counties");
    if (!applies && cJSON_IsArray(counties) && region != nullptr && region[0] != '\0') {
      const cJSON* c = nullptr;
      cJSON_ArrayForEach(c, counties) {
        if (cJSON_IsString(c) && strcmp(c->valuestring, region) == 0) applies = true;
      }
    }
    if (!applies || data.count >= MAX_DAYS) continue;
    int32_t* end = data.days + data.count;
    int32_t* at = std::lower_bound(data.days, end, day);
    std::move_backward(at, end, end + 1);
    *at = day;
    ++data.count;
    ++added;
  }
  cJSON_Delete(root);
  return added;
}

}  // namespace holidays
