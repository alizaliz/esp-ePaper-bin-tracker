# The Formal theme's images (tools/themes/make_formal.py) and fonts
# (tools/fonts/generate.sh). Compiled as C in their own component, like the
# doodles.
idf_component_register(
  SRCS formal.c font_formal_14.c font_formal_22.c font_formal_32.c
  INCLUDE_DIRS "."
  REQUIRES lvgl)
