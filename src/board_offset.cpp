#include "board_offset.h"

#include <cstddef>
#include <cstdint>

#include "esp_mac.h"

namespace board_offset {
namespace {

constexpr int RANGE_S = 60 * 60;

uint32_t hash(const uint8_t* data, size_t len) {  // FNV-1a
  uint32_t h = 2166136261u;
  for (size_t i = 0; i < len; ++i) h = (h ^ data[i]) * 16777619u;
  return h;
}

}  // namespace

int seconds() {
  static int offset = -1;
  if (offset < 0) {
    uint8_t mac[6] = {};
    esp_efuse_mac_get_default(mac);
    offset = static_cast<int>(hash(mac, sizeof(mac)) % RANGE_S);
  }
  return offset;
}

}  // namespace board_offset
