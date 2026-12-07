# The Cyber theme's images (tools/themes/make_cyber.py) and fonts
# (tools/fonts/generate.sh). Compiled as C in their own component, like the
# doodles.
idf_component_register(
  SRCS cyber.c font_cyber_15.c font_cyber_24.c font_cyber_34.c
  INCLUDE_DIRS "."
  REQUIRES lvgl)
