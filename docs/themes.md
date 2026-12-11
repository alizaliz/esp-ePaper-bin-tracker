# Themes

A theme is the art, lettering, wording and layout the screen is drawn with. Every theme has the same parts: a speech panel with the pickup day and bins, the mascot below it, and the weather beside the mascot. Themes are chosen on the settings page under **Look**.

Each theme is a folder in [`themes/`](../themes): a `theme.json` describing it, and its art as PNGs. `tools/themes/build_pack.py` turns the folder into a **theme pack**, one file the firmware reads in place (format: [theme-packs.md](theme-packs.md)). `themes/themes.json` lists the themes. Only Doodle, the default, is built into the firmware; the board downloads any other from its release when it's chosen, and shows Doodle until then.

| Theme | Status | Screen |
| --- | --- | --- |
| Doodle | Done | Light |
| Cyber | Done | Dark |
| Formal | Done | Light |
| Kawaii pixel | Done | Light |
| Manga | Done | Light |
| Arcade | Done | Dark |

## What every theme needs

Every theme fills the same slots, defined in [`src/ui/theme.h`](../src/ui/theme.h): 32 images, 3 or 4 fonts and 9 phrases. On the device, images are 1-bit with a transparent background. Draw them black on white; dark themes are recoloured to white on black.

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

## Theme sheets

Each sheet shows every screen, image and font in one theme, in that theme's colours, with the file name and slot under each image. They're the starting point for a review.

| [Doodle](images/themes/doodle.svg) | [Cyber](images/themes/cyber.svg) | [Formal](images/themes/formal.svg) | [Kawaii pixel](images/themes/kawaii.svg) | [Manga](images/themes/manga.svg) | [Arcade](images/themes/arcade.svg) |
| --- | --- | --- | --- | --- | --- |

To redraw the sheets after a change, run `tools/preview/run.sh`, then `python3 tools/themes/art_pack.py sheet <key> docs/images/themes/<key>.svg` for each theme.

## Brief for artists

This is everything a theme's art and lettering has to fit. It applies to new themes and to redrawing the current ones.

![Screen layout: where each image sits, and what is drawn over it](images/themes/layout.svg)

### The screen

