#!/usr/bin/env bash
# Regenerates the LVGL fonts for each theme from their source TTFs: Doodle's
# in components/fonts/, the others' in components/theme_<key>/.
# Requires Node.js (for npx lv_font_conv) and curl. Run from the repo root.
set -euo pipefail

CACHE="tools/fonts/.cache"
OUT="components/fonts"
mkdir -p "$CACHE" "$OUT"

# Gochi Hand, a marker-pen handwriting font (SIL Open Font License 1.1)
HAND="$CACHE/GochiHand-Regular.ttf"
[ -f "$HAND" ] || curl -sSfL -o "$HAND" \
  https://github.com/google/fonts/raw/main/ofl/gochihand/GochiHand-Regular.ttf

fetch() {  # URL, cached file name
  [ -f "$CACHE/$2" ] || curl -sSfL -o "$CACHE/$2" "$1"
  echo "$CACHE/$2"
}
GOOGLE="https://github.com/google/fonts/raw/main"
PLEX="https://github.com/IBM/plex/raw/master/packages"

# The panel is 1-bit, so most themes use 2 bits per pixel (half the flash of
# 4) to save room for the others, and pixel fonts use 1.
conv() {
  npx --yes lv_font_conv@1.5.3 --no-compress --format lvgl --bpp 4 --lv-include lvgl.h "$@"
}
conv1() {
  npx --yes lv_font_conv@1.5.3 --no-compress --format lvgl --bpp 1 --lv-include lvgl.h "$@"
}
conv2() {
  npx --yes lv_font_conv@1.5.3 --no-compress --format lvgl --bpp 2 --lv-include lvgl.h "$@"
}

# Speech bubble day ("THU 8"), and the indoor temperature when there's no forecast
conv --font "$HAND" --size 42 --symbols "ABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789 -°" \
  --lv-font-name font_hand_42 -o "$OUT/font_hand_42.c"

# "TONIGHT" and "TODAY"
conv --font "$HAND" --size 38 --symbols "ABCDEFGHIJKLMNOPQRSTUVWXYZ " \
  --lv-font-name font_hand_38 -o "$OUT/font_hand_38.c"

# Forecast temperature over the weather icon
conv --font "$HAND" --size 24 --symbols "0123456789-°" \
  --lv-font-name font_hand_24 -o "$OUT/font_hand_24.c"

# Small text ("Bins out", "Last known", "inside")
conv --font "$HAND" --size 20 --symbols "ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789 !'.,:-°" \
  --lv-font-name font_hand_20 -o "$OUT/font_hand_20.c"

# Cyber: Chakra Petch for the big lettering (the day font doubles for TONIGHT
# and TODAY), Space Mono for the rest (both SIL Open Font License 1.1)
CYBER="components/theme_cyber"
mkdir -p "$CYBER"
PETCH=$(fetch "$GOOGLE"/ofl/chakrapetch/ChakraPetch-Bold.ttf ChakraPetch-Bold.ttf)
MONO=$(fetch "$GOOGLE"/ofl/spacemono/SpaceMono-Bold.ttf SpaceMono-Bold.ttf)
conv2 --font "$PETCH" --size 34 --symbols "ABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789 -°" \
  --lv-font-name font_cyber_34 -o "$CYBER/font_cyber_34.c"
conv2 --font "$PETCH" --size 24 --symbols "0123456789-°" \
  --lv-font-name font_cyber_24 -o "$CYBER/font_cyber_24.c"
conv2 --font "$MONO" --size 15 --symbols "ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789 !'.,:-°>_/" \
  --lv-font-name font_cyber_15 -o "$CYBER/font_cyber_15.c"

