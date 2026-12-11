// The theme packs built into the firmware, in the order of themes/themes.json.
// Written by tools/themes/build_pack.py; do not edit.
#include "theme_packs.h"

extern const theme_pack_t theme_pack_doodle;
extern const theme_pack_t theme_pack_cyber;
extern const theme_pack_t theme_pack_formal;
extern const theme_pack_t theme_pack_kawaii;
extern const theme_pack_t theme_pack_manga;
extern const theme_pack_t theme_pack_arcade;

const theme_pack_t* const theme_packs[] = {
    &theme_pack_doodle,
    &theme_pack_cyber,
    &theme_pack_formal,
    &theme_pack_kawaii,
    &theme_pack_manga,
    &theme_pack_arcade,
};
const size_t theme_pack_count = 6;
