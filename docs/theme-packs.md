# Theme pack format

A theme pack is one file holding everything a theme draws with: its art, fonts, wording and layout. `tools/themes/build_pack.py` builds it from a theme's folder in `themes/` (see [themes.md](themes.md)), and `src/ui/theme_pack.cpp` reads it.

The firmware uses a pack **in place**. Images and font tables are read straight from the pack, wherever it is (compiled into the firmware now, or a flash partition mapped into memory later), and only about 2KB of LVGL descriptors per theme go in RAM. The format is designed so the same loader can read packs that weren't built with the firmware:

- Everything is found by name, so new entries can be added without breaking older firmware, and older packs still load where newer firmware has defaults.
- A checksum covers the whole pack, and every offset, length and table is checked before use. A damaged or hostile pack is refused, never read outside its bounds. `tests/theme_pack_test.cpp` checks this with thousands of damaged packs under AddressSanitizer.
- The format number changes only for changes older firmware can't read.

All numbers are little-endian. Offsets are from the start of the pack.

## Built-in and downloaded packs

`themes/themes.json` lists every theme, and which are `builtIn`. The first theme is the default and must be built in. `build_pack.py` writes every pack to `components/theme_packs/pack_<key>.c`, plus `theme_catalog.c`, which lists every theme's key, name, size and SHA-256. The firmware compiles in the catalogue and the built-in packs only; the preview and tests define `THEME_PACKS_ALL` to compile in every pack.

Each release publishes every pack as `<key>.theme` (`build_pack.py --export`). When a theme that isn't built in is chosen, the board downloads it from its own release during the next refresh with Wi-Fi (`src/theme_store.cpp`):

- **Where:** `https://github.com/<repo>/releases/download/<version>/<key>.theme`. Development builds use the latest release's instead, and `THEME_DOWNLOAD_URL` in `src/config.h` points them anywhere for testing.
- **Checked:** the download must match the size and SHA-256 in the firmware's catalogue, so a board only draws packs released with its own firmware. After a firmware update that changes a pack, the stored copy no longer matches and is downloaded again.
- **Stored:** in the `themes` flash partition, one pack at a time; choosing another replaces it. The partition is 184KB on the XIAO (the end of its 4MB flash) and 1MB on the Waveshare prototyping board. Boards set up before it existed don't have it in their partition table, which an update can't change, so the firmware registers it at the same place at boot: unused flash on those boards.
- **Used in place:** the partition is mapped into memory and the theme drawn straight from it.
- **Until then:** the board draws the default theme. A failed download is retried after 6 hours, or straight away if a different theme is chosen.

## Header (16 bytes)

