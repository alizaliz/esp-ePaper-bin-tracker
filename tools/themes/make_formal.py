#!/usr/bin/env python3
"""Generates the Formal theme's images in components/theme_formal/.

Plain and serious: a ruled panel with a double border, solid pictograms like
signage, and a round seal instead of a face, with a symbol for the day (a
calendar, a bell on bin night, a tick on collection day, a warning sign, a
battery). Run from the repo root on macOS:
    python3 tools/themes/make_formal.py

Coordinates in each drawing are final screen pixels.
"""
import math
import os
import sys

sys.path.insert(0, os.path.dirname(__file__))
from art import circle, hole, line, poly, rasterise, solid, svg, write_images  # noqa: E402

OUT = "components/theme_formal"


def diamond(x, y, r):
    return poly([(x, y - r), (x + r, y), (x, y + r), (x - r, y)])


# Speech panel, 184x108: a ruled box with a double border and a small pointer
# down to the seal. The intro sits on the top border, like a heading.
PANEL = "M4 5 L180 5 L180 88 L62 88 L48 103 L50 88 L4 88 Z"
INNER = "M8.5 9.5 L175.5 9.5 L175.5 83.5 L8.5 83.5 Z"
CORNERS = [(13, 14), (171, 14), (13, 79), (171, 79)]


def panel(loud):
    if loud:
        return (line(PANEL, 2.6, "#000") + f'<path d="{INNER}" stroke="#fff" stroke-width="1.2"/>'
                + "".join(hole(diamond(x, y, 2.5)) for x, y in CORNERS))
    return line(PANEL, 2.6) + line(INNER, 1.1) + "".join(solid(diamond(x, y, 2.5)) for x, y in CORNERS)


# The seal, 84px: a notched rim, a ruled ring, and a symbol in the middle.
def seal(symbol):
    rim = poly([(42 + (40.5 if i % 2 == 0 else 37.5) * math.cos(i * math.pi / 30),
                 42 + (40.5 if i % 2 == 0 else 37.5) * math.sin(i * math.pi / 30)) for i in range(60)])
    return (solid(rim) + circle(42, 42, 35, fill="#fff") + circle(42, 42, 31.5, 2.2, fill="none") + symbol)


CALENDAR = (line("M28 31 L56 31 L56 57 L28 57 Z", 2.4) + solid("M28 31 L56 31 L56 38 L28 38 Z")
            + solid("M33 26 L36 26 L36 33 L33 33 Z M48 26 L51 26 L51 33 L48 33 Z")
            + "".join(solid(f"M{x} {y} h4 v4 h-4 Z") for x in (32, 40, 48) for y in (42, 49)))
BELL = (solid("M42 26 C34 26 31.5 33 31.5 41 L31.5 47 L27 53 L57 53 L52.5 47 L52.5 41 C52.5 33 50 26 42 26 Z")
        + circle(42, 57, 3.2) + circle(42, 25, 2.6))
TICK = '<path d="M29 43 L38.5 52.5 L56 33" stroke-width="5.5" stroke-linecap="round" stroke-linejoin="round" fill="none"/>'
WARNING = ('<path d="M42 24 L61 57 L23 57 Z" stroke-width="2.8" stroke-linejoin="round" fill="none"/>'
           + solid("M40.3 34 L43.7 34 L43.2 47 L40.8 47 Z") + circle(42, 51.5, 2))
BATTERY = (line("M25 33 L55 33 L55 51 L25 51 Z", 2.6) + solid("M55 38 L59 38 L59 46 L55 46 Z")
           + solid("M28.5 36.5 L34 36.5 L34 47.5 L28.5 47.5 Z"))

# Weather, 84x70. Solid shapes; clouds have a paper outline so they stand
# apart from the sun or cloud behind them.
CLOUD = ("M14 48 C6 48 5 36 14 35 C14 24 28 20 33 28 C37 16 56 16 58 30 "
         "C68 29 73 38 67 45 C65 48 62 48 60 48 Z")


def cloud(dx=0, dy=0, s=1.0):
    return (f'<g transform="translate({dx} {dy}) scale({s})">'
            f'<path d="{CLOUD}" stroke="#fff" stroke-width="{6 / s:.2f}" fill="#fff"/>{solid(CLOUD)}</g>')


def sun(cx, cy, r):
    out = circle(cx, cy, r)
    for i in range(8):
        a = i * math.pi / 4
        tip = (cx + (r + 10) * math.cos(a), cy + (r + 10) * math.sin(a))
        base = [(cx + (r + 3) * math.cos(a + d), cy + (r + 3) * math.sin(a + d)) for d in (-0.22, 0.22)]
        out += solid(poly([tip] + base))
    return out


def rain_cloud():
    return cloud(6, -6, 0.95)


def round_line(d, w=3.5):
    return f'<path d="{d}" stroke-width="{w}" stroke-linecap="round" fill="none"/>'


def flake(x, y, r):
    return round_line("".join(f"M{x - r * math.cos(a):.1f} {y - r * math.sin(a):.1f} L{x + r * math.cos(a):.1f} {y + r * math.sin(a):.1f} "
                              for a in (0, math.pi / 3, 2 * math.pi / 3)), 2.2)


