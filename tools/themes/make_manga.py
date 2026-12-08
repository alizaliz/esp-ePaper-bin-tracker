#!/usr/bin/env python3
"""Generates the Manga theme's images in components/theme_manga/.

Comic ink: a round speech balloon, a jagged shout balloon for TONIGHT and
TODAY, a big-eyed character with manga symbols (sweat drops, sparkles, blush
lines, a sleep bubble), and weather drawn with screentone and speed lines.
Run from the repo root on macOS:
    python3 tools/themes/make_manga.py

Coordinates in each drawing are final screen pixels.
"""
import math
import os
import sys

sys.path.insert(0, os.path.dirname(__file__))
from art import DARK_TONE, LIGHT_TONE, circle, hole, line, poly, rasterise, solid, svg, write_images  # noqa: E402

OUT = "components/theme_manga"


def stroke(d, w=2.2, colour="#000"):
    return f'<path d="{d}" stroke="{colour}" stroke-width="{w}" fill="none"/>'


def tone(d, colour=LIGHT_TONE):
    return f'<path d="{d}" fill="{colour}" stroke="none"/>'


def star4(x, y, r, inner=0.28):
    """A four-pointed sparkle."""
    k = r * inner
    return solid(f"M{x} {y - r} Q{x + k} {y - k} {x + r} {y} Q{x + k} {y + k} {x} {y + r} "
                 f"Q{x - k} {y + k} {x - r} {y} Q{x - k} {y - k} {x} {y - r} Z")


# Speech balloons, 184x108, tail at the lower left.
BALLOON = ("M30 5 L154 5 C172 5 181 16 181 32 L181 60 C181 77 171 87 152 87 L66 87 "
           "C58 95 48 101 34 106 C42 98 46 93 48 87 L32 87 C13 87 3 77 3 60 L3 32 C3 16 12 5 30 5 Z")


def shout():
    """A jagged burst: a squarish shape with short spikes, and a long one down
    to the mascot."""
    cx, cy = 92, 46
    pts = []
    n = 34
    for i in range(n * 2):
        a = i * math.pi / n
        c, s = math.cos(a), math.sin(a)
        # A superellipse, so the middle stays wide enough for the words.
        e = 8
        rx, ry = (88, 44) if i % 2 == 0 else (80, 38)
        k = (abs(c) ** e + abs(s) ** e) ** (-1 / e)
        jitter = 1 + 0.06 * math.sin(i * 2.3)
        pts.append((cx + rx * c * k * (jitter if i % 2 == 0 else 1), cy + ry * s * k * (jitter if i % 2 == 0 else 1)))
    # The spike nearest the mascot becomes the tail.
    tail = min(range(0, n * 2, 2), key=lambda i: (pts[i][0] - 40) ** 2 + (pts[i][1] - 104) ** 2)
    pts[tail] = (36, 106)
    pts = [(min(max(x, 1.5), 182.5), min(max(y, 1.5), 106.5)) for x, y in pts]
    return poly(pts)


# The character, 84px: a big round head with spiky black hair.
HEAD = "M16 46 C16 28 27 17 42 17 C57 17 68 28 68 46 C68 64 58 77 42 79 C26 77 16 64 16 46 Z"
HAIR = ("M11 52 C7 27 20 6 42 6 C64 6 77 27 73 53 L69 39 L65 45 L62 29 L54 37 L49 24 L42 35 "
        "L37 23 L30 36 L27 27 L21 42 L18 33 Z")
EYES = ((32, 54), (52, 54))
MOUTH_Y = 69


def head(back=""):
    return (back + f'<path d="{HEAD}" stroke-width="2.4" fill="#fff"/>' + solid(HAIR)
            + stroke("M24 18 Q42 10 60 18", 2, "#fff")  # shine on the hair
            + stroke("M44 8 Q47 0 54 3", 2.2))  # a stray strand


