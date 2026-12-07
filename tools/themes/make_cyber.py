#!/usr/bin/env python3
"""Generates the Cyber theme's images in components/theme_cyber/.

Crisp geometric line art: HUD panels with cut corners, wireframe weather, and
a robot mascot whose expressions are LED pixels on its visor. Drawn black on
white here; the firmware shows the theme light on a black screen. Run from the
repo root on macOS:
    python3 tools/themes/make_cyber.py

Coordinates in each drawing are final screen pixels.
"""
import math
import os
import sys

sys.path.insert(0, os.path.dirname(__file__))
from art import CANVAS, rasterise, scale_for, write_images  # noqa: E402

OUT = "components/theme_cyber"


def svg(w, h, body):
    k = scale_for(w, h)
    return (f'<svg xmlns="http://www.w3.org/2000/svg" width="{CANVAS}" height="{CANVAS}" viewBox="0 0 {CANVAS} {CANVAS}">'
            f'<rect width="{CANVAS}" height="{CANVAS}" fill="#fff"/>'
            f'<g transform="scale({k:.4f})" fill="none" stroke="#000" stroke-linejoin="miter" '
            f'stroke-linecap="square">{body}</g></svg>')


def line(d, w=2.4, fill="none"):
    return f'<path d="{d}" stroke-width="{w}" fill="{fill}"/>'


def solid(d):
    return f'<path d="{d}" fill="#000" stroke="none"/>'


def hole(d):
    """Cut out of whatever is under it: shows the screen."""
    return f'<path d="{d}" fill="#fff" stroke="none"/>'


def poly(points):
    return "M" + " L".join(f"{x:g} {y:g}" for x, y in points) + " Z"


def octagon(cx, cy, r):
    return poly([(cx + r * math.cos(a), cy + r * math.sin(a))
                 for a in (math.pi / 8 + i * math.pi / 4 for i in range(8))])


# Speech panel, 184x108: corners cut at the top left and bottom right, and a
# slanted tail down to the mascot. The intro line sits on the top edge, like a
# title; the loud panel has a tab there instead.
PANEL = "M18 5 L180 5 L180 74 L166 88 L60 88 L44 104 L46 88 L4 88 L4 19 Z"
TAB = poly([(116, 5), (122, 1), (170, 1), (176, 5)])
PANEL_INNER = "M20.5 9 L176 9 L176 72.5 L164.5 84 L8 84 L8 20.5 Z"
TICKS = "".join(solid(poly([(10 + i * 7, 92), (14 + i * 7, 92), (14 + i * 7, 96), (10 + i * 7, 96)])) for i in range(3))

# The mascot's visor: pixels on a 3px grid, drawn as holes in the lit visor.
CELL = 3


def pixels(pattern, cx, cy):
    """A pattern of rows ('#' lit), centred on (cx, cy)."""
    rows = pattern.strip("\n").split("\n")
    w, h = len(rows[0]) * CELL, len(rows) * CELL
    x0, y0 = round(cx - w / 2), round(cy - h / 2)
    out = ""
    for r, row in enumerate(rows):
        for c, ch in enumerate(row):
            if ch == "#":
                x, y = x0 + c * CELL, y0 + r * CELL
                out += f"M{x} {y} h{CELL} v{CELL} h-{CELL} Z "
    return hole(out) if out else ""


def mirror(pattern):
    return "\n".join(row[::-1] for row in pattern.strip("\n").split("\n"))


EYE_X, EYE_Y, MOUTH_Y = (31, 53), 36, 53

UP = """
..#..
.#.#.
#...#"""
BLOCK = """
###
###
###
###"""
DASH = "#####"
DOT = """
###
#.#
###"""
STAR = """
#.#.#
.###.
#####
.###.
#.#.#"""
HEART = """
.#.#.
#####
#####
.###.
..#.."""
BANG = """
##
##
##
..
##"""
CHECK = """
....#
...#.
#.#..
.#..."""
GT = """
#..
.#.
..#
.#.
#.."""
SHADE = """
#######
#######
.#####."""

SMILE = """
#.......#
.#######."""
SMALL_SMILE = """
#.....#
.#####."""
GRIN = """
###########
#.#.#.#.#.#
.#########."""
FLAT = "#######"
OPEN = """
#######
#######
.#####."""
RING = DOT
WAVY = """
.##..##..
#..##..##"""
SMIRK = """
.......#
#######."""
ZIGZAG = """
#...#...#
.#.#.#.#.
..#...#.."""


