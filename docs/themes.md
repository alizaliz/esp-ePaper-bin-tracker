# Themes

A theme is the art, lettering, wording and layout the screen is drawn with. Every theme has the same parts: a speech panel with the pickup day and bins, the mascot, the weather and status icons. The standard layout puts the panel at the top, the mascot below it and the weather beside the mascot; a theme can arrange its own (see [Screen layout](#screen-layout)). Themes are chosen on the settings page under **Look**.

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

Every theme fills the same slots, defined in [`src/ui/theme.h`](../src/ui/theme.h): 32 images, 3 or 4 fonts and 9 phrases. The sizes below are the standard layout's; a theme can choose its own (`art.sizes`), and add other art and words for its own layout. On the device, images are 1-bit with a transparent background. Draw them black on white; dark themes are recoloured to white on black.

| Slot | Count | Standard size (px) | Notes |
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

This is what a theme's art, lettering and layout have to do. It applies to new themes and to redrawing the current ones. A theme can use the standard layout, filling its slots, or lay out its own screen. Either way, the screen has to show the same things, and the art has to survive being shown at its real size in black and white.

### The display

- **Size:** 200×200 pixels on a panel about 27.6mm square, about 184 pixels per inch. One pixel is about 0.14mm, so a 2px line is about as thick as a fine pen line.
- **Colours:** black and white only. No greys, no colour and no anti-aliasing: every pixel is ink or paper.
- **Distance:** it's read at a glance, often from a few steps away, so the pickup day and whether it's bin night matter more than detail.
- **Still:** it redraws a couple of times a day, with no animation. Everything has to work as a still picture.
- **E-paper:** contrast is lower than on a monitor, and lines look a little lighter. Always check art on the real panel before calling it finished.

### What the screen must show

Every theme has to show all of this, whatever the layout. The parts that draw each item are described in [Screen layout](#screen-layout).

| What | When | Requirements |
| --- | --- | --- |
| **The pickup day**, "THU 9" (widest: "WED 30") | Always, except bin night and collection day in the standard heading | The largest, clearest text on the screen: capitals at least 18px tall |
| **Bin night and collection day** | The evening before a pickup ("Tonight"), and the pickup day ("Today") | Must look obviously different from an ordinary day across a room: a loud word, plus something big, such as a filled panel, a different mascot pose or burst lines. Most important signal on the screen. |
| **The bins going out** | Always: 1 to 3 of rubbish, recycling and food scraps | Each recognisable on its own at small size. The worst case is all three side by side. |
| **An intro**, such as "Bins out" | Ordinary days | Small text with the day |
| **Out of date** | The schedule couldn't be checked recently | A different intro ("Last known..."), the out-of-date status icon and the worried face |
| **Status icons** | Offline, low battery or out of date, any combination | Up to three at once; small but distinct |
| **The forecast** | When there's a forecast: 8 kinds of sky, and the midday temperature from "-9°" to "99°" | An icon per sky that can be told apart at a glance (drizzle from rain, cloudy from fog); the temperature has to stay readable over or beside it |
| **The indoor temperature** | No forecast: the board's own sensor, "9°" and "inside", or "--°" with no reading | Takes the forecast's place |
| **The mascot** | Always: a face for the day | Ordinary faces change daily; bin night, collection day, worried and sleepy have their own. A theme can make it small, but needs one. |
| **The charge screen** | The battery is flat | "Battery flat", the charge word, the battery icon, the sleepy face and "Plug me in"/"USB-C" |

Optionally, a layout can also name the bins under their icons, give the forecast in words ("Mostly sunny") and add fixed phrases or decorative art.

The previews render every state, including the worst cases: the widest day with all three bins, all three status icons with and without a forecast, no temperature at all, and the charge screen. A layout has to work in all of them.

Order of importance, for size and placement: the day and whether it's bin night, then the bins, then the weather, then the mascot and decoration, then the status icons.

### Designing a layout

1. **Mock up every state at 1×**, as 200×200 black-and-white images: an ordinary day, bin night, collection day, out of date with all three status icons, no forecast, and the charge screen. Concept sheets at large sizes are useful for the look, but a layout only works once it fits at 1×.
2. **Leave a margin** of at least 4px from the screen's edges, and keep 3px or more between text and lines.
3. **List the parts**, with their positions, for `layout.screen`. A developer can do this from the mockups.

What the device can and can't do today:

- **Text comes from fonts,** drawn by the device in one line per part. Never put words in images: they can't be translated, change size or be checked.
- **The heading** draws the intro and day on ordinary days, and only the loud word on bin night and collection day, centred on one point. Other words, such as "Tonight" under the day, can be separate `text` parts shown only in some states.
- **The bins** part shows only the bins going out, centred in a row (or a diagonal). There's no "not this week" picture of the other bins yet.
- **White is see-through.** Overlapping art shows whatever is under it through its white areas. To put one thing in front of another, such as paws over a box's edge, the art underneath must leave a gap there. The temperature is the exception: it gets a patch of paper behind it.
- **Images in a group share one size:** all the faces, all the weather icons, all the bins, all the status icons, and both panels. Choose each group's size in `art.sizes`.
- **The charge screen** uses the positions of the first panel, heading, mascot and weather parts.
- **On the loud panel,** the heading and the bins are drawn in the background colour so they can sit on solid ink. Turn this off per part if the loud panel isn't filled.

Ask a developer if the design needs something on this list: most are small changes.

### Art quality

The device shows exactly the pixels in the pack. These guidelines are what makes the difference between art that looks crisp at 200×200 and art that looks muddy.

**Work on the pixel grid**
- The best results come from drawing, or at least finishing, each image at 1× size. Art delivered at 2×–8× is averaged down, which keeps proportions but loses thin lines and makes curves uneven. Convert it, then clean up the 1× result by hand and deliver that as final; keep the large version as the source.
- Pixel art drawn on a grid looks crispest when the grid divides the image size exactly (Kawaii pixel uses 3×, Arcade 4×).

**Lines**
- Use a consistent line weight across the theme: 2px for outlines, 3px for the most important shapes (bins, the panel), and 1px only for small interior details.
- On dark themes, white lines on black look thinner: go a pixel heavier.
- Curves should step evenly (runs of 1, 1, 2, 2, 3 pixels, not 1, 3, 1, 2). Remove doubled pixels and little "L" corners on curves.
- Straight diagonals look cleanest at 45° or 2:1 slopes. Other angles look jagged at this size.

**Shapes and detail**
- Each icon must read from its outline alone: fill it solid black and check you can still tell what it is. Bins that share a shape need big, bold symbols on them, or labels.
- Details smaller than 2px vanish or look like dust. At an 84px face, make eyes at least 4px across and mouths at least 3px.
- Keep the mascot's head and body in exactly the same place in every face, so only the expression changes from day to day.
- Solid black areas are crisp and striking on e-paper. Use them for emphasis (the loud panel, filled bins), but keep fine detail away from large black areas.

**Greys and shading**
- The panel can only fake grey with patterns. Draw tone as screentone, dithering or hatching, or deliver greys and set the image to `ordered` or `diffuse` (see [Converting to black and white](#converting-to-black-and-white)). Otherwise, greys are rounded to black or white.
- Ordered dither (`ordered`) gives even, screentone-like tone and is the calmest on e-paper. Error diffusion (`diffuse`) suits detailed, photographic art.
- Keep tone areas at least about 6×6px, give them an outline, and never put tone behind text or thin lines.
- Two or three tone levels (25%, 50%, 75%) are plenty. More levels look like noise.

**Consistency**
- One set of rules across the theme: line weight, corner roundness, perspective, level of detail and amount of black.
- Icons in a set (weather, bins, status) should feel the same weight and sit on the same baseline.

**Text and art together**
- Keep a clear margin around text, at least 3px, and no tone or busy art behind it.
- Use fonts designed for screens at small sizes. At 12px capitals and below, a 1-bit pixel font, or a simple, sturdy sans, stays crisp; thin serifs and light weights break up.

**Checking**
- Run the previews (2× scale) and also view them at real size: about 2.8cm across on a screen.
- Flash and look at the real panel before signing off.

### Standard layout

The standard layout is the one every theme used before themes could lay out their own screen. Its slots have fixed sizes and places:

![Screen layout: where each image sits, and what is drawn over it](images/themes/layout.svg)

#### Speech panel (2 images, 184×108)

- It sits at the top of the screen, at (8, 4).
- **The tail** points down and left to the mascot; it must reach the bottom of the image around x 15–40.
- **The text area** has the intro line, then the day ("THU 8") or loud word ("TONIGHT"). It is centred on the panel's body, about 160px wide and 6–54px from the top of the image.
- **The bins** go below the text: three 34×34 icons, 42px apart and centred. They take up about the image's x 39–145, y 56–90.
- The body's border has to stay outside all of that. The dashed box in the diagram shows the area to keep clear.
- There are two versions:
  - an outline version for ordinary days;
  - a **loud** version for TONIGHT and TODAY. Make it filled solid (a shout burst, an inverted box, and so on).
- The theme can put the intro line **on the top border**, like a title. The device clears a strip behind the text, so leave the top border plain there.

#### Mascot (84×84 each)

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

#### Weather (8 images, 84×70)

- In order: clear, partly cloudy, cloudy, fog, drizzle, rain, snow and thunder.
- It sits at the lower right, at (112, 116).
- The midday temperature (such as "18°") is written over the **lower left**, on a background-coloured patch about 50×33 px. That covers about the image's x 0–38, y 43–70, or x 0–50 when all three status icons show. Put the main shape top right; rain and snow can run under the patch.
- The eight must still be easy to tell apart at a glance: drizzle from rain, cloudy from fog.

#### Bins (3 images, 34×34)

- Rubbish, recycling and food scraps.
- They need three clearly different shapes, since they show side by side at a small size.
- On the loud panel they are drawn in the background colour on solid ink, so they need to read inverted too.

#### Status icons (3 images, 22×22)

- Offline, low battery, and out of date.
- The battery icon also shows under CHARGE on the charge screen.

### Lettering

The device draws all text with fonts, so never put words into the images. A theme has four font slots. A theme with its own layout needs the same characters, plus any used by its other words (bin labels, sky words and phrases), and its own widths:

| Font | Size | Characters | Widest text it must fit (in the standard layout) |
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

- **Layout** (for a theme with its own layout): a 1× mockup of each state in [Designing a layout](#designing-a-layout), with each group's image size.
- **Images:** one PNG per image, with the same file name as the exported pack, at its size or a whole multiple of it. Black and white with no anti-aliasing gives exactly what you drew. Greys and partial transparency are rounded and flagged on import, unless the image is set to be dithered.
- **Sources:** the source files (PSD, Aseprite, SVG, or the large versions of downscaled art) for later edits.
- **Fonts:** the font files with their licences, or links to them.
- **Phrases:** the wording, as text, including any bin labels, sky words and other phrases the layout shows.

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
| `phrases` | The 9 phrases: `binsOut`, `lastKnown`, `tonightWord`, `todayWord`, `inside`, `batteryFlat`, `charge`, `plugIn`, `usbC`. Optionally, for a layout that shows them: `bins` (names for `rubbish`, `recycling` and `food`), `skies` (words for each weather, keyed as in `art.weather`), and other phrases of your own for `text` parts. |
| `layout` | `spacing` down the speech panel's heading (`introTop`, `introGap`, `dayGap`, `loudTop`, `loudGap`, see `src/ui/theme.h`) and `introOnBorder`. Optionally `screen`, the theme's own layout (see [Screen layout](#screen-layout)); leave it out for the standard one. |
| `art` | The PNG in `art/` for each slot: `bubble`, `bubbleLoud`, `bins`, `weather`, `mascot` (lists for `ordinary`, `tonight` and `today`, in the order they're picked, then `worried` and `sleepy`) and `status`. `convert` sets how images become black and white (below). Optionally `sizes`, the theme's own size for any of `bubble`, `bin`, `weather`, `mascot` and `status` as `[width, height]`, and `extra`, other art for `art` parts: `{"stars": {"file": "stars.png", "size": [40, 20]}}`. |
| `about` | Optional notes about the theme, for people; not built into the pack |

### Converting to black and white

The panel shows only black and white, so the pack builder converts each image. Set `convert` under `art` for the whole theme, or per image by giving an object instead of a file name: `{"file": "face_sleepy.png", "convert": "ordered"}`.

| `convert` | Result | Use for |
| --- | --- | --- |
| `threshold` (the default) | Each pixel darker than `level` (default 128) becomes ink | Line art and pixel art drawn in black and white |
| `ordered` | Greys become a regular dot pattern (8×8 Bayer) | Shading and soft art; even, screentone-like, and calm on e-paper |
| `diffuse` | Greys become scattered dots (Floyd–Steinberg) | Detailed or photographic art |

Larger images are averaged down to the slot's size first, so an artist can deliver smooth, anti-aliased art at 4× and have it converted cleanly. Check the result in the preview: fine detail below a pixel or two at the real size is lost.

## Screen layout

`layout.screen` lists the parts of the main screen, drawn in order, so later parts go on top of earlier ones. Without it, a theme gets the standard layout, `DEFAULT_SCREEN` in [`tools/themes/build_pack.py`](../tools/themes/build_pack.py):

```json
"screen": [
  {"draw": "panel", "x": 8, "y": 4},
  {"draw": "heading", "x": 100, "y": 4},
  {"draw": "bins", "x": 100, "y": 0, "belowHeading": true, "stepX": 42},
  {"draw": "mascot", "x": 8, "y": 112},
  {"draw": "status", "x": 90, "y": 116, "stepY": 25},
  {"draw": "weather", "x": 112, "y": 116, "dx": -8, "dy": 46, "crowdedX": 3}
]
```

Positions are pixels from the screen's top left; it's 200×200.

| Part | Draws | Takes |
| --- | --- | --- |
| `panel` | The speech panel, the filled one on bin night and collection day | `x`, `y`: its top left |
| `heading` | The intro and the day ("bins out!", "THU 8"), or the loud word, spaced by `layout.spacing` | `x`: the centre; `y`: what the spacing counts from, usually the panel's top |
| `bins` | The bins going out, centred | `x`: the centre; `y`: the icons' top, or with `belowHeading` the gap below the heading; `stepX`, `stepY`: between icons; `labels`: name each bin below it, `dy` below the icon, in `font` |
| `mascot` | The day's face | `x`, `y` |
| `status` | The status icons that apply (offline, low battery, out of date) | `x`, `y`: the first icon; `stepX`, `stepY`: to the next |
| `weather` | The forecast icon with the temperature over it; without a forecast, the indoor temperature, large | `x`, `y`: the icon; `dx`, `dy`: the temperature from the icon; `crowdedX` instead of `dx` when three status icons show |
| `sky` | The forecast in words (`phrases.skies`), if there's a forecast | `x`, `y`, `align`, `font` |
| `text` | One of the theme's phrases | `text`: the phrase's name; `x`, `y`, `align`, `font` |
| `art` | An image from `art.extra` | `image`: its name; `x`, `y` |

- **Text:** for `sky`, `text` and bin labels, `y` is the top of the capitals and `align` (`left`, `centre` or `right`, default centre) says whether `x` is the left edge, the middle or the right edge. `font` is a lettering slot: `day`, `loud`, `temperature` or `small` (the default).
- **On the loud panel:** the heading and the bins are drawn in the background colour on bin night and collection day, cut out of the filled panel. Give a part `"cutOut": false` to keep it in ink.
- **States:** any part can have `when`, states that must all hold for it to be drawn, and `unless`, states that must not: for example `"when": "loud"`, or `"unless": ["stale", "offline"]`. The states are `tonight`, `today`, `loud` (either of them), `stale` (the schedule may be out of date), `offline`, `lowBattery`, `forecast` (there's a forecast) and `problem` (any status icon is showing).
- **Required:** a `panel`, `heading`, `mascot` and `weather`. The charge screen uses their positions.
- **Checks:** the pack builder refuses art placed off the screen, and anything a part needs that the theme doesn't have. Text widths depend on the lettering, so the previews check those: `tools/preview/run.sh` warns about anything off the screen, and CI fails on it. Nothing checks that parts don't overlap, since some overlaps are on purpose (the temperature over the weather icon); look at the previews.

## Building packs

```sh
python3 tools/themes/build_pack.py            # every theme in themes/themes.json
python3 tools/themes/build_pack.py kawaii     # one theme
python3 tools/themes/build_pack.py --out dist # also write <key>.theme files
```

It writes `components/theme_packs/pack_<key>.c` for every theme, and the catalogue listing them with their sizes and hashes. Commit those with the theme's source; CI checks they match. The first build converts the fonts with `lv_font_conv`, which needs Node.js; converted fonts are cached in `tools/themes/.cache/`. Nothing else needs installing, and it runs on any system. The drawing scripts (`make_<key>.py`) still need macOS.

## Flash budget

Only built-in themes take space in the firmware; the others are downloaded into a separate flash partition. The XIAO's app slot is the tight one (1.875MB): with only Doodle built in, the app is 1,661,402 bytes, leaving about 300KB. With all six built in, it was 1,829,412 bytes.

| Theme | Pack size |
| --- | --- |
| Doodle | 52,744 bytes (4-bit fonts) |
| Cyber | 38,304 bytes |
| Formal | 28,724 bytes (one seal per mood instead of 16 faces) |
| Kawaii pixel | 37,604 bytes |
| Manga | 40,092 bytes |
| Arcade | 34,168 bytes |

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
4. Run `tools/preview/run.sh`; the theme's screens appear in `tools/preview/out/themes/<key>/`. Check that nothing touches the panel's edges, then tune `layout.spacing` (and `layout.screen`, for a layout of its own) and check the size of the XIAO build.
5. Make its sheet with `tools/themes/art_pack.py sheet`, and add it to [Theme sheets](#theme-sheets).