def big_eye(cx, cy):
    return (f'<ellipse cx="{cx}" cy="{cy + 1}" rx="6.5" ry="8.5" fill="#000"/>'
            + circle(cx - 2.2, cy - 2.5, 2.8, fill="#fff") + circle(cx + 2.4, cy + 4, 1.3, fill="#fff")
            + stroke(f"M{cx - 8.5} {cy - 6} Q{cx} {cy - 11.5} {cx + 8.5} {cy - 6}", 2.6))


def closed_up(cx, cy):  # happy: ∩
    return stroke(f"M{cx - 6} {cy + 2} Q{cx} {cy - 6} {cx + 6} {cy + 2}", 2.6)


def closed_down(cx, cy):  # smug or asleep: ∪
    return stroke(f"M{cx - 6} {cy - 2} Q{cx} {cy + 4} {cx + 6} {cy - 2}", 2.4)


def half_lid(cx, cy):
    return (solid(f"M{cx - 6} {cy - 1} L{cx + 6} {cy - 1} A6 7 0 0 1 {cx - 6} {cy - 1} Z")
            + circle(cx - 2, cy + 1.5, 1.5, fill="#fff") + stroke(f"M{cx - 8} {cy - 1.5} L{cx + 8} {cy - 1.5}", 2.4))


def ring_eye(cx, cy):  # shocked
    return circle(cx, cy, 5.5, 2, fill="#fff") + circle(cx, cy, 1.6)


def star_eye(cx, cy):
    pts = [(cx + (7.5 if i % 2 == 0 else 3) * math.cos(-math.pi / 2 + i * math.pi / 5),
            cy + (7.5 if i % 2 == 0 else 3) * math.sin(-math.pi / 2 + i * math.pi / 5)) for i in range(10)]
    return solid(poly(pts))


def heart_eye(cx, cy):
    return solid(f"M{cx} {cy + 6} C{cx - 9} {cy} {cx - 7} {cy - 7} {cx} {cy - 3} "
                 f"C{cx + 7} {cy - 7} {cx + 9} {cy} {cx} {cy + 6} Z")


def gt_eye(cx, cy, flip=False):
    s = -1 if flip else 1
    return stroke(f"M{cx - 5 * s} {cy - 5} L{cx + 5 * s} {cy} L{cx - 5 * s} {cy + 5}", 2.6)


def sparkly_eye(cx, cy):
    return big_eye(cx, cy) + star4(cx + 1.5, cy + 1, 2.6)


def eyes(left, right=None):
    right = right or left
    return left(*EYES[0]) + right(*EYES[1])


SMILE = stroke(f"M37 {MOUTH_Y - 2} Q42 {MOUTH_Y + 2} 47 {MOUTH_Y - 2}", 2)
OPEN = solid(f"M35 {MOUTH_Y - 4} Q42 {MOUTH_Y + 7} 49 {MOUTH_Y - 4} Z")
CAT = stroke(f"M36 {MOUTH_Y - 2} Q39 {MOUTH_Y + 2} 42 {MOUTH_Y - 2} Q45 {MOUTH_Y + 2} 48 {MOUTH_Y - 2}", 2)
O = f'<ellipse cx="45" cy="{MOUTH_Y}" rx="2.6" ry="3.2" stroke-width="2" fill="none"/>'
WAVY = stroke(f"M35 {MOUTH_Y} Q37.5 {MOUTH_Y - 3} 40 {MOUTH_Y} Q42.5 {MOUTH_Y + 3} 45 {MOUTH_Y} "
              f"Q47.5 {MOUTH_Y - 3} 50 {MOUTH_Y}", 1.8)