def face(left, right=None, mouth=None, mouth_x=42, eye_y=EYE_Y, extra=""):
    """Robot head with the given visor pixels, plus any extra line art."""
    right = right if right is not None else left
    head = (line("M8 24 L20 12 L64 12 L76 24 L76 70 L66 80 L18 80 L8 70 Z", 2.6)
            + solid(poly([(2, 36), (8, 36), (8, 56), (2, 56)])) + solid(poly([(76, 36), (82, 36), (82, 56), (76, 56)]))
            + line("M42 12 L42 6", 2.4) + solid(poly([(39, 0), (45, 0), (45, 5), (39, 5)]))
            + line("M33 69 L51 69 M33 74 L51 74", 1.6)  # speaker grille
            + solid("M16 28 L20 24 L64 24 L68 28 L68 58 L64 62 L20 62 L16 58 Z"))  # visor
    visor = pixels(left, EYE_X[0], eye_y) + pixels(right, EYE_X[1], eye_y)
    if mouth:
        visor += pixels(mouth, mouth_x, MOUTH_Y)
    return head + visor + extra


def music_note():
    return (line("M79 10 L79 1 L83 3", 1.8)
            + f'<ellipse cx="76.5" cy="10.5" rx="3" ry="2.2" fill="#000" stroke="none" transform="rotate(-20 76.5 10.5)"/>')


def sparkle(x, y, r=4):
    return line(f"M{x - r} {y} L{x + r} {y} M{x} {y - r} L{x} {y + r}", 1.8)


def heat():
    return "".join(line(f"M{x} 9 L{x + 3} 6 L{x} 3 L{x + 3} 0", 1.6) for x in (8, 15, 66, 73))


FACES = {
    # Ordinary days
    "happy": face(UP, mouth=SMILE),
    "wink": face(BLOCK, DASH, SMALL_SMILE),
    "grin": face(UP, mouth=GRIN),
    "scan": face(BLOCK, BLOCK, FLAT, extra=hole("M17 47 h50 v1.6 h-50 Z")),
    "shades": face(SHADE, mouth=SMIRK),
    "music": face(UP, mouth=RING, mouth_x=48, extra=music_note()),
    "glitch": (face(BLOCK, mirror(UP), ZIGZAG)
               + hole("M20 44 h14 v3 h-14 Z M44 30 h6 v3 h-6 Z M56 56 h9 v3 h-9 Z")),
    "hot": face(DASH, mouth=OPEN, extra=heat()),
    # Bin night
    "excited": face(STAR, mouth=GRIN),
    "alarm": face(BANG, mouth=OPEN, extra=line("M33 3 L28 0 M51 3 L56 0 M34 8 L28 8 M50 8 L56 8", 1.8)),
    "hearts": face(HEART, mouth=SMALL_SMILE),
    # Collection day
    "proud": face(CHECK, mouth=SMILE),
    "laugh": face(GT, mirror(GT), OPEN),
    "victory": face(UP, mouth=GRIN, extra=sparkle(6, 7) + sparkle(78, 7) + sparkle(13, 2, 2)),
    # Problems
    "worried": face(DOT, mouth=WAVY,
                     extra=line("M70 4 L72 1 L78 1 L80 4 L80 6 L75 9 L75 11", 1.8)
                     + solid(poly([(73.5, 13), (76.5, 13), (76.5, 16), (73.5, 16)]))),
    "sleepy": face(DASH, mouth=RING, eye_y=40,
                   extra=line("M64 1 L73 1 L64 10 L73 10", 2) + line("M76 0 L82 0 L76 6 L82 6", 1.6)),
}

# Weather, 84x70. Clouds are filled with paper so they hide the sun.
CLOUD = poly([(10, 46), (4, 40), (4, 34), (10, 28), (18, 28), (22, 20), (30, 14), (42, 14),
              (50, 20), (54, 26), (62, 26), (70, 34), (70, 40), (64, 46)])


def cloud(dx=0, dy=0, s=1.0):
    return f'<g transform="translate({dx} {dy}) scale({s})">{line(CLOUD, 2.6 / s, "#fff")}</g>'


def sun(cx, cy, r):
    out = line(octagon(cx, cy, r), 2.6) + solid(octagon(cx, cy, r * 0.4))
    for i in range(8):
        a = i * math.pi / 4
        out += line(f"M{cx + (r + 4) * math.cos(a):.1f} {cy + (r + 4) * math.sin(a):.1f} "
                    f"L{cx + (r + 9) * math.cos(a):.1f} {cy + (r + 9) * math.sin(a):.1f}", 2.6)
    return out


def rain_cloud():
    return cloud(6, -6, 0.95)


def asterisk(x, y, r):
    return line(f"M{x - r} {y} L{x + r} {y} M{x - r / 2} {y - r * 0.87:.1f} L{x + r / 2} {y + r * 0.87:.1f} "
                f"M{x - r / 2} {y + r * 0.87:.1f} L{x + r / 2} {y - r * 0.87:.1f}", 1.8)


