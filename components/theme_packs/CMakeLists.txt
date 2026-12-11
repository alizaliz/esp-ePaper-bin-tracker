# The theme packs built into the firmware. Written by
# tools/themes/build_pack.py from themes/themes.json; do not edit.
idf_component_register(
  SRCS theme_packs.c pack_doodle.c pack_cyber.c pack_formal.c pack_kawaii.c pack_manga.c pack_arcade.c
  INCLUDE_DIRS ".")