LAUGH = (solid(f"M33 {MOUTH_Y - 5} L51 {MOUTH_Y - 5} Q51 {MOUTH_Y + 7} 42 {MOUTH_Y + 7} Q33 {MOUTH_Y + 7} 33 {MOUTH_Y - 5} Z")
         + hole(f"M37 {MOUTH_Y + 3} Q42 {MOUTH_Y - 1} 47 {MOUTH_Y + 3} Q45 {MOUTH_Y + 6} 42 {MOUTH_Y + 6} Q39 {MOUTH_Y + 6} 37 {MOUTH_Y + 3} Z"))
SMIRK = stroke(f"M37 {MOUTH_Y} Q44 {MOUTH_Y + 2} 48 {MOUTH_Y - 3}", 2)
TINY = stroke(f"M40 {MOUTH_Y} L44 {MOUTH_Y}", 2)

BLUSH = "".join(stroke(f"M{x} {62} L{x - 2.5} {66}", 1.4) for x in (23, 26.5, 30, 56, 59.5, 63))
SWEAT = (f'<path d="M74 24 C78 32 80 36 80 39 A6 6 0 0 1 68 39 C68 36 70 32 74 24 Z" '
         f'stroke-width="1.8" fill="{LIGHT_TONE}"/>')
NOTE = stroke("M76 26 L76 15 L82 17", 2) + f'<ellipse cx="73.5" cy="26.5" rx="3" ry="2.2" fill="#000" transform="rotate(-20 73.5 26.5)"/>'
SPARKLES = star4(9, 20, 6) + star4(76, 14, 5) + star4(78, 58, 3.5)
EMPHASIS = "".join(stroke(f"M{x1} {y1} L{x2} {y2}", 2) for x1, y1, x2, y2 in
                   [(2, 30, 9, 33), (1, 42, 9, 42), (2, 54, 9, 51), (82, 30, 75, 33), (83, 42, 75, 42), (82, 54, 75, 51)])
BANGS = solid("M70 2 L76 2 L74.5 16 L71.5 16 Z") + circle(73, 20, 2.2) + solid("M78 4 L83 4 L81.8 15 L79.2 15 Z") + circle(80.5, 19, 2)
TEARS = (f'<path d="M20 58 C17 62 16 65 18 67 A3 3 0 0 0 22 64 C22 62 21 60 20 58 Z" stroke-width="1.4" fill="#fff"/>'
         f'<path d="M64 58 C67 62 68 65 66 67 A3 3 0 0 1 62 64 C62 62 63 60 64 58 Z" stroke-width="1.4" fill="#fff"/>')
NOSE_BUBBLE = circle(56, 64, 6.5, 1.6, fill="#fff") + stroke("M53 61 Q54.5 59.5 56.5 59.5", 1.3)
ZZ = stroke("M70 6 L78 6 L70 14 L78 14", 2) + stroke("M78 18 L83 18 L78 23 L83 23", 1.6)

FACES = {
    # Ordinary days
    "happy": head() + eyes(closed_up) + OPEN,
    "smile": head() + eyes(big_eye) + SMILE,
    "wink": head() + eyes(big_eye, closed_up) + CAT + star4(66, 44, 4),
    "blush": head() + eyes(big_eye) + TINY + BLUSH,
    "cool": head() + eyes(half_lid) + SMIRK,
    "whistle": head() + eyes(big_eye) + O + NOTE,
    "cat": head() + eyes(closed_down) + CAT + BLUSH,
    "sparkle": head() + eyes(sparkly_eye) + SMILE + SPARKLES,
    # Bin night
    "excited": head(EMPHASIS) + eyes(star_eye) + OPEN,
    "hearts": head() + eyes(heart_eye) + CAT + BLUSH,
    "shock": head(EMPHASIS) + eyes(ring_eye) + f'<ellipse cx="42" cy="{MOUTH_Y}" rx="3.5" ry="4.5" fill="#000"/>' + BANGS,
    # Collection day
    "proud": head() + eyes(closed_down) + SMIRK + SPARKLES,
    "laugh": head() + eyes(gt_eye, lambda x, y: gt_eye(x, y, flip=True)) + LAUGH + TEARS,
    "shine": head() + eyes(sparkly_eye) + OPEN + BLUSH + SPARKLES,
    # Problems
    "worried": head() + eyes(ring_eye) + WAVY + SWEAT,
    "sleepy": head() + eyes(closed_down) + TINY + NOSE_BUBBLE + ZZ,
}

