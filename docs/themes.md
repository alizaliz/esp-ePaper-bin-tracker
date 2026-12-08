# Themes

A theme is the art, lettering and wording the screen is drawn with. The layout stays the same: a speech panel with the pickup day and bins, the mascot below it, and the weather beside the mascot. Themes are chosen on the settings page under **Look**.

| Theme | Status | Screen |
| --- | --- | --- |
| Doodle | Done | Light |
| Cyber | Done | Dark |
| Formal | Done | Light |
| Kawaii pixel | Done | Light |
| Manga | Done | Light |
| Arcade | Done | Dark |

## What every theme needs

Every theme fills the same slots, defined in [`src/ui/theme.h`](../src/ui/theme.h): 32 images, 3 or 4 fonts and 9 phrases. Images are 1-bit with a transparent background. Draw them black on white; dark themes are recoloured to white on black.

| Slot | Count | Size (px) | Notes |
| --- | --- | --- | --- |
| Speech panel | 2 | 184×108 | Outline, and a filled version for TONIGHT and TODAY. The tail points down-left to the mascot. |
| Bins | 3 | 34×34 | Rubbish, recycling, food scraps |
| Weather | 8 | 84×70 | Clear, partly cloudy, cloudy, fog, drizzle, rain, snow, thunder. The temperature covers the lower left. |
| Mascot, ordinary days | 1 or more | 84×84 | Picked at random each day; 8 in every theme but Formal |
| Mascot, bin night | 1 or more | 84×84 | Shown with TONIGHT |
| Mascot, collection day | 1 or more | 84×84 | Shown with TODAY |
| Mascot, worried and sleepy | 2 | 84×84 | Offline or out of date; low battery and the charge screen |
| Status icons | 3 | 22×22 | Offline, low battery, out of date |
| Day font | 1 | about 24–30 px capitals | `A–Z 0–9 - °` and space: "THU 8", the indoor temperature, CHARGE |
| Loud font | 0 or 1 | about 24–30 px capitals | `A–Z` and space: TONIGHT, TODAY. Can reuse the day font. |
| Temperature font | 1 | about 16 px capitals | `0–9 - °`, over the weather icon |
| Small font | 1 | about 10–12 px capitals | Letters, digits and `!'.,:-°>_/`: the intro line and labels |
| Phrases | 9 | | Intro, out-of-date intro, tonight, today, "inside", and four for the charge screen |

Each theme also sets the spacing down the speech panel, and whether the intro sits on the panel's border.

## The themes

| Theme | Lettering (all SIL Open Font License) | Mascot | Speech panel | Weather, bins and status icons | Voice |
| --- | --- | --- | --- | --- | --- |
| **Doodle** | Gochi Hand | Binny, a hand-drawn smiley: 16 faces | Wobbly pen bubble | Pen doodles | "Bins out", "TONIGHT" |
| **Cyber** | Chakra Petch Bold; Space Mono Bold | A robot with LED-pixel expressions on its visor: 16 faces | Panel with cut corners and the intro as a title on its border | Wireframe, angular | "> NEXT PICKUP", "> CACHED DATA" |
| **Formal** | IBM Plex Serif Bold; IBM Plex Sans SemiBold | No face: a round seal with a symbol. Calendar on ordinary days, bell on bin night, tick on collection day, warning sign, battery | Ruled box with a double border and the intro as a heading on it | Solid, plain pictograms, like signage | "NEXT COLLECTION", "LAST KNOWN" |
| **Kawaii pixel** | Pixelify Sans, 1-bit | A little bin with blushing cheeks, drawn on a 3px grid: 16 faces, some with a bow, hearts, a crown or sparkles | Pixel bubble with stepped corners, stitching, a drop shadow and a heart; the intro sits on its border | Chunky pixel art; the weather clouds and sun have tiny faces | "bins out!", "TONIGHT!" |
| **Manga** | Bangers; Comic Neue Bold | A big-eyed character with spiky hair and manga symbols (sweat drop, blush lines, sparkles, emphasis lines, a sleep bubble): 16 faces | Round balloon; a jagged black shout burst for TONIGHT! and TODAY! | Ink with dot screentone and speed lines | "Bins out!", "TONIGHT!" |
| **Arcade** | Press Start 2P, 1-bit | An original 16x16 sprite hero in a cap, with power-ups (coin, star, hearts, trophy, crown): 16 sprites | Double-line cabinet frame with a stepped tail; the intro sits on its border | 8-bit sprites | "NEXT STAGE", "CONTINUE?", "GAME OVER" and "INSERT USB-C" on the charge screen |

Arcade is the requested "Pacman" theme. It uses its own sprites in a general 80s arcade style; Pac-Man's characters, maze and look belong to someone else, so they aren't copied. Press Start 2P's "8" has a slanted waist, so it can look a little like an "S".

## Flash budget

Every theme is built into every board. The XIAO's app slot is the tight one (1.875MB):

| | XIAO app size | Free |
| --- | --- | --- |
| Doodle only | 1,618,680 bytes | 347KB |
| Doodle and Cyber | 1,655,322 bytes | 310KB |
| Doodle, Cyber and Formal | 1,682,388 bytes | 284KB |
| Doodle, Cyber, Formal and Kawaii pixel | 1,718,220 bytes | 248KB |
| All but Arcade (adding Manga) | 1,756,476 bytes | 210KB |
| All six | 1,788,812 bytes | 177KB |

Cyber added about 37KB: 32 images, and 2-bit fonts with the day font reused for the loud words. Formal added about 27KB, with one seal per mood instead of 16 faces, Kawaii pixel about 36KB, Manga about 38KB and Arcade about 32KB. Doodle's 4-bit fonts cost about twice as much. To keep future themes small:

- Use 2-bit fonts, or 1-bit for pixel fonts. The panel is 1-bit, so 4-bit smoothing is mostly wasted.
- Pixel art can be drawn straight onto a grid with `Grid` in `tools/themes/art.py`, without the SVG step.
- Check pixel fonts in the preview before using them: Silkscreen came out with broken digits.
- For screentone, paint areas `LIGHT_TONE` or `DARK_TONE` (from `tools/themes/art.py`); they come out as exact dot patterns.
- Reuse the day font for the loud words where the style allows.
- Only include the characters each font needs.

## Adding a theme

1. Draw its images in `tools/themes/make_<key>.py`, using `tools/themes/art.py` to rasterise and write them. Copy `make_cyber.py` (SVG line art) or `make_arcade.py` (pixel art) as a starting point.
2. Add its fonts to `tools/fonts/generate.sh`, writing to `components/theme_<key>/`.
3. Give the component a `CMakeLists.txt` and a header declaring the images and fonts.
4. Fill in a `Theme` in `src/ui/theme_<key>.cpp`, and add it to the end of the list in `src/ui/themes.cpp`. Saved settings store the theme's position in that list, so never reorder it.
5. Run `tools/preview/run.sh`; the theme's screens appear in `tools/preview/out/themes/<key>/`. Check that nothing touches the panel's edges, then check the size of the XIAO build.
