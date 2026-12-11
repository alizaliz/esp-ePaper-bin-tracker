// Tests for src/ui/theme_pack.cpp, run on a computer by tests/run.sh with
// every pack compiled in (THEME_PACKS_ALL): every pack loads, and damaged or hostile packs are refused without
// reading outside the pack. Built with AddressSanitizer, so an out-of-bounds
// read in the loader fails the run.

#include <cstdio>
#include <cstring>
#include <random>
#include <string>
#include <vector>

#include "theme_packs.h"
#include "ui/theme_pack.h"

namespace {

int failures = 0;

#define CHECK(cond)                                          \
  do {                                                       \
    if (!(cond)) {                                           \
      printf("FAIL %s:%d: %s\n", __FILE__, __LINE__, #cond); \
      ++failures;                                            \
    }                                                        \
  } while (0)

uint32_t crc32(const uint8_t* data, size_t size) {
  uint32_t crc = 0xFFFFFFFF;
  for (size_t i = 0; i < size; ++i) {
    crc ^= data[i];
    for (int bit = 0; bit < 8; ++bit) crc = (crc >> 1) ^ (0xEDB88320 & (0 - (crc & 1)));
  }
  return ~crc;
}

// A copy of a pack in its own heap block, so the sanitizer sees any read
// past its end. Stored as words, so it's 4-byte aligned like the real ones.
struct Copy {
  explicit Copy(const theme_pack_t& pack) : words((pack.size + 3) / 4), size(pack.size) {
    memcpy(words.data(), pack.data, pack.size);
  }
  uint8_t* bytes() { return reinterpret_cast<uint8_t*>(words.data()); }
  // Puts the checksum right again after a change, so the checks behind it
  // get tested too.
  void reseal() {
    const uint32_t crc = crc32(bytes() + 16, size - 16);
    memcpy(bytes() + 12, &crc, 4);
  }
  std::unique_ptr<theme_pack::Loaded> load() {
    std::string error;
    return theme_pack::load(bytes(), size, error);
  }
  std::vector<uint32_t> words;
  size_t size;
};

uint32_t u32(const uint8_t* p) { return p[0] | p[1] << 8 | p[2] << 16 | uint32_t(p[3]) << 24; }

void testBuiltIn() {
  CHECK(theme_catalog_count >= 1 && theme_catalog[0].builtIn);
  for (size_t i = 0; i < theme_catalog_count; ++i) {
    const theme_pack_t& pack = *theme_catalog[i].pack;
    CHECK(pack.size == theme_catalog[i].size);
    std::string error;
    auto loaded = theme_pack::load(pack.data, pack.size, error);
    if (!loaded) printf("built-in pack %zu: %s\n", i, error.c_str());
    CHECK(loaded != nullptr);
    if (!loaded) continue;
    const Theme& t = loaded->theme();
    theme_pack::Info info;
    CHECK(theme_pack::readInfo(pack.data, pack.size, info));
    CHECK(strcmp(info.key, t.key) == 0 && strcmp(info.key, theme_catalog[i].key) == 0);
    CHECK(t.ordinaryCount >= 1 && t.tonightCount >= 1 && t.todayCount >= 1);
    CHECK(t.bubble->header.w == 184 && t.bubble->header.h == 108);
    CHECK(t.dayFont != nullptr && t.smallFont != nullptr);
    lv_font_glyph_dsc_t glyph;
    CHECK(lv_font_get_glyph_dsc(t.dayFont, &glyph, '8', 0));
  }
}

void testDamage() {
  const theme_pack_t& pack = *theme_catalog[0].pack;
  {
    Copy c(pack);
    c.bytes()[c.size / 2] ^= 0x40;  // without resealing: the checksum catches it
    CHECK(c.load() == nullptr);
  }
  {
    Copy c(pack);
    std::string error;
    CHECK(theme_pack::load(c.bytes(), c.size - 1, error) == nullptr);  // cut short
    CHECK(theme_pack::load(c.bytes(), 10, error) == nullptr);
    CHECK(theme_pack::load(c.bytes() + 2, c.size - 2, error) == nullptr);  // misaligned
  }
  {
    Copy c(pack);
    c.bytes()[4] = 2;  // a newer format
    c.reseal();
    CHECK(c.load() == nullptr);
  }
  // Every entry pointed past the end, or made too long, in turn.
  const uint32_t count = pack.data[6] | pack.data[7] << 8;
  for (uint32_t i = 0; i < count; ++i) {
    for (int field : {8, 12}) {
      Copy c(pack);
      const uint32_t huge = 0xFFFFFFF0;
      memcpy(c.bytes() + 16 + i * 16 + field, &huge, 4);
      c.reseal();
      CHECK(c.load() == nullptr);
    }
  }
}

// Random changes, resealed so they get past the checksum: the loader must
// refuse the pack or load it, never read outside it.
void testFuzz() {
  std::mt19937 random(1234);
  int loaded = 0;
  for (size_t p = 0; p < theme_catalog_count; ++p) {
    const theme_pack_t& pack = *theme_catalog[p].pack;
    const uint32_t count = pack.data[6] | pack.data[7] << 8;
    for (int round = 0; round < 3000; ++round) {
      Copy c(pack);
      // Aim most changes at the structure: entry tables and the start of
      // each entry's data (image and font headers).
      for (int n = 0; n < 1 + static_cast<int>(random() % 3); ++n) {
        size_t at;
        const uint32_t entry = random() % count;
        const uint8_t* e = c.bytes() + 16 + entry * 16;
        switch (random() % 3) {
          case 0:
            at = 16 + entry * 16 + random() % 16;
            break;
          case 1:
            at = u32(e + 8) + random() % 48;
            break;
          default:
            at = 16 + random() % (c.size - 16);
        }
        if (at >= c.size) continue;
        c.bytes()[at] = random() % 3 == 0 ? 0xFF : static_cast<uint8_t>(random());
      }
      c.reseal();
      loaded += c.load() != nullptr;
    }
  }
  printf("fuzz: %d of %zu changed packs still loaded\n", loaded, theme_catalog_count * 3000);
}

}  // namespace

int main() {
  testBuiltIn();
  testDamage();
  testFuzz();
  if (failures) {
    printf("%d theme pack checks failed\n", failures);
    return 1;
  }
  printf("theme pack tests passed\n");
  return 0;
}
