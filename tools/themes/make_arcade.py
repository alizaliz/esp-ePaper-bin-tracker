#!/usr/bin/env python3
"""Generates the Arcade theme's images in components/theme_arcade/.

An original 80s arcade look, light on a black screen: a double-line cabinet
frame, a chunky 16x16 sprite hero with power-ups (coins, stars, hearts, a
trophy), and 8-bit weather. Drawn straight onto a pixel grid. Run from the
repo root:
    python3 tools/themes/make_arcade.py
"""
import math
import os
import sys

sys.path.insert(0, os.path.dirname(__file__))
from art import Grid, box, disc, write_images  # noqa: E402

OUT = "components/theme_arcade"


# Cabinet frame: 92x54 cells at 2x = 184x108. Two lines with cut corners and
# a stepped tail down to the hero. The intro sits on the top line.
def frame(loud):
    g = Grid(92, 54)
    outer = box(1, 2, 90, 43) - {(1, 2), (90, 2), (1, 43), (90, 43)}
    tail = {(x, y) for y in range(43, 53) for x in range(24 - (y - 43) // 2, 31 - (y - 43))}
    g.outline(outer | tail, fill=loud)
    inner = box(3, 4, 88, 41) - {(3, 4), (88, 4), (3, 41), (88, 41)}
    for x, y in inner:
        if any((x + dx, y + dy) not in inner for dx, dy in ((1, 0), (-1, 0), (0, 1), (0, -1))):
            g.set(x, y, not loud)
    return g


# The hero: a 16x16 sprite at 4x, placed in a 21x21 grid (84px) with room
# around it for power-ups.
HERO = """
................
.....######.....
....##o##o##....
...##########...
...#############
................
...##########...
..############..
..############..
..############..
..############..
...##########...
....########....
................
..####o##o####..
.##############."""
OX, OY = 2, 4  # where the sprite sits

# Features are cut out of the face.
EYES = {
    "open": [(5, 8), (5, 9), (10, 8), (10, 9)],
    "happy": [(4, 9), (5, 8), (6, 9), (9, 9), (10, 8), (11, 9)],
    "closed": [(4, 9), (5, 9), (6, 9), (9, 9), (10, 9), (11, 9)],
    "wink": [(5, 8), (5, 9), (9, 9), (10, 9), (11, 9)],
    "big": [(4, 8), (5, 8), (4, 9), (5, 9), (10, 8), (11, 8), (10, 9), (11, 9)],
    "aside": [(6, 8), (6, 9), (11, 8), (11, 9)],
    "shades": [(x, 8) for x in range(2, 14)] + [(3, 9), (4, 9), (5, 9), (6, 9), (9, 9), (10, 9), (11, 9), (12, 9)],
}
MOUTHS = {
    "smile": [(5, 10), (6, 11), (7, 11), (8, 11), (9, 11), (10, 10)],
    "grin": [(x, 10) for x in range(5, 11)] + [(x, 11) for x in range(6, 10)],
    "open": [(x, y) for x in range(6, 10) for y in (10, 11)],
    "o": [(7, 10), (8, 10), (7, 11), (8, 11)],
    "flat": [(x, 11) for x in range(6, 10)],
    "frown": [(5, 11), (6, 10), (7, 10), (8, 10), (9, 10), (10, 11)],
}

COIN = ".##.\n#o##\n#o##\n.##."
STAR = "..#..\n.###.\n#####\n.###.\n.#.#."
NOTE = ".###\n.#.#\n##.#\n##.."
BANG = "##\n##\n##\n..\n##"
UP = "..#..\n.###.\n#####\n.###.\n.###."
TROPHY = "#####\n#####\n.###.\n..#..\n.###."
HEART = "#.#\n###\n.#."
PLUS = ".#.\n###\n.#."
DROP = ".#.\n###\n###\n.#."
Z = "####\n..#.\n.#..\n####"
CROWN = "#..##..#\n########\n#o#oo#o#"


def hero(eyes, mouth, *extras):
    g = Grid(21, 21)
    g.sprite(HERO, OX, OY)
    for x, y in EYES[eyes] + MOUTHS[mouth]:
        g.set(OX + x, OY + y, False)
    for pattern, x, y in extras:
        g.sprite(pattern, x, y)
    return g


FACES = {
    # Ordinary days
    "smile": hero("open", "smile"),
    "happy": hero("happy", "smile"),
    "wink": hero("wink", "smile"),
    "grin": hero("open", "grin"),
    "cool": hero("shades", "smile"),
    "coin": hero("open", "grin", (COIN, 17, 0)),
    "whistle": hero("open", "o", (NOTE, 17, 0)),
    "power": hero("happy", "grin", (STAR, 16, 0)),
    # Bin night
    "alert": hero("big", "open", (BANG, 18, 0)),
    "level_up": hero("happy", "open", (UP, 16, 0)),
    "lives": hero("open", "smile", (HEART, 1, 0), (HEART, 5, 0), (HEART, 9, 0)),
    # Collection day
    "trophy": hero("happy", "grin", (TROPHY, 16, 0)),
    "crown": hero("happy", "smile", (CROWN, 6, 1)),
    "sparkle": hero("big", "grin", (PLUS, 0, 6), (PLUS, 18, 2), (PLUS, 18, 12)),
    # Problems
    "worried": hero("aside", "frown", (DROP, 18, 8)),
    "sleepy": hero("closed", "flat", (Z, 16, 0)),
}


# Weather: 21x17 cells at 4x = 84x68, in an 84x70 image.
def cloud_cells(dx=0, dy=0):
    cells = box(3, 8, 17, 12, r=1) | disc(7, 8, 2.5) | disc(11.5, 6.5, 3.5) | disc(15.5, 9, 2.5)
    return {(x + dx, y + dy) for x, y in cells}


def weather(*parts):
    g = Grid(21, 17)
    for part in parts:
        part(g)
    return g


SUN = """
....#....
.#.....#.
...###...
..#####..
#.#####.#
..#####..
...###...
.#.....#.
....#...."""


def sun(x, y):
    return lambda g: g.sprite(SUN, x, y)


def cloud(dx=0, dy=0):
    return lambda g: g.outline(cloud_cells(dx, dy), solid_corners=True)


def cells(points, pattern=None):
    def draw(g):
        for x, y in points:
            if pattern:
                g.sprite(pattern, x, y)
            else:
                g.set(x, y)
    return draw


WEATHER = {
    "clear": weather(sun(6, 4)),
    "partly_cloudy": weather(sun(11, 0), cloud(-2, 3)),
    "cloudy": weather(cloud(2, -2), cloud(-2, 3)),
    "fog": weather(cloud(0, -3), lambda g: [g.rect(x, y, x + 2, y) for y in (11, 13, 15)
                                           for x in range(1 + (y // 2) % 2 * 2, 20, 4)]),
    "drizzle": weather(cloud(0, -3), cells([(5, 11), (9, 13), (13, 11), (16, 13), (7, 15), (12, 15)])),
    "rain": weather(cloud(0, -3), cells([(5, 11), (9, 13), (13, 11), (16, 13), (7, 15), (12, 15)], "#\n#")),
    "snow": weather(cloud(0, -3), cells([(4, 11), (10, 13), (15, 11)], PLUS)),
    "thunder": weather(cloud(0, -3), cells([(8, 10)], "..##\n.##.\n####\n.##.\n##..")),
}


# Bins: 17x17 cells at 2x = 34px.
def rubbish():
    g = Grid(17, 17)
    g.outline(box(6, 1, 10, 3))
    g.rect(1, 3, 15, 4)
    g.outline(box(3, 5, 13, 15))
    for x in (6, 8, 10):
        g.rect(x, 7, x, 13)
    return g


def recycling():
    g = Grid(17, 17)
    ring = disc(8, 8, 6.4) - disc(8, 8, 4.6)
    angle = lambda x, y: abs(math.degrees(math.atan2(y - 8, x - 8)))
    g.fill({c for c in ring if 25 < angle(*c) < 155})
    g.sprite("#####\n.###.\n..#..", 12, 7, centre=True)
    g.sprite("..#..\n.###.\n#####", 4, 9, centre=True)
    return g


def food():
    g = Grid(17, 17)
    g.outline(box(3, 5, 13, 15, r=2) - {(8, 5)})
    g.sprite("#\n#", 8, 2)
    g.sprite(".##\n##.", 9, 1)
    g.rect(5, 8, 5, 10)
    return g


BINS = {"rubbish": rubbish(), "recycling": recycling(), "food": food()}


def status(pattern):
    g = Grid(11, 11)
    g.sprite(pattern, 0, 0)
    return g


STATUS = {
    "offline": status("""
oo.........
oo.#####...
..#oo...#..
.#..oo...#.
...###oo...
..#...#oo..
.....#..oo.
.....#...oo"""),
    "battery": status("""
...........
...........
#########..
#.......#..
#.##....##.
#.##....##.
#.......#..
#########.."""),
    "stale": status("""
.#########.
.#########.
..#.....#..
...#...#...
....#.#....
.....#.....
....#.#....
...#.#.#...
..#.###.#..
.#########.
.#########."""),
}

# Name -> (grid, scale, width, height)
ART = {"frame": (frame(False), 2, 184, 108), "frame_loud": (frame(True), 2, 184, 108)}
ART.update({f"bin_{k}": (v, 2, 34, 34) for k, v in BINS.items()})
ART.update({f"weather_{k}": (v, 4, 84, 70) for k, v in WEATHER.items()})
ART.update({f"face_{k}": (v, 4, 84, 84) for k, v in FACES.items()})
ART.update({f"status_{k}": (v, 2, 22, 22) for k, v in STATUS.items()})


def main():
    def render(name, piece, tmp):
        grid, scale, w, h = piece
        return w, h, grid.bits(scale, w, h)

    write_images(os.path.join(OUT, "arcade.c"), "tools/themes/make_arcade.py", "theme_arcade.h", "arcade", ART, render)


if __name__ == "__main__":
    main()
