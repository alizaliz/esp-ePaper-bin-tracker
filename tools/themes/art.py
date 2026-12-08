"""Shared by the theme art generators: rasterises SVG drawings and writes them
as LVGL 1-bit (I1) images with a transparent background, so the firmware can
draw them in any colour.

Rasterising uses macOS Quick Look and sips, so the generators run on macOS.
"""
import math
import os
import struct
import subprocess
import tempfile

CANVAS = 800  # every piece is rasterised at this size, then scaled down


def scale_for(w, h):
    return CANVAS / max(w, h)


# Drawing helpers for crisp (not hand-drawn) themes. Black is ink; white is
# paper, which comes out transparent.

def svg(w, h, body, linecap="square", linejoin="miter"):
    """A w x h drawing scaled up to the canvas, black lines on white."""
    k = scale_for(w, h)
    return (f'<svg xmlns="http://www.w3.org/2000/svg" width="{CANVAS}" height="{CANVAS}" viewBox="0 0 {CANVAS} {CANVAS}">'
            f'<rect width="{CANVAS}" height="{CANVAS}" fill="#fff"/>'
            f'<g transform="scale({k:.4f})" fill="none" stroke="#000" stroke-linejoin="{linejoin}" '
            f'stroke-linecap="{linecap}">{body}</g></svg>')


def line(d, w=2.4, fill="none"):
    return f'<path d="{d}" stroke-width="{w}" fill="{fill}"/>'


def solid(d):
    return f'<path d="{d}" fill="#000" stroke="none"/>'


def hole(d):
    """Cut out of whatever is under it: shows the screen."""
    return f'<path d="{d}" fill="#fff" stroke="none"/>'


def poly(points):
    return "M" + " L".join(f"{x:g} {y:g}" for x, y in points) + " Z"


def circle(cx, cy, r, w=0, fill="#000", stroke="#000"):
    """A filled disc, or a ring when w is given and fill is "none"."""
    return f'<circle cx="{cx}" cy="{cy}" r="{r}" fill="{fill}" stroke="{stroke if w else "none"}" stroke-width="{w}"/>'


# Screentone: areas painted in these colours in a drawing come out as dot
# patterns, exact to the pixel, instead of solid ink.
LIGHT_TONE = "#f00"  # sparse dots
DARK_TONE = "#00f"   # a checkerboard


def light_tone(x, y):
    return y % 2 == 0 and (x + y) % 4 == 0


def dark_tone(x, y):
    return (x + y) % 2 == 0


def rasterise(svg_text, w, h, tmp, threshold=150):
    """Renders the SVG and returns rows of booleans (True = black), w x h.
    A pixel is black when its average grey is below `threshold`; 150 is a
    little generous, so thin lines survive. Mostly red or blue pixels are
    screentone (LIGHT_TONE and DARK_TONE)."""
    src = os.path.join(tmp, "a.svg")
    with open(src, "w") as f:
        f.write(svg_text)
    subprocess.run(["qlmanage", "-t", "-s", str(CANVAS), "-o", tmp, src], capture_output=True, check=True)
    bmp = os.path.join(tmp, "a.bmp")
    subprocess.run(["sips", "-s", "format", "bmp", src + ".png", "--out", bmp], capture_output=True, check=True)
    d = open(bmp, "rb").read()
    off = struct.unpack_from("<I", d, 10)[0]
    bw, bh = struct.unpack_from("<ii", d, 18)
    bpp = struct.unpack_from("<H", d, 28)[0] // 8
    stride = (bw * bpp + 3) & ~3

    def rgb(x, y):
        base = off + ((abs(bh) - 1 - y) if bh > 0 else y) * stride + x * bpp
        return d[base + 2], d[base + 1], d[base]

    f = bw / CANVAS * scale_for(w, h)  # bitmap pixels per screen pixel
    rows = []
    for y in range(h):
        row = []
        for x in range(w):
            x0, x1, y0, y1 = int(x * f), int((x + 1) * f), int(y * f), int((y + 1) * f)
            px = [rgb(xx, yy) for yy in range(y0, max(y1, y0 + 1)) for xx in range(x0, max(x1, x0 + 1))]
            r, g, b = (sum(p[i] for p in px) / len(px) for i in range(3))
            if r - g > 128 and r - b > 128:
                row.append(light_tone(x, y))
            elif b - r > 128 and b - g > 128:
                row.append(dark_tone(x, y))
            else:
                row.append(0.299 * r + 0.587 * g + 0.114 * b < threshold)
        rows.append(row)
    return rows