# Weather, 84x70. Clouds get screentone along the bottom.
CLOUD = ("M14 46 C5 46 5 34 14 33 C13 22 27 18 32 26 C36 14 56 14 58 28 "
         "C68 27 73 36 67 43 C65 46 62 46 60 46 Z")
_clip = [0]


def cloud(dx=0, dy=0, s=1.0, shade=LIGHT_TONE, full=False):
    _clip[0] += 1
    cid = f"c{_clip[0]}"
    inside = (tone(CLOUD, shade) if full else
              tone("M0 0 H90 V60 H0 Z", shade) + f'<path d="{CLOUD}" transform="translate(-3 -6)" fill="#fff"/>')
    return (f'<g transform="translate({dx} {dy}) scale({s})"><clipPath id="{cid}"><path d="{CLOUD}"/></clipPath>'
            f'<path d="{CLOUD}" fill="#fff"/><g clip-path="url(#{cid})">{inside}</g>'
            f'<path d="{CLOUD}" stroke-width="{2.4 / s:.2f}" fill="none"/></g>')


def sun(cx, cy, r, rays=True):
    out = ""
    if rays:
        for i in range(16):
            a = i * math.pi / 8 + 0.1
            r2 = r + (14 if i % 2 == 0 else 9)
            out += stroke(f"M{cx + (r + 4) * math.cos(a):.1f} {cy + (r + 4) * math.sin(a):.1f} "
                          f"L{cx + r2 * math.cos(a):.1f} {cy + r2 * math.sin(a):.1f}", 1.4)
    # A shaded crescent at the lower right.
    return (out + circle(cx, cy, r, fill=LIGHT_TONE) + circle(cx - 3, cy - 3, r - 2, fill="#fff")
            + circle(cx, cy, r, 2.4, fill="none"))


def rain_cloud(shade=LIGHT_TONE, full=False):
    return cloud(6, -7, 0.95, shade, full)


WEATHER = {
    "clear": sun(42, 35, 13),
    "partly_cloudy": sun(55, 21, 9) + cloud(2, 14, 0.95),
    "cloudy": cloud(16, -6, 0.85, full=True) + cloud(2, 12, 0.95),
    "fog": cloud(10, -5, 0.8) + "".join(stroke(f"M{x0} {y} L{x1} {y}", 1.6) for x0, x1, y in
                                         [(6, 40, 44), (46, 78, 44), (12, 70, 51), (4, 30, 58), (36, 80, 58), (16, 60, 65)]),
    "drizzle": rain_cloud() + "".join(stroke(f"M{x} {y} L{x - 2} {y + 5}", 1.5) for x, y in
                                      [(22, 50), (34, 56), (46, 50), (58, 56), (28, 62), (52, 63)]),
    "rain": rain_cloud() + "".join(stroke(f"M{x} {y} L{x - 7} {y + 20}", 1.3) for x, y in
                                   [(16, 44), (24, 47), (32, 44), (40, 48), (48, 44), (56, 47), (64, 44), (70, 49)]),
    "snow": rain_cloud() + "".join(circle(x, y, 2.6, 1.4, fill="#fff") for x, y in
                                   [(20, 52), (34, 58), (48, 51), (62, 57), (27, 65), (55, 66)]),
    "thunder": (rain_cloud(DARK_TONE, full=True)
                + '<path d="M41 38 L32 54 L41 53 L35 68 L52 47 L43 48 L49 38 Z" stroke="#fff" stroke-width="2.5" fill="#000"/>'
                + stroke("M58 52 L64 50 M58 58 L65 59 M25 58 L19 60", 1.6)),
}


