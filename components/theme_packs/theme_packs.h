#pragma once

#include <stddef.h>
#include <stdint.h>

// The themes this firmware knows. Each is a pack (see docs/theme-packs.md),
// built from themes/<key>/ by tools/themes/build_pack.py. Built-in packs are
// compiled in; the others are downloaded from this firmware's release (see
// src/theme_store.h) and must match the size and SHA-256 listed here.
#ifdef __cplusplus
extern "C" {
#endif

typedef struct {
  const uint8_t* data;  // 4-byte aligned
  size_t size;
} theme_pack_t;

typedef struct {
  const char* key;
  const char* name;
  uint32_t size;  // of the pack, in bytes
  uint8_t builtIn;
  uint8_t sha256[32];
  const theme_pack_t* pack;  // compiled in, or NULL to download
} theme_catalog_entry_t;

// In the order of themes/themes.json. The first built-in one is the default.
extern const theme_catalog_entry_t theme_catalog[];
extern const size_t theme_catalog_count;

#ifdef __cplusplus
}
#endif