- The panel is 200×200 pixels, about 1.5 inches across. It shows only black and white: no greys and no colour.
- Every image is shown at its exact size, in pixels, at a fixed place on the screen (see the diagram). Deliver each image at that size or a whole multiple of it (2×, 4×, 8×); larger images are averaged down to size when the pack is built. Pixel art looks crispest drawn at 1× or on a grid that divides the size exactly (Kawaii pixel uses 3×, Arcade 4×).
- **Shading:** either draw it as dithering, dot screentone or hatching (Manga's dot screentone is a good example), or deliver greys and have the pack builder dither them (see [Converting to black and white](#converting-to-black-and-white)). Without that, greys are rounded to black or white.
- **Lines:** make main outlines at least 2px thick; 1px lines are fine for small details. Very thin or isolated pixels can look broken on e-paper.
- **The edges:** leave a margin so nothing touches the screen's edges; the slot positions already allow for this.

### Colours

- Draw every image in **black ink on white**. White means transparent: the screen's background shows through.
- In a **dark theme** (Cyber, Arcade) the device turns ink white and the background black. Still deliver black on white; the theme sheets show the result.
- Text and bins on the **loud panel** are drawn in the background colour, so the loud panel's body must be solid ink behind them.

### Speech panel (2 images, 184×108)

- It sits at the top of the screen, at (8, 4).
- **The tail** points down and left to the mascot; it must reach the bottom of the image around x 15–40.
- **The text area** has the intro line, then the day ("THU 8") or loud word ("TONIGHT"). It is centred on the panel's body, about 160px wide and 6–54px from the top of the image.
- **The bins** go below the text: three 34×34 icons, 42px apart and centred. They take up about the image's x 39–145, y 56–90.
- The body's border has to stay outside all of that. The dashed box in the diagram shows the area to keep clear.
- There are two versions:
  - an outline version for ordinary days;
  - a **loud** version for TONIGHT and TODAY. Make it filled solid (a shout burst, an inverted box, and so on).
- The theme can put the intro line **on the top border**, like a title. The device clears a strip behind the text, so leave the top border plain there.

### Mascot (84×84 each)

- It sits at the lower left, at (8, 112).
- It needs one face per mood, and at least one in each group:

  | Group | When it shows | Typical count |
  | --- | --- | --- |
  | Ordinary | Any other day, picked at random | 8 |
  | Bin night | Evening before a pickup (TONIGHT) | 3 |
  | Collection day | Pickup day (TODAY) | 3 |
  | Worried | Offline or data out of date | 1 |
  | Sleepy | Low battery, and the charge screen | 1 |

- Keep the character in the same place and at the same size in every face, so the mascot doesn't jump around from day to day.
- Up to three 22×22 status icons stack just right of the mascot, at the image's x 82–84 and y 4–76. Keep the last 2px column on the right fairly empty.
- Props such as sweat drops, notes, Zzz and sparkles go inside the 84×84 square.

### Weather (8 images, 84×70)

- In order: clear, partly cloudy, cloudy, fog, drizzle, rain, snow and thunder.
- It sits at the lower right, at (112, 116).
- The midday temperature (such as "18°") is written over the **lower left**, on a background-coloured patch about 50×33 px. That covers about the image's x 0–38, y 43–70, or x 0–50 when all three status icons show. Put the main shape top right; rain and snow can run under the patch.
- The eight must still be easy to tell apart at a glance: drizzle from rain, cloudy from fog.

### Bins (3 images, 34×34)

- Rubbish, recycling and food scraps.
- They need three clearly different shapes, since they show side by side at a small size.
- On the loud panel they are drawn in the background colour on solid ink, so they need to read inverted too.

### Status icons (3 images, 22×22)

- Offline, low battery, and out of date.
- The battery icon also shows under CHARGE on the charge screen.

### Lettering

The device draws all text with fonts, so never put words into the images. A theme has four font slots:

| Font | Size | Characters | Widest text it must fit |
| --- | --- | --- | --- |
| Day | capitals about 22–30px tall | `A–Z 0–9 - °`, space, and any punctuation in the charge word | "WED 30" and the charge word ("CHARGE!") in 160px; the indoor temperature ("-9°") |
| Loud (optional, else the day font) | about the same | `A–Z`, space, and `!` if used | "TONIGHT!" in 160px |
| Temperature | about 16–20px tall | `0–9 - °` | "-9°", "18°", "--°" in about 44px |
| Small | about 8–16px tall | the letters in the phrases, plus `0–9 !'.,:-°>_/` | each phrase in 160px; "Plug me in!" and "USB-C" in 84px |

- **Licence:** fonts must allow embedding in firmware and redistribution: the SIL Open Font License, Apache 2.0, or public domain. Include the licence file.
- **Pixel fonts:** use them at their native size or a whole multiple, and check the digits in the preview.
- Each theme also sets the spacing down the speech panel, and the cap height if measuring the "H" is wrong for the font. A developer tunes these against the preview.

### Phrases (9)

| Phrase | Where it shows | Example |
| --- | --- | --- |
| Intro | Above the day | "Bins out", "> NEXT PICKUP" |
| Out of date intro | Above the day, when it may be stale | "Last known...", "> CACHED DATA" |
| Tonight and today | Loud words | "TONIGHT!", "TODAY!" |
| Inside | Under the indoor temperature | "inside" |
| Battery flat | Charge screen intro | "Battery flat..." |
| Charge | Charge screen, day font | "CHARGE!" |
| Plug in, USB-C | Charge screen, two lines where the weather goes | "Plug me in!", "USB-C" |

### Limits

- **Size:** a downloaded theme must fit the board's theme storage: 184KB on the XIAO. Keep a theme to about **45KB** anyway, so downloads stay quick: 32 images take about 30KB, and 2-bit or 1-bit fonts take about 10–15KB. Each extra mascot face costs about 1KB, and 4-bit fonts cost about twice as much.
- **Counts:** a mood can have any number of faces (at least one). Add or remove them in the lists in the theme's `theme.json`.
- **Original work only:** no characters, logos or distinctive looks belonging to someone else. Arcade is in a general 80s arcade style rather than Pac-Man's.

### What to deliver

- **Images:** one PNG per image, with the same file name as the exported pack, at the slot's size or a whole multiple of it. Black and white with no anti-aliasing gives exactly what you drew. Greys and partial transparency are rounded and flagged on import, unless the image is set to be dithered.
- **Sources:** optionally, the source files (PSD, Aseprite, SVG) for later edits.
- **Fonts:** the font files with their licences, or links to them.
- **Phrases:** the wording, as text.

### Workflow

1. **Export** the current art:

   ```sh
   python3 tools/themes/art_pack.py export <key> art/<key>
   ```

   The folder has every image as a PNG, and a `MANIFEST.md` saying which slot each file fills and its size. Send it to the artist with this brief and the theme's sheet.
2. The artist redraws files in place, keeping the names.
3. **Import** the redrawn art. This copies it into `themes/<key>/art/` and rebuilds the theme's pack:

   ```sh
   python3 tools/themes/art_pack.py import <key> art/<key>
   ```

   Missing files and wrong sizes stop the import before anything is copied.
4. **Check:** run `tools/preview/run.sh` and look at `tools/preview/out/themes/<key>/` (Doodle's screens go to `tools/preview/out/`). Redraw the sheet, check the XIAO build size, then flash and look at the real panel. E-paper looks different from a screen.
5. **Stop the generator:** once imported, the artist's PNGs are the source, so don't run `tools/themes/make_<key>.py` for that theme again; it would overwrite them.

To add or remove faces, edit the lists under `art.mascot` in `theme.json`, then rebuild the pack.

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

## theme.json

Everything about a theme except its art, with the art referred to by file name. Copy an existing theme's file as a starting point; [`themes/kawaii/theme.json`](../themes/kawaii/theme.json) is a typical one.

| Field | What it is |
| --- | --- |
| `format` | Always `1` for now |
| `key` | Short name, the same as the folder: up to 15 of `a–z 0–9 - _`. Saved in the board's settings, so don't change it once released. |
| `name` | Shown on the settings page |
| `dark` | `true` for light ink on a black screen |
| `fonts` | Named fonts. Each has `font` (a URL, downloaded once and cached, or a file in the theme's folder), `size` in pixels, `bpp` (1, 2 or 4 bits per pixel) and `characters`, the only characters included. |
| `lettering` | Which named font fills each slot: `day`, `loud`, `temperature` and `small`; slots can share one. `capHeightPercent` is the capitals' height as a share of the ascent, or 0 to measure the "H". |
| `phrases` | The 9 phrases: `binsOut`, `lastKnown`, `tonightWord`, `todayWord`, `inside`, `batteryFlat`, `charge`, `plugIn`, `usbC` |
| `layout` | `spacing` down the speech panel (`introTop`, `introGap`, `dayGap`, `loudTop`, `loudGap`, see `src/ui/theme.h`) and `introOnBorder`. Optionally, where each part goes: `bubble`, `bins`, `mascot`, `weather`, `status` and `temperature`, with the defaults in `LAYOUT` in `tools/themes/build_pack.py`. Leave these out to use the standard layout. |
| `art` | The PNG in `art/` for each slot: `bubble`, `bubbleLoud`, `bins`, `weather`, `mascot` (lists for `ordinary`, `tonight` and `today`, in the order they're picked, then `worried` and `sleepy`) and `status`. `convert` sets how images become black and white (below). |
| `about` | Optional notes about the theme, for people; not built into the pack |

### Converting to black and white

The panel shows only black and white, so the pack builder converts each image. Set `convert` under `art` for the whole theme, or per image by giving an object instead of a file name: `{"file": "face_sleepy.png", "convert": "ordered"}`.

| `convert` | Result | Use for |
| --- | --- | --- |
| `threshold` (the default) | Each pixel darker than `level` (default 128) becomes ink | Line art and pixel art drawn in black and white |
| `ordered` | Greys become a regular dot pattern (8×8 Bayer) | Shading and soft art; even, screentone-like, and calm on e-paper |
| `diffuse` | Greys become scattered dots (Floyd–Steinberg) | Detailed or photographic art |

Larger images are averaged down to the slot's size first, so an artist can deliver smooth, anti-aliased art at 4× and have it converted cleanly. Check the result in the preview: fine detail below a pixel or two at the real size is lost.

## Building packs

```sh
python3 tools/themes/build_pack.py            # every theme in themes/themes.json
python3 tools/themes/build_pack.py kawaii     # one theme
python3 tools/themes/build_pack.py --out dist # also write <key>.theme files
```

It writes `components/theme_packs/pack_<key>.c` for every theme, and the catalogue listing them with their sizes and hashes. Commit those with the theme's source; CI checks they match. The first build converts the fonts with `lv_font_conv`, which needs Node.js; converted fonts are cached in `tools/themes/.cache/`. Nothing else needs installing, and it runs on any system. The drawing scripts (`make_<key>.py`) still need macOS.

## Flash budget

Only built-in themes take space in the firmware; the others are downloaded into a separate flash partition. The XIAO's app slot is the tight one (1.875MB): with only Doodle built in, the app is 1,656,956 bytes, leaving about 300KB. With all six built in, it was 1,829,412 bytes.

| Theme | Pack size |
| --- | --- |
| Doodle | 52,364 bytes (4-bit fonts) |
| Cyber | 37,924 bytes |
| Formal | 28,340 bytes (one seal per mood instead of 16 faces) |
| Kawaii pixel | 37,224 bytes |
| Manga | 39,712 bytes |
| Arcade | 33,788 bytes |

To keep themes small:

- Use 2-bit fonts, or 1-bit for pixel fonts. The panel is 1-bit, so 4-bit smoothing is mostly wasted.
- Pixel art can be drawn straight onto a grid with `Grid` in `tools/themes/art.py`, without the SVG step.
- Check pixel fonts in the preview before using them: Silkscreen came out with broken digits.
- For screentone, paint areas `LIGHT_TONE` or `DARK_TONE` (from `tools/themes/art.py`); they come out as exact dot patterns.
- Reuse the day font for the loud words where the style allows.
- Only include the characters each font needs.

## Adding a theme

1. Make a folder `themes/<key>/` with a `theme.json` (copy another theme's) and an `art/` folder.
2. Draw its images: with an artist (see [Workflow](#workflow)), or in a script like `tools/themes/make_cyber.py` (SVG line art) or `make_arcade.py` (pixel art), which write PNGs into `themes/<key>/art/`.
3. Add its key to the end of `themes` in `themes/themes.json`, then run `python3 tools/themes/build_pack.py <key>`. Boards download it from the next release; add it to `builtIn` only if it must work without a download.
4. Run `tools/preview/run.sh`; the theme's screens appear in `tools/preview/out/themes/<key>/`. Check that nothing touches the panel's edges, then tune `layout.spacing` and check the size of the XIAO build.
5. Make its sheet with `tools/themes/art_pack.py sheet`, and add it to [Theme sheets](#theme-sheets).