def arrow_arc(cx, cy, r, start, end, w=2.6):
    a0, a1 = math.radians(start), math.radians(end)
    x0, y0 = cx + r * math.cos(a0), cy + r * math.sin(a0)
    x1, y1 = cx + r * math.cos(a1), cy + r * math.sin(a1)
    tx, ty, nx, ny = -math.sin(a1), math.cos(a1), math.cos(a1), math.sin(a1)
    return (f'<path d="M{x0:.1f} {y0:.1f} A{r} {r} 0 0 1 {x1:.1f} {y1:.1f}" stroke-width="{w}" fill="none"/>'
            + solid(poly([(x1 + tx * 6, y1 + ty * 6), (x1 + nx * 4.5, y1 + ny * 4.5), (x1 - nx * 4.5, y1 - ny * 4.5)])))


BIN_BODY = "M7 12 L27 12 L25 31 L9 31 Z"
APPLE = "M17 11 C11 6 3 9 4 18 C5 27 11 32 17 29 C23 32 29 27 30 18 C31 9 23 6 17 11 Z"
BINS = {
    "rubbish": (tone(BIN_BODY) + hole("M7 12 L20 12 L19 31 L9 31 Z") + f'<path d="{BIN_BODY}" stroke-width="2.2" fill="none"/>'
                + line("M4 9 L30 9", 2.4) + line("M13 9 L13 5 L21 5 L21 9", 2) + stroke("M13 16 L13.5 27 M17 16 L17 27", 1.5)),
    "recycling": arrow_arc(17, 17, 11, 200, 320) + arrow_arc(17, 17, 11, 20, 140),
    "food": (tone(APPLE) + hole("M17 11 C11 6 3 9 4 18 C5 27 11 32 17 29 C19 22 20 15 17 11 Z")
             + f'<path d="{APPLE}" stroke-width="2.2" fill="none"/>' + stroke("M17 11 Q17 6 19 3", 2)
             + solid("M19 6 Q25 2 28 6 Q23 9 19 6 Z") + stroke("M9 15 Q8 18 9 21", 1.5)),
}

STATUS = {
    "offline": (stroke("M5.5 11 Q11 6 16.5 11 M2 7.5 Q11 -0.5 20 7.5", 2) + circle(11, 15, 1.8)
                + '<path d="M3 3 L19 19" stroke="#fff" stroke-width="5"/>' + stroke("M3 3 L19 19", 2)),
    "battery": (line("M2 6 L17.5 6 L17.5 16 L2 16 Z", 1.8) + solid("M18.5 9 L20.5 9 L20.5 13 L18.5 13 Z")
                + solid("M4 8 L7 8 L7 14 L4 14 Z")),
    "stale": circle(11, 11, 9, 1.8, fill="none") + stroke("M11 11 L11 5 M11 11 L15.5 13.5", 1.8),
}

ART = {
    "balloon": (184, 108, f'<path d="{BALLOON}" stroke-width="2.8" fill="#fff"/>'),
    "balloon_loud": (184, 108, f'<path d="{shout()}" stroke-width="2" fill="#000" stroke-linejoin="miter"/>'),
}
ART.update({f"bin_{k}": (34, 34, v) for k, v in BINS.items()})
ART.update({f"weather_{k}": (84, 70, v) for k, v in WEATHER.items()})
ART.update({f"face_{k}": (84, 84, v) for k, v in FACES.items()})
ART.update({f"status_{k}": (22, 22, v) for k, v in STATUS.items()})


def main():
    def render(name, piece, tmp):
        w, h, body = piece
        return w, h, rasterise(svg(w, h, body, linecap="round", linejoin="round"), w, h, tmp)

    write_images(os.path.join(OUT, "manga.c"), "tools/themes/make_manga.py", "theme_manga.h", "manga", ART, render)


if __name__ == "__main__":
    main()
