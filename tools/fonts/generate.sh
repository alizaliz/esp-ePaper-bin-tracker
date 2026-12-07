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

fetch() {  # path in github.com/google/fonts, cached file name
  [ -f "$CACHE/$2" ] || curl -sSfL -o "$CACHE/$2" "https://github.com/google/fonts/raw/main/$1"
  echo "$CACHE/$2"
}

# The panel is 1-bit, so most themes use 2 bits per pixel (half the flash of
# 4) to save room for the others.
conv() {
  npx --yes lv_font_conv@1.5.3 --no-compress --format lvgl --bpp 4 --lv-include lvgl.h "$@"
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
PETCH=$(fetch ofl/chakrapetch/ChakraPetch-Bold.ttf ChakraPetch-Bold.ttf)
MONO=$(fetch ofl/spacemono/SpaceMono-Bold.ttf SpaceMono-Bold.ttf)
conv2 --font "$PETCH" --size 34 --symbols "ABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789 -°" \
  --lv-font-name font_cyber_34 -o "$CYBER/font_cyber_34.c"
conv2 --font "$PETCH" --size 24 --symbols "0123456789-°" \
  --lv-font-name font_cyber_24 -o "$CYBER/font_cyber_24.c"
conv2 --font "$MONO" --size 15 --symbols "ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789 !'.,:-°>_/" \
  --lv-font-name font_cyber_15 -o "$CYBER/font_cyber_15.c"

echo "Fonts written to $OUT/ and $CYBER/"
