#!/usr/bin/env python3
"""Generates the Kawaii pixel theme's images in themes/kawaii/art/.

Cute pixel art drawn straight onto a coarse grid and scaled up: a stepped
speech bubble with stitching and a heart, a little bin creature with blushing
cheeks as the mascot, and weather with tiny faces. Run from the repo
root:
    python3 tools/themes/make_kawaii.py
"""
import math
import os
import sys

sys.path.insert(0, os.path.dirname(__file__))
from art import Grid, box, disc, write_images  # noqa: E402

OUT = "themes/kawaii/art"

HEART = """
.#.#.
#####
#####
.###.
..#.."""
SMALL_HEART = """
#.#
###
.#."""
PLUS = """
.#.
###
.#."""


# Speech bubble: 92x54 cells at 2x = 184x108.
def bubble(loud):
    g = Grid(92, 54)
    body = box(1, 2, 89, 43, r=4)
    tail = {(x, y) for y in range(43, 53) for x in range(24 - (y - 43) // 2, 32 - (y - 43))}
    shape = body | tail
    # A drop shadow one cell down and right.
    g.fill({(x + 1, y + 1) for x, y in shape} - shape)
    g.outline(shape, fill=loud)
    # Stitching just inside the edge.
    stitch = box(4, 5, 86, 40, r=2)
    inner = box(5, 6, 85, 39, r=1)
    for x, y in stitch - inner:
        if (x + y) % 3 == 0:
            g.set(x, y, not loud)
    if not loud:
        g.sprite(HEART, 80, 8)
    return g


# The mascot: a little bin with a face, 28x28 cells at 3x = 84px.
LID = box(3, 5, 24, 7, r=1)
HANDLE = box(10, 2, 17, 5, r=1)
BODY = box(5, 8, 22, 26, r=3)
EYES = (10, 17)  # centres
EYE_Y = 14

EYE = """
##
##
##"""
HAPPY = """
.#.
#.#"""
CLOSED = "###"
STAR = """
..#..
.###.
#####
.###.
.#.#."""
GT = """
#..
.#.
..#
.#.
#.."""
DOT = """
##
##"""

CAT = """
#.#.#
.#.#."""
SMILE = """
#..#
.##."""
O = """
.##.
#..#
.##."""
OPEN = """
######
#....#
.####."""
BIG = """
#####
#####
.###."""
WAVY = """
.#.#.
#.#.#"""
FLAT = "##"


def mirror(pattern):
    return "\n".join(row[::-1] for row in pattern.strip("\n").split("\n"))


def mascot(left=EYE, right=None, mouth=CAT, blush=True, extra=None):
    g = Grid(28, 28)
    g.outline(HANDLE)
    g.outline(LID | BODY)
    g.outline(LID)  # the lid's lower edge, across the body
    g.outline(BODY - LID)
    right = right if right is not None else left
    g.sprite(left, EYES[0], EYE_Y, centre=True)
    g.sprite(right, EYES[1], EYE_Y, centre=True)
    if blush:
        g.rect(7, 17, 8, 17)
        g.rect(19, 17, 20, 17)
    g.sprite(mouth, 14, 19, centre=True)
    if extra:
        extra(g)
    return g


def bow(g):
    g.sprite("""
##...##
###.###
#######
###.###
##...##""", 19, 0)


def note(g):
    g.sprite("""
.###
.#.#
.#.#
##.#
##..""", 23, 9)


def sparkles(g):
    g.sprite(PLUS, 24, 9)
    g.sprite(PLUS, 0, 11)
    g.set(26, 15)


def hearts(g):
    g.sprite(SMALL_HEART, 24, 9)
    g.sprite(SMALL_HEART, 1, 10)


def confetti(g):
    for x, y in [(1, 1), (4, 0), (24, 1), (26, 4), (0, 12), (26, 12), (1, 18), (25, 20)]:
        g.set(x, y)
    g.sprite(PLUS, 24, 8)


def drop(g):
    g.sprite(""".#.
#.#
#.#
.#.""", 24, 9)
    g.sprite("..#\n##.", 8, 10)  # brows, raised in the middle
    g.sprite("#..\n.##", 17, 10)


def zzz(g):
    g.sprite("####\n..#.\n.#..\n####", 23, 0)
    g.sprite("###\n.#.\n###", 19, 1)


def shades(g):
    g.sprite("""
################
o######oo######o
o.####....####.o""", 6, 13)


def crown(g):
    g.rect(9, 0, 18, 4, False)  # in place of the handle
    g.sprite("""
#..#..#
##.#.##
#######
#o#o#o#""", 10, 1)


FACES = {
    # Ordinary days
    "happy": mascot(HAPPY, mouth=CAT),
    "smile": mascot(EYE, mouth=SMILE),
    "wink": mascot(EYE, HAPPY, SMILE),
    "bow": mascot(EYE, mouth=CAT, extra=bow),
    "music": mascot(HAPPY, mouth=O, extra=note),
    "sparkle": mascot(EYE, mouth=SMILE, extra=sparkles),
    "love": mascot(HAPPY, mouth=CAT, extra=hearts),
    "shades": mascot(DOT, mouth=SMILE, blush=False, extra=shades),
    # Bin night
    "excited": mascot(STAR, mouth=BIG),
    "hearts": mascot(HEART, mouth=CAT),
    "party": mascot(HAPPY, mouth=OPEN, extra=confetti),
    # Collection day
    "proud": mascot(EYE, mouth=BIG, extra=crown),
    "laugh": mascot(GT, mirror(GT), OPEN),
    "cheer": mascot(HAPPY, mouth=BIG, extra=sparkles),
    # Problems
    "worried": mascot(DOT, mouth=WAVY, blush=False, extra=drop),
    "sleepy": mascot(CLOSED, mouth=FLAT, extra=zzz),
}


# Weather: 28x23 cells at 3x = 84x69, in an 84x70 image.
def sun(g, cx, cy, r, face=True):
    g.outline(disc(cx, cy, r))
    for i in range(8):
        a = i * math.pi / 4
        for d in (r + 2, r + 3):
            g.set(round(cx + d * math.cos(a)), round(cy + d * math.sin(a)))
    if face:
        g.set(cx - 2, cy - 1)
        g.set(cx + 2, cy - 1)
        g.sprite("#.#\n.#.", cx - 1, cy + 1)


def cloud_cells(dx=0, dy=0):
    cells = disc(8, 12, 4) | disc(14, 9, 5) | disc(20, 12, 4) | box(4, 12, 24, 16, r=2)
    return {(x + dx, y + dy) for x, y in cells}


def cloud(g, dx=0, dy=0, face=None):
    g.outline(cloud_cells(dx, dy))
    if face:
        g.sprite(face, 14 + dx, 12 + dy, centre=True)


# Faces on the clouds
SMILEY = "#...#\n.....\n.###."
SAD = "#...#\n.....\n.###.\n#...#"
SLEEPY = "##.##\n.....\n..#.."
CROSS = "#...#\n.#.#.\n.....\n.###."


def weather(draw):
    g = Grid(28, 23)
    draw(g)
    return g


WEATHER = {
    "clear": weather(lambda g: sun(g, 14, 11, 6)),
    "partly_cloudy": weather(lambda g: (sun(g, 19, 7, 4, face=False), cloud(g, -3, 4, SMILEY))),
    "cloudy": weather(lambda g: (cloud(g, 3, -3), cloud(g, -3, 4, SMILEY))),
    "fog": weather(lambda g: (cloud(g, 0, -5, SLEEPY), [g.rect(x, y, x + 3, y) for y in (16, 18, 20)
                                                       for x in range(2 + y % 4, 26, 6)])),
    "drizzle": weather(lambda g: (cloud(g, 0, -4, SMILEY), [g.set(x, y) for x, y in
                                                         [(7, 16), (12, 18), (17, 16), (22, 18), (9, 21), (19, 21)]])),
    "rain": weather(lambda g: (cloud(g, 0, -4, SAD), [g.rect(x, y, x, y + 1) for x, y in
                                                    [(7, 15), (12, 18), (17, 15), (22, 18), (9, 20), (19, 20)]])),
    "snow": weather(lambda g: (cloud(g, 0, -4, SMILEY), [g.sprite("#.#\n.#.\n#.#", x, y) for x, y in
                                                       [(6, 16), (13, 19), (20, 16)]])),
    "thunder": weather(lambda g: (cloud(g, 0, -4, CROSS),
                                  g.sprite("...###\n..###.\n.#####\n...##.\n..##..\n.##...\n#.....", 11, 15))),
}


# Bins: 17x17 cells at 2x = 34px.

def rubbish():
    g = Grid(17, 17)
    g.outline(box(6, 1, 10, 3, r=1))
    g.outline(box(1, 3, 15, 4))
    g.outline(box(3, 5, 13, 15, r=2))
    for x in (6, 8, 10):
        g.rect(x, 8, x, 12)
    return g


def recycling():
    g = Grid(17, 17)
    ring = {(x, y) for x, y in disc(8, 8, 6.4) - disc(8, 8, 4.6)}
    gap = lambda x, y: abs(math.degrees(math.atan2(y - 8, x - 8))) < 25 or abs(math.degrees(math.atan2(y - 8, x - 8))) > 155
    g.fill({c for c in ring if not gap(*c)})
    g.sprite("#####\n.###.\n..#..", 12, 7, centre=True)  # arrowhead pointing down, right side
    g.sprite("..#..\n.###.\n#####", 4, 9, centre=True)   # pointing up, left side
    return g


def food():
    g = Grid(17, 17)
    apple = disc(5.5, 9.5, 4.8) | disc(10.5, 9.5, 4.8)
    g.outline(apple)
    g.set(8, 5, False)
    g.sprite("#\n#", 8, 2)
    g.sprite(".##\n##.", 9, 1)
    g.sprite("#\n#", 5, 8)  # shine
    return g


def garden():
    g = Grid(17, 17)
    # A leaf: where two discs overlap, pointing to the top right.
    leaf = disc(5.5, 5.5, 8.6) & disc(11.5, 11.5, 8.6)
    g.outline(leaf, solid_corners=True)
    g.line(5, 11, 11, 5)  # midrib
    g.line(1, 15, 5, 11)  # stem
    g.sprite("#\n#", 4, 8)  # shine
    return g


BINS = {"rubbish": rubbish(), "recycling": recycling(), "food": food(), "garden": garden()}


# Status icons: 11x11 cells at 2x = 22px.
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
.....#...oo
...........
..........."""),
    "battery": status("""
...........
...........
#########..
#.......#..
#.##....##.
#.##....##.
#.......#..
#########..
..........."""),
    "stale": status("""
...#####...
..#.....#..
.#...#...#.
#....#....#
#....#....#
#....###..#
#.........#
.#.......#.
..#.....#..
...#####..."""),
}

# Name -> (grid, scale, width, height)
ART = {"bubble": (bubble(False), 2, 184, 108), "bubble_loud": (bubble(True), 2, 184, 108)}
ART.update({f"bin_{k}": (v, 2, 34, 34) for k, v in BINS.items()})
ART.update({f"weather_{k}": (v, 3, 84, 70) for k, v in WEATHER.items()})
ART.update({f"face_{k}": (v, 3, 84, 84) for k, v in FACES.items()})
ART.update({f"status_{k}": (v, 2, 22, 22) for k, v in STATUS.items()})


def main():
    def render(name, piece, tmp):
        grid, scale, w, h = piece
        return w, h, grid.bits(scale, w, h)

    write_images(OUT, ART, render)


if __name__ == "__main__":
    main()
