#!/usr/bin/env bash
# Builds and runs the tests on a computer. Run from the repo root. Arguments
# are passed to the council parser tests (e.g. --live page.html).
set -euo pipefail
mkdir -p tests/build
c++ -std=c++17 -Wall -Wextra -Isrc tests/council_parser_test.cpp src/council_parser.cpp \
  -o tests/build/council_parser_test
tests/build/council_parser_test "$@"
[ "${1:-}" = "--live" ] && exit 0

c++ -std=c++17 -Wall -Wextra -Isrc tests/bin_schedule_test.cpp src/bin_schedule.cpp -o tests/build/bin_schedule_test
CJSON=managed_components/espressif__cjson/cJSON
cc -c "$CJSON/cJSON.c" -o tests/build/cJSON.o
c++ -std=c++17 -Wall -Wextra -g -fsanitize=address,undefined -Isrc -I"$CJSON" tests/holidays_test.cpp src/holidays_parse.cpp \
  tests/build/cJSON.o -o tests/build/holidays_test
tests/build/holidays_test
tests/build/bin_schedule_test

# Theme packs, with AddressSanitizer. Uses the LVGL that the preview builds.
LVGL="managed_components/lvgl__lvgl"
[ -f tools/preview/build/liblvgl.a ] || tools/preview/run.sh > /dev/null
# -Wno-#warnings: the preview's lv_conf.h still sets LV_COLOR_DEPTH, which LVGL warns about.
FLAGS=(-Wno-#warnings -DTHEME_PACKS_ALL -DLV_CONF_INCLUDE_SIMPLE -isystem tools/preview -isystem "$LVGL" -Icomponents/theme_packs)
rm -f tests/build/pack_*.o
for f in components/theme_packs/*.c; do
  cc "${FLAGS[@]}" -c "$f" -o "tests/build/pack_$(basename "$f" .c).o"
done
c++ -std=c++17 -Wall -Wextra -g -fsanitize=address,undefined "${FLAGS[@]}" -Isrc -Isrc/ui \
  tests/theme_pack_test.cpp src/ui/theme_pack.cpp tests/build/pack_*.o tools/preview/build/liblvgl.a \
  -o tests/build/theme_pack_test
tests/build/theme_pack_test
