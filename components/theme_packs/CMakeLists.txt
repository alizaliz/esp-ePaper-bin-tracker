# The theme catalogue and the packs built into the firmware. Written by
# tools/themes/build_pack.py from themes/themes.json; do not edit.
idf_component_register(
  SRCS theme_catalog.c pack_doodle.c
  INCLUDE_DIRS ".")