# Formal: IBM Plex Serif Bold for the big lettering (the day font doubles for
# TONIGHT and TODAY), IBM Plex Sans SemiBold for the rest (SIL Open Font
# License 1.1). Google Fonts only has variable versions, so these come from
# IBM's repository.
FORMAL="components/theme_formal"
mkdir -p "$FORMAL"
SERIF=$(fetch "$PLEX"/plex-serif/fonts/complete/ttf/IBMPlexSerif-Bold.ttf IBMPlexSerif-Bold.ttf)
SANS=$(fetch "$PLEX"/plex-sans/fonts/complete/ttf/IBMPlexSans-SemiBold.ttf IBMPlexSans-SemiBold.ttf)
conv2 --font "$SERIF" --size 32 --symbols "ABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789 -°" \
  --lv-font-name font_formal_32 -o "$FORMAL/font_formal_32.c"
conv2 --font "$SERIF" --size 22 --symbols "0123456789-°" \
  --lv-font-name font_formal_22 -o "$FORMAL/font_formal_22.c"
conv2 --font "$SANS" --size 14 --symbols "ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789 !'.,:-°>_/" \
  --lv-font-name font_formal_14 -o "$FORMAL/font_formal_14.c"

# Kawaii pixel: Pixelify Sans (SIL Open Font License 1.1). 24 does TONIGHT!
# and TODAY! as well as the temperature. (Silkscreen was tried, but its
# digits came out broken.)
KAWAII="components/theme_kawaii"
mkdir -p "$KAWAII"
PIXELIFY=$(fetch "$GOOGLE/ofl/pixelifysans/PixelifySans%5Bwght%5D.ttf" PixelifySans.ttf)
conv1 --font "$PIXELIFY" --size 32 --symbols "ABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789 -°!" \
  --lv-font-name font_kawaii_32 -o "$KAWAII/font_kawaii_32.c"
conv1 --font "$PIXELIFY" --size 24 --symbols "ABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789 -°!" \
  --lv-font-name font_kawaii_24 -o "$KAWAII/font_kawaii_24.c"
conv1 --font "$PIXELIFY" --size 16 --symbols "ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789 !'.,:-°>_/~" \
  --lv-font-name font_kawaii_16 -o "$KAWAII/font_kawaii_16.c"

# Manga: Bangers for the big lettering (the day font doubles for TONIGHT and
# TODAY), Comic Neue Bold for the rest (both SIL Open Font License 1.1)
MANGA="components/theme_manga"
mkdir -p "$MANGA"
BANGERS=$(fetch "$GOOGLE"/ofl/bangers/Bangers-Regular.ttf Bangers-Regular.ttf)
COMIC=$(fetch "$GOOGLE"/ofl/comicneue/ComicNeue-Bold.ttf ComicNeue-Bold.ttf)
conv2 --font "$BANGERS" --size 34 --symbols "ABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789 -°!" \
  --lv-font-name font_manga_34 -o "$MANGA/font_manga_34.c"
conv2 --font "$BANGERS" --size 26 --symbols "0123456789-°" \
  --lv-font-name font_manga_26 -o "$MANGA/font_manga_26.c"
conv2 --font "$COMIC" --size 16 --symbols "ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789 !'.,:-°>_/~" \
  --lv-font-name font_manga_16 -o "$MANGA/font_manga_16.c"

# Arcade: Press Start 2P (SIL Open Font License 1.1), at multiples of its 8px
# grid. The day font doubles for TONIGHT and TODAY.
ARCADE="components/theme_arcade"
mkdir -p "$ARCADE"
PRESS=$(fetch "$GOOGLE"/ofl/pressstart2p/PressStart2P-Regular.ttf PressStart2P-Regular.ttf)
conv1 --font "$PRESS" --size 24 --symbols "ABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789 -°!" \
  --lv-font-name font_arcade_24 -o "$ARCADE/font_arcade_24.c"
conv1 --font "$PRESS" --size 16 --symbols "0123456789-°" \
  --lv-font-name font_arcade_16 -o "$ARCADE/font_arcade_16.c"
conv1 --font "$PRESS" --size 8 --symbols "ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789 !'.,:-°>_/?" \
  --lv-font-name font_arcade_8 -o "$ARCADE/font_arcade_8.c"

echo "Fonts written to $OUT/, $CYBER/, $FORMAL/, $KAWAII/, $MANGA/ and $ARCADE/"