BOLT = "M41 40 L33 54 L41 54 L36 67 L50 49 L42 49 L47 40 Z"
WEATHER = {
    "clear": sun(42, 35, 13),
    "partly_cloudy": sun(54, 22, 9) + cloud(2, 14, 0.95),
    "cloudy": cloud(6, 4) + cloud(18, 16, 0.85),
    "fog": cloud(10, -4, 0.8) + "".join(round_line(f"M{12 + k * 4} {46 + k * 8} L{72 - k * 4} {46 + k * 8}") for k in range(3)),
    "drizzle": rain_cloud() + "".join(circle(x, y, 2) for x, y in [(22, 53), (34, 59), (46, 53), (58, 59), (28, 64), (52, 65)]),
    "rain": rain_cloud() + "".join(round_line(f"M{x} {y} L{x - 4} {y + 11}") for x, y in [(24, 48), (36, 52), (48, 48), (60, 52)]),
    "snow": rain_cloud() + "".join(flake(x, y, 5) for x, y in [(24, 54), (40, 60), (56, 54)]),
    "thunder": rain_cloud() + f'<path d="{BOLT}" stroke="#fff" stroke-width="3" fill="#000" stroke-linejoin="round"/>',
}


def arrow_arc(cx, cy, r, start, end, w=3.4):
    """An arc from start to end degrees (clockwise), with an arrowhead."""
    a0, a1 = math.radians(start), math.radians(end)
    x0, y0 = cx + r * math.cos(a0), cy + r * math.sin(a0)
    x1, y1 = cx + r * math.cos(a1), cy + r * math.sin(a1)
    out = f'<path d="M{x0:.1f} {y0:.1f} A{r} {r} 0 0 1 {x1:.1f} {y1:.1f}" stroke-width="{w}" fill="none"/>'
    tx, ty = -math.sin(a1), math.cos(a1)  # direction of travel
    nx, ny = math.cos(a1), math.sin(a1)
    tip = (x1 + tx * 6, y1 + ty * 6)
    return out + solid(poly([tip, (x1 + nx * 5, y1 + ny * 5), (x1 - nx * 5, y1 - ny * 5)]))


BINS = {
    "rubbish": (solid("M5 7 L29 7 L29 10.5 L5 10.5 Z") + line("M13 7 L13 3.5 L21 3.5 L21 7", 2.2)
                + solid("M7 12.5 L27 12.5 L25 31 L9 31 Z")
                + hole("M12 16 h2.2 v12 h-2.2 Z M15.9 16 h2.2 v12 h-2.2 Z M19.8 16 h2.2 v12 h-2.2 Z")),
    "recycling": arrow_arc(17, 17, 11, 200, 320) + arrow_arc(17, 17, 11, 20, 140),
    "food": (solid("M17 11 C11 6 3 9 4 18 C5 27 11 32 17 29 C23 32 29 27 30 18 C31 9 23 6 17 11 Z")
             + '<path d="M17 11 Q17 6 19 3" stroke-width="2" fill="none"/>' + solid("M19 6 Q25 2 28 6 Q23 9 19 6 Z")
             + hole("M8.5 14 Q7.5 18 9 22 L10.5 21.5 Q9.5 18 10.5 14.5 Z")),
}

STATUS = {
    "offline": (round_line("M5.5 11 Q11 6 16.5 11 M2 7.5 Q11 -0.5 20 7.5", 2.2) + circle(11, 15, 1.8)
                + '<path d="M3 3 L19 19" stroke="#fff" stroke-width="5"/>' + round_line("M3 3 L19 19", 2)),
    "battery": (line("M2 6 L17.5 6 L17.5 16 L2 16 Z", 1.8) + solid("M18.5 9 L20.5 9 L20.5 13 L18.5 13 Z")
                + solid("M4 8 L7 8 L7 14 L4 14 Z")),
    "stale": circle(11, 11, 9.5) + '<path d="M11 11 L11 5 M11 11 L15.5 13.5" stroke="#fff" stroke-width="2" stroke-linecap="round"/>',
}

# Name -> (width, height, SVG body)
ART = {
    "panel": (184, 108, panel(False)),
    "panel_loud": (184, 108, panel(True)),
    "seal_calendar": (84, 84, seal(CALENDAR)),
    "seal_bell": (84, 84, seal(BELL)),
    "seal_tick": (84, 84, seal(TICK)),
    "seal_warning": (84, 84, seal(WARNING)),
    "seal_battery": (84, 84, seal(BATTERY)),
}
ART.update({f"bin_{k}": (34, 34, v) for k, v in BINS.items()})
ART.update({f"weather_{k}": (84, 70, v) for k, v in WEATHER.items()})
ART.update({f"status_{k}": (22, 22, v) for k, v in STATUS.items()})


def main():
    def render(name, piece, tmp):
        w, h, body = piece
        return w, h, rasterise(svg(w, h, body, linejoin="round"), w, h, tmp)

    write_images(os.path.join(OUT, "formal.c"), "tools/themes/make_formal.py", "theme_formal.h", "formal", ART, render)


if __name__ == "__main__":
    main()