def image_c(prefix, name, w, h, bits):
    """C source for one image named <prefix>_<name>."""
    stride = (w + 7) // 8
    # I1: a 2-colour ARGB8888 palette (index 0 transparent, 1 black), then
    # rows of 1-bit indices, most significant bit first.
    data = [0xFF, 0xFF, 0xFF, 0x00, 0x00, 0x00, 0x00, 0xFF]
    for row in bits:
        for b in range(stride):
            byte = 0
            for bit in range(8):
                x = b * 8 + bit
                if x < w and row[x]:
                    byte |= 0x80 >> bit
            data.append(byte)
    hexes = ", ".join(f"0x{v:02x}" for v in data)
    return [
        f"static const uint8_t {name}_data[] = {{{hexes}}};",
        f"const lv_image_dsc_t {prefix}_{name} = {{",
        f"    .header = {{.magic = LV_IMAGE_HEADER_MAGIC, .cf = LV_COLOR_FORMAT_I1, .flags = 0,",
        f"               .w = {w}, .h = {h}, .stride = {stride}}},",
        f"    .data_size = sizeof({name}_data),",
        f"    .data = {name}_data,",
        "};",
        "",
    ]


def write_images(path, generator, header, prefix, pieces, render):
    """Renders each piece with render(name, piece, tmp) -> (w, h, bits) and
    writes them all to one C file."""
    lines = [f"// Generated by {generator}; do not edit.", f'#include "{header}"', ""]
    with tempfile.TemporaryDirectory() as tmp:
        for name, piece in pieces.items():
            w, h, bits = render(name, piece, tmp)
            lines += image_c(prefix, name, w, h, bits)
    with open(path, "w") as f:
        f.write("\n".join(lines))
    print(f"wrote {len(pieces)} images to {path}")


class Grid:
    """Pixel art on a coarse grid, scaled up by a whole number. Cells are True
    for ink. Draw shapes as masks (sets of cells) and outline them, so later
    shapes hide what's behind them."""

    def __init__(self, w, h):
        self.w, self.h = w, h
        self.px = [[False] * w for _ in range(h)]

    def set(self, x, y, ink=True):
        if 0 <= x < self.w and 0 <= y < self.h:
            self.px[y][x] = ink

    def rect(self, x0, y0, x1, y1, ink=True):
        """Filled, corners inclusive."""
        for y in range(y0, y1 + 1):
            for x in range(x0, x1 + 1):
                self.set(x, y, ink)

    def line(self, x0, y0, x1, y1, ink=True):
        dx, dy = abs(x1 - x0), -abs(y1 - y0)
        sx, sy = (1 if x0 < x1 else -1), (1 if y0 < y1 else -1)
        err = dx + dy
        while True:
            self.set(x0, y0, ink)
            if (x0, y0) == (x1, y1):
                return
            e2 = 2 * err
            if e2 >= dy:
                err += dy
                x0 += sx
            if e2 <= dx:
                err += dx
                y0 += sy

    def sprite(self, pattern, x, y, centre=False):
        """Rows of '#' (ink), 'o' (paper) and '.' (leave alone). With centre,
        (x, y) is the middle of the pattern."""
        rows = pattern.strip("\n").split("\n")
        if centre:
            x = math.floor(x - len(rows[0]) / 2 + 0.5)
            y = math.floor(y - len(rows) / 2 + 0.5)
        for r, row in enumerate(rows):
            for c, ch in enumerate(row):
                if ch != ".":
                    self.set(x + c, y + r, ch == "#")

    def fill(self, mask, ink=True):
        for x, y in mask:
            self.set(x, y, ink)

    def outline(self, mask, fill=False, solid_corners=False):
        """Inks the mask's edge and clears (or inks) its inside. With
        solid_corners, diagonal neighbours count too, so curved edges stay
        joined up at large scales."""
        near = ((1, 0), (-1, 0), (0, 1), (0, -1))
        if solid_corners:
            near += ((1, 1), (1, -1), (-1, 1), (-1, -1))
        for x, y in mask:
            edge = any((x + dx, y + dy) not in mask for dx, dy in near)
            self.set(x, y, edge or fill)

    def bits(self, scale, w, h, ox=0, oy=0):
        """The grid scaled up, as rows of booleans w x h, offset by (ox, oy)
        screen pixels."""
        return [[(0 <= (x - ox) // scale < self.w and 0 <= (y - oy) // scale < self.h
                  and x >= ox and y >= oy and self.px[(y - oy) // scale][(x - ox) // scale])
                 for x in range(w)] for y in range(h)]


def disc(cx, cy, r):
    """Cells within r of (cx, cy)."""
    return {(x, y) for y in range(math.floor(cy - r), math.ceil(cy + r) + 1)
            for x in range(math.floor(cx - r), math.ceil(cx + r) + 1)
            if (x - cx) ** 2 + (y - cy) ** 2 <= r * r + r * 0.6}


def box(x0, y0, x1, y1, r=0):
    """Cells of a rectangle, corners inclusive, rounded by r cells."""
    cells = set()
    for y in range(y0, y1 + 1):
        for x in range(x0, x1 + 1):
            cx = min(max(x, x0 + r), x1 - r)
            cy = min(max(y, y0 + r), y1 - r)
            if (x - cx) ** 2 + (y - cy) ** 2 <= r * r + r * 0.6:
                cells.add((x, y))
    return cells
