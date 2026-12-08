#!/usr/bin/env python3
"""Moves a theme's art between the firmware and PNG files, for working with
an artist. Run from the repo root:

    python3 tools/themes/art_pack.py export <theme> <folder>
        Writes every image as a PNG at its exact size, black ink on white,
        with MANIFEST.md saying which slot each file fills.
    python3 tools/themes/art_pack.py import <theme> <folder>
        Reads the PNGs back (same names and sizes, any PNG format) and
        rewrites the theme's images in components/. Needs macOS (sips).
    python3 tools/themes/art_pack.py sheet <theme> <file.svg>
        Draws a review sheet: the screens, then every image and font in the
        theme's colours. Run tools/preview/run.sh first.

Themes: doodle, cyber, formal, kawaii, manga, arcade. After importing, the
theme's generator script (tools/themes/make_<theme>.py) would overwrite the
artist's work, so stop running it for that theme.
"""
import base64
import os
import re
import struct
import subprocess
import sys
import tempfile
import zlib

sys.path.insert(0, os.path.dirname(__file__))
from art import image_c  # noqa: E402

SKIES = ["clear", "partly_cloudy", "cloudy", "fog", "drizzle", "rain", "snow", "thunder"]


def theme_files(key):
    """The theme's C images, C++ theme definition and preview folder."""
    if key == "doodle":
        return "components/doodles/doodles.c", "src/ui/theme_doodle.cpp", "tools/preview/out"
    return f"components/theme_{key}/{key}.c", f"src/ui/theme_{key}.cpp", f"tools/preview/out/themes/{key}"


