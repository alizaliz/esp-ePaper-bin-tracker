#pragma once

#include <stddef.h>
#include <stdint.h>

// The theme packs built into the firmware. Each is a whole pack file (see
// docs/theme-packs.md), built from themes/<key>/ by tools/themes/build_pack.py.
#ifdef __cplusplus
extern "C" {
#endif

typedef struct {
  const uint8_t* data;  // 4-byte aligned
  size_t size;
} theme_pack_t;

// In the order of themes/themes.json. The first is the default theme.
extern const theme_pack_t* const theme_packs[];
extern const size_t theme_pack_count;

#ifdef __cplusplus
}
#endif
