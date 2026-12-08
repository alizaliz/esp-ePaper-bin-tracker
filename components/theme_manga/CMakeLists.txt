# The Manga theme's images (tools/themes/make_manga.py) and fonts
# (tools/fonts/generate.sh). Compiled as C in their own component, like the
# doodles.
idf_component_register(
  SRCS manga.c font_manga_16.c font_manga_26.c font_manga_34.c
  INCLUDE_DIRS "."
  REQUIRES lvgl)
