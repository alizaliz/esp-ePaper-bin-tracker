# The Arcade theme's images (tools/themes/make_arcade.py) and fonts
# (tools/fonts/generate.sh). Compiled as C in their own component, like the
# doodles.
idf_component_register(
  SRCS arcade.c font_arcade_8.c font_arcade_16.c font_arcade_24.c
  INCLUDE_DIRS "."
  REQUIRES lvgl)