def read_images(c_file):
    """Name -> (w, h, rows of booleans), in file order; and the C prefix and
    header."""
    src = open(c_file).read()
    header = re.search(r'#include "([^"]+)"', src).group(1)
    images, prefix = {}, None
    for m in re.finditer(r"static const uint8_t (\w+)_data\[\] = \{([^}]*)\};\s*"
                         r"const lv_image_dsc_t (\w+) = \{.*?\.w = (\d+), \.h = (\d+)", src, re.S):
        name, data, symbol, w, h = m.group(1), m.group(2), m.group(3), int(m.group(4)), int(m.group(5))
        prefix = symbol[: -len(name) - 1]
        raw = [int(v, 16) for v in re.findall(r"0x([0-9a-f]{2})", data)][8:]  # skip the palette
        stride = (w + 7) // 8
        rows = [[bool(raw[y * stride + x // 8] & (0x80 >> (x % 8))) for x in range(w)] for y in range(h)]
        images[name] = (w, h, rows)
    return images, prefix, header


def read_slots(cpp_file, prefix):
    """Image name -> (slot, description) from the theme definition."""
    src = open(cpp_file).read()
    strip = lambda symbol: symbol[len(prefix) + 1:]
    slots = {}
    groups = {"ORDINARY": "Mascot, ordinary days", "TONIGHT": "Mascot, bin night", "TODAY": "Mascot, collection day"}
    for group, label in groups.items():
        m = re.search(rf"{group}\[\] = \{{(.*?)\}};", src, re.S)
        for symbol in re.findall(r"&(\w+)", m.group(1)):
            slots.setdefault(strip(symbol), (label, "84x84"))
    fields = {"bubble": ("Speech panel", "184x108, outline"), "bubbleLoud": ("Speech panel", "184x108, filled, for TONIGHT and TODAY"),
              "worried": ("Mascot, worried", "84x84, offline or out of date"),
              "sleepy": ("Mascot, sleepy", "84x84, low battery and the charge screen"),
              "offline": ("Status icon", "22x22, offline"), "battery": ("Status icon", "22x22, low battery"),
              "stale": ("Status icon", "22x22, out of date")}
    for field, (label, desc) in fields.items():
        m = re.search(rf"\.{field} = &(\w+)", src)
        slots[strip(m.group(1))] = (label, desc)
    bins = re.findall(r"&(\w+)", re.search(r"\.bins = \{(.*?)\}", src, re.S).group(1))
    for symbol, what in zip(bins, ["rubbish", "recycling", "food scraps"]):
        slots[strip(symbol)] = ("Bin", f"34x34, {what}")
    weather = re.findall(r"&(\w+)", re.search(r"\.weather = \{(.*?)\}", src, re.S).group(1))
    for symbol, sky in zip(weather, SKIES):
        slots[strip(symbol)] = ("Weather", f"84x70, {sky.replace('_', ' ')}")
    dark = re.search(r"\.dark = (true|false)", src).group(1) == "true"
    name = re.search(r'\.name = "([^"]+)"', src).group(1)
    return slots, dark, name


def png(rows, ink=(0, 0, 0), paper=(255, 255, 255)):
    """An RGB PNG of rows of booleans."""
    h, w = len(rows), len(rows[0])
    raw = b"".join(b"\0" + b"".join(bytes(ink if c else paper) for c in row) for row in rows)

    def chunk(kind, data):
        return struct.pack(">I", len(data)) + kind + data + struct.pack(">I", zlib.crc32(kind + data))
    return (b"\x89PNG\r\n\x1a\n" + chunk(b"IHDR", struct.pack(">IIBBBBB", w, h, 8, 2, 0, 0, 0))
            + chunk(b"IDAT", zlib.compress(raw, 9)) + chunk(b"IEND", b""))


def read_png(path, tmp):
    """Rows of booleans (True = ink) from any PNG: dark, opaque pixels are
    ink. Returns the rows and how many pixels weren't clearly black or white."""
    bmp = os.path.join(tmp, "a.bmp")
    subprocess.run(["sips", "-s", "format", "bmp", path, "--out", bmp], capture_output=True, check=True)
    d = open(bmp, "rb").read()
    off = struct.unpack_from("<I", d, 10)[0]
    bw, bh = struct.unpack_from("<ii", d, 18)
    bpp = struct.unpack_from("<H", d, 28)[0] // 8
    stride = (bw * bpp + 3) & ~3
    rows, unclear = [], 0
    for y in range(abs(bh)):
        row = []
        for x in range(bw):
            base = off + ((abs(bh) - 1 - y) if bh > 0 else y) * stride + x * bpp
            grey = 0.299 * d[base + 2] + 0.587 * d[base + 1] + 0.114 * d[base]
            alpha = d[base + 3] if bpp == 4 else 255
            if 40 < grey < 215 or 40 < alpha < 215:
                unclear += 1
            row.append(alpha >= 128 and grey < 128)
        rows.append(row)
    return rows, unclear


def export(key, folder):
    c_file, cpp_file, _ = theme_files(key)
    images, prefix, _ = read_images(c_file)
    slots, dark, name = read_slots(cpp_file, prefix)
    os.makedirs(folder, exist_ok=True)
    lines = [f"# {name} theme art", "",
             "Every file is 1-bit: black is ink, white is background (transparent on the device). "
             + ("This theme is drawn white on a black screen, so ink shows white. " if dark else "")
             + "Keep each file's name and size. See docs/themes.md for the full brief.", "",
             "| File | Slot | Size and use |", "| --- | --- | --- |"]
    for img, (w, h, rows) in images.items():
        open(os.path.join(folder, f"{img}.png"), "wb").write(png(rows))
        slot, desc = slots.get(img, ("Unused", f"{w}x{h}"))
        lines.append(f"| `{img}.png` | {slot} | {desc} |")
    open(os.path.join(folder, "MANIFEST.md"), "w").write("\n".join(lines) + "\n")
    print(f"wrote {len(images)} PNGs and MANIFEST.md to {folder}/")


def import_(key, folder):
    c_file, _, _ = theme_files(key)
    images, prefix, header = read_images(c_file)
    problems, lines = [], [f"// Imported by tools/themes/art_pack.py; do not edit.", f'#include "{header}"', ""]
    with tempfile.TemporaryDirectory() as tmp:
        for img, (w, h, _) in images.items():
            path = os.path.join(folder, f"{img}.png")
            if not os.path.exists(path):
                problems.append(f"{img}.png is missing")
                continue
            rows, unclear = read_png(path, tmp)
            if (len(rows[0]), len(rows)) != (w, h):
                problems.append(f"{img}.png is {len(rows[0])}x{len(rows)}, not {w}x{h}")
                continue
            if unclear:
                print(f"note: {img}.png has {unclear} grey or part-transparent pixels; they were rounded to black or white")
            lines += image_c(prefix, img, w, h, rows)
    extra = sorted(set(f[:-4] for f in os.listdir(folder) if f.endswith(".png")) - set(images))
    if extra:
        print("note: not used: " + ", ".join(f"{e}.png" for e in extra))
    if problems:
        sys.exit("nothing imported:\n  " + "\n  ".join(problems))
    open(c_file, "w").write("\n".join(lines))
    print(f"imported {len(images)} images into {c_file}")


def sheet(key, out):
    c_file, cpp_file, preview = theme_files(key)
    images, prefix, _ = read_images(c_file)
    slots, dark, name = read_slots(cpp_file, prefix)
    ink, paper = ((255, 255, 255), (0, 0, 0)) if dark else ((0, 0, 0), (255, 255, 255))
    width, scale, parts, y = 960, 2, [], 40

    def uri(data):
        return "data:image/png;base64," + base64.b64encode(data).decode()

    def heading(text, sub=""):
        nonlocal y
        parts.append(f'<text x="30" y="{y}" class="h">{text}</text>')
        if sub:
            parts.append(f'<text x="30" y="{y + 20}" class="s">{sub}</text>')
        y += 36 if sub else 20

    parts.append(f'<text x="30" y="{y}" class="title">{name} theme</text>')
    y += 34

    heading("Screens", "As drawn on the 200x200 panel")
    screens = ["upcoming", "tonight", "today", "stale", "offline", "charge"]
    for i, s in enumerate(screens):
        x = 30 + i * 152
        parts.append(f'<image x="{x}" y="{y}" width="140" height="140" href="{uri(open(f"{preview}/{s}.png", "rb").read())}"/>')
        parts.append(f'<text x="{x + 70}" y="{y + 158}" class="s" text-anchor="middle">{s.replace("_", " ")}</text>')
    y += 190

    order = ["Speech panel", "Mascot, ordinary days", "Mascot, bin night", "Mascot, collection day",
             "Mascot, worried", "Mascot, sleepy", "Weather", "Bin", "Status icon"]
    groups = [("Speech panel", ["Speech panel"]), ("Mascot", order[1:6]), ("Weather", ["Weather"]),
              ("Bins and status icons", ["Bin", "Status icon"])]
    for title, members in groups:
        heading(title, "File name, then its slot" if title == "Mascot" else "")
        names = [n for m in members for n in images if slots.get(n, ("",))[0] == m]
        x, row_h = 30, 0
        for n in names:
            w, h, rows = images[n]
            pw, ph = w * scale, h * scale
            if x + max(pw, len(n) * 7.3 + 20) > width - 30:
                x, y = 30, y + row_h + 44
                row_h = 0
            parts.append(f'<rect x="{x - 3}" y="{y - 3}" width="{pw + 6}" height="{ph + 6}" class="tile"/>')
            parts.append(f'<image x="{x}" y="{y}" width="{pw}" height="{ph}" href="{uri(png(rows, ink, paper))}"/>')
            parts.append(f'<text x="{x}" y="{y + ph + 18}" class="s">{n}.png</text>')
            if title == "Mascot":
                parts.append(f'<text x="{x}" y="{y + ph + 33}" class="s">{slots[n][0].split(", ")[1]}</text>')
            x += max(pw, len(n) * 7.3 + 20) + 16
            row_h = max(row_h, ph)
        y += row_h + (64 if title == "Mascot" else 50)

    heading("Lettering", "Each font with the text it has to show")
    for i in (1, 2):
        parts.append(f'<image x="{30 + (i - 1) * 300}" y="{y}" width="280" height="280" '
                     f'href="{uri(open(f"{preview}/lettering_{i}.png", "rb").read())}"/>')
    y += 300

    svg = f'''<svg xmlns="http://www.w3.org/2000/svg" width="{width}" height="{y}" viewBox="0 0 {width} {y}">
<style>
  svg {{ --surface: #ffffff; --ink: #1f2328; --ink2: #59636e; --tile: #d1d9e0; }}
  @media (prefers-color-scheme: dark) {{ svg {{ --surface: #0d1117; --ink: #f0f6fc; --ink2: #9198a1; --tile: #3d444d; }} }}
  .title {{ font: 700 24px -apple-system, "Segoe UI", Helvetica, Arial, sans-serif; fill: var(--ink); }}
  .h {{ font: 700 17px -apple-system, "Segoe UI", Helvetica, Arial, sans-serif; fill: var(--ink); }}
  .s {{ font: 12px ui-monospace, SFMono-Regular, Menlo, monospace; fill: var(--ink2); }}
  .tile {{ fill: var(--tile); }}
  image {{ image-rendering: pixelated; }}
</style>
<rect width="{width}" height="{y}" fill="var(--surface)"/>
{"".join(parts)}
</svg>
'''
    os.makedirs(os.path.dirname(out) or ".", exist_ok=True)
    open(out, "w").write(svg)
    print(f"wrote {out}")


def main():
    if len(sys.argv) != 4 or sys.argv[1] not in ("export", "import", "sheet"):
        sys.exit(__doc__)
    command, key, path = sys.argv[1:]
    {"export": export, "import": import_, "sheet": sheet}[command](key, path)


if __name__ == "__main__":
    main()
