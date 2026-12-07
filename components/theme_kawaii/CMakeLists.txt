# The Kawaii pixel theme's images (tools/themes/make_kawaii.py) and fonts
# (tools/fonts/generate.sh). Compiled as C in their own component, like the
# doodles.
idf_component_register(
  SRCS kawaii.c font_kawaii_16.c font_kawaii_24.c font_kawaii_32.c
  INCLUDE_DIRS "."
  REQUIRES lvgl)