| Offset | Type | Field |
| --- | --- | --- |
| 0 | 4 bytes | Magic: `BTHM` |
| 4 | u16 | Format: 1 |
| 6 | u16 | Number of entries |
| 8 | u32 | Total size of the pack in bytes |
| 12 | u32 | CRC-32 (as zlib's) of bytes 16 to the end |

The pack must start on a 4-byte boundary. It can sit in a larger buffer, such as a flash partition; the total size says where it ends.

## Entries (16 bytes each, straight after the header)

| Offset | Type | Field |
| --- | --- | --- |
| 0 | u32 | Offset of the entry's name: UTF-8, ending in a zero byte |
| 4 | u8 | Type: 1 text, 2 number, 3 image, 4 font |
| 5 | 3 bytes | Zero |
| 8 | u32 | Offset of the entry's data (4-byte aligned, except text) |
| 12 | u32 | Length of the data |

Two entries can share data, for example when the day font also does the loud words.

- **Text:** UTF-8 ending in a zero byte, which is counted in the length.
- **Number:** an i32. Booleans are 0 or 1.

## Entry names

| Name | Type | Notes |
| --- | --- | --- |
| `key`, `name` | Text | The key is saved in the board's settings: up to 15 of `a–z 0–9 - _` |
| `dark`, `capHeightPercent` | Number | |
| `font.day`, `font.loud`, `font.temperature`, `font.small` | Font | |
| `text.binsOut`, `text.lastKnown`, `text.tonightWord`, `text.todayWord`, `text.inside`, `text.batteryFlat`, `text.charge`, `text.plugIn`, `text.usbC` | Text | |
| `layout.spacing.introTop`, `.introGap`, `.dayGap`, `.loudTop`, `.loudGap`; `layout.introOnBorder` | Number | |
| `text.bins.rubbish`, `.recycling`, `.food`; `text.skies.clear`, … `.thunder` | Text | Optional; needed only by a screen with bin labels or a `sky` part |
| `text.<name>` | Text | Other phrases, for `text` parts |
| `screen.count` | Number | How many parts the screen has, 1–64 |
| `screen.<n>.draw` | Text | Part `n` (from 0): `panel`, `heading`, `bins`, `mascot`, `status`, `weather`, `sky`, `text` or `art` |
| `screen.<n>.x`, `.y`, `.stepX`, `.stepY`, `.dx`, `.dy`, `.crowdedX` | Number | Optional, default 0; −400 to 400 |
| `screen.<n>.belowHeading`, `.labels`, `.cutOut` | Number | Optional, default 0 |
| `screen.<n>.when`, `.unless` | Text | Optional: states separated by commas |
| `screen.<n>.align`, `.font` | Text | Optional: default `centre` and `small` |
| `screen.<n>.text`, `.image` | Text | A `text` part's phrase name (`text.<name>`); an `art` part's image name (`img.art.<name>`) |
| `img.bubble`, `img.bubbleLoud` | Image | |
| `img.bin.rubbish`, `img.bin.recycling`, `img.bin.food` | Image | |
| `img.weather.clear`, `.partly_cloudy`, `.cloudy`, `.fog`, `.drizzle`, `.rain`, `.snow`, `.thunder` | Image | |
| `img.mascot.ordinary.0`, `.1`, … ; the same for `tonight` and `today` | Image | Numbered from 0 with no gaps, in the order they're picked; at least one each |
| `img.mascot.worried`, `img.mascot.sleepy` | Image | |
| `img.status.offline`, `img.status.battery`, `img.status.stale` | Image | |
| `img.art.<name>` | Image | Other art, for `art` parts |

Unknown names are ignored.

## Image

| Offset | Type | Field |
| --- | --- | --- |
| 0 | u16 | Width |
| 2 | u16 | Height |
| 4 | u8 | LVGL colour format: 7 (`I1`) is the only one so far |
| 5 | u8 | Zero |
| 6 | u16 | Bytes per row |
| 8 | | LVGL `I1` data: an 8-byte palette (transparent, then ink), then the rows, 1 bit per pixel, most significant bit first |

## Font

LVGL's own font tables (`lv_font_fmt_txt`), as `lv_font_conv` makes them, so LVGL can use them in place.

| Offset | Type | Field |
| --- | --- | --- |
| 0 | i16 | Line height |
| 2 | i16 | Baseline, from the bottom of the line |
| 4 | i8 | Underline position |
| 5 | u8 | Underline thickness |
| 6 | u8 | Bits per pixel: 1, 2, 4 or 8 |
| 7 | u8 | Bitmap format: 0 (plain) |
| 8 | u16 | Kerning scale |
| 10 | u16 | Number of character maps |
| 12 | u16 | Number of glyphs |
| 14 | u8 | Kerning: 0 none, 1 pairs, 2 classes |
| 15 | u8 | Zero |
| 16 | u32 | Glyph table: 8 bytes a glyph, 4-byte aligned. A u32 of the bitmap index (low 20 bits) and advance width (high 12), then box width, box height, x offset and y offset (u8, u8, i8, i8). This is `lv_font_fmt_txt_glyph_dsc_t` with `LV_FONT_FMT_TXT_LARGE` off. |
| 20 | u32 | Glyph bitmaps |
| 24 | u32 | Length of the bitmaps |
| 28 | u32 | Character maps, 20 bytes each (below) |
| 32 | u32 | Kerning table, or 0 |
| 36 | 4 bytes | Zero |

Each **character map**: u32 first character, u16 range length, u16 first glyph, u16 list length, u8 type (LVGL's `lv_font_fmt_txt_cmap_type_t`), u8 zero, u32 offset of the character list (u16s) or 0, u32 offset of the glyph offsets (u8s for type 0, u16s for type 1) or 0.

**Kerning pairs** (16 bytes): u32 pair count, u8 glyph id size (0: u8, 1: u16), 3 zero bytes, u32 offset of the glyph id pairs, u32 offset of the values (i8).

**Kerning classes** (16 bytes): u8 left class count, u8 right class count, u16 zero, u32 offset of the values (i8, left × right), u32 offset of the left class of each glyph (u8), u32 offset of the right class of each glyph (u8).

All of a font's tables lie inside its entry.