WEATHER = {
    "clear": sun(42, 35, 14),
    "partly_cloudy": sun(54, 22, 10) + cloud(2, 14, 0.95),
    "cloudy": cloud(6, 4) + cloud(18, 16, 0.85),
    "fog": cloud(10, -4, 0.8) + "".join(
        f'<path d="M{8 + k * 4} {46 + k * 8} L{76 - k * 4} {46 + k * 8}" stroke-width="2.6" stroke-dasharray="10 5"/>'
        for k in range(3)),
    "drizzle": rain_cloud() + "".join(solid(poly([(x, y), (x + 3, y), (x + 3, y + 3), (x, y + 3)]))
                                      for x, y in [(21, 51), (33, 57), (45, 51), (57, 57), (27, 62), (51, 63)]),
    "rain": rain_cloud() + "".join(line(f"M{x} {y} L{x - 5} {y + 12}", 2.6) for x, y in [(24, 46), (36, 50), (48, 46), (60, 50)]),
    "snow": rain_cloud() + "".join(asterisk(x, y, 5) for x, y in [(24, 53), (40, 59), (56, 53)]),
    "thunder": rain_cloud() + line("M41 40 L33 54 L41 54 L35 67 L50 49 L42 49 L47 40 Z", 1.6, "#000"),
}


def triangle_arrows():
    """Three arrows chasing round a triangle, for recycling."""
    pts = [(17, 5), (31, 29), (3, 29)]
    out = ""
    for i in range(3):
        (x1, y1), (x2, y2) = pts[i], pts[(i + 1) % 3]
        sx, sy = x1 + (x2 - x1) * 0.18, y1 + (y2 - y1) * 0.18
        ex, ey = x1 + (x2 - x1) * 0.78, y1 + (y2 - y1) * 0.78
        dx, dy = (x2 - x1), (y2 - y1)
        n = math.hypot(dx, dy)
        ux, uy = dx / n, dy / n
        out += line(f"M{sx:.1f} {sy:.1f} L{ex:.1f} {ey:.1f}", 2.4)
        tip = (ex + ux * 4, ey + uy * 4)
        left = (ex - uy * 4, ey + ux * 4)
        right = (ex + uy * 4, ey - ux * 4)
        out += solid(poly([tip, left, right]))
    return out


BINS = {
    "rubbish": (line("M4 9 L30 9", 2.4) + line("M13 9 L13 5 L21 5 L21 9", 2)
                + line("M7 13 L27 13 L25 31 L9 31 Z", 2.4) + line("M13.5 17 L13.5 27 M17 17 L17 27 M20.5 17 L20.5 27", 1.8)),
    "recycling": triangle_arrows(),
    "food": (line("M17 11 L11 8 L5 12 L5 22 L11 30 L17 28 L23 30 L29 22 L29 12 L23 8 Z", 2.4)
             + line("M17 11 L18 4", 2) + solid(poly([(19, 6), (27, 3), (24, 9)]))),
}

STATUS = {
    "offline": (line("M3 9 L11 3 L19 9", 2) + line("M7 13 L11 10 L15 13", 2) + solid(poly([(9.5, 15.5), (12.5, 15.5), (12.5, 18.5), (9.5, 18.5)]))
                + line("M3 3 L19 19", 4.5).replace('stroke-width="4.5"', 'stroke="#fff" stroke-width="4.5"') + line("M3 3 L19 19", 1.8)),
    "battery": (line("M2 6 L17 6 L17 16 L2 16 Z", 1.8) + solid(poly([(18, 9), (20, 9), (20, 13), (18, 13)]))
                + solid(poly([(4, 8), (7, 8), (7, 14), (4, 14)]))),
    "stale": (line("M5 3 L17 3 L11 11 L17 19 L5 19 L11 11 Z", 1.8) + solid(poly([(8, 17.5), (14, 17.5), (11, 14)]))
              + line("M3 3 L19 3 M3 19 L19 19", 1.8)),
}

# Name -> (width, height, SVG body)
ART = {
    "panel": (184, 108, line(PANEL, 3) + line(PANEL_INNER, 1.2) + TICKS),
    "panel_loud": (184, 108, line(PANEL, 3, "#000") + solid(TAB)
                   + f'<path d="{PANEL_INNER}" stroke="#fff" stroke-width="1.4"/>' + TICKS),
}
ART.update({f"bin_{k}": (34, 34, v) for k, v in BINS.items()})
ART.update({f"weather_{k}": (84, 70, v) for k, v in WEATHER.items()})
ART.update({f"face_{k}": (84, 84, v) for k, v in FACES.items()})
ART.update({f"status_{k}": (22, 22, v) for k, v in STATUS.items()})


def main():
    def render(name, piece, tmp):
        w, h, body = piece
        return w, h, rasterise(svg(w, h, body), w, h, tmp)

    write_images(os.path.join(OUT, "cyber.c"), "tools/themes/make_cyber.py", "theme_cyber.h", "cyber", ART, render)


if __name__ == "__main__":
    main()
