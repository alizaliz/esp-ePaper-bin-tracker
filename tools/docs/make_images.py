#!/usr/bin/env python3
"""Builds the README images in docs/images/ from the host preview renders.

Run tools/preview/run.sh first, then this script, from the repo root:
    python3 tools/docs/make_images.py

Copies a few screen previews and generates two SVGs around the real renders:
diagram.svg labels the screen (an ordinary day, and the bottom of the screen
when something's wrong); gallery.svg shows Binny's moods and the weather
icons. Both follow the reader's light or dark mode.
Callout positions match src/ui/bin_screen.cpp; update them if the layout
changes.
"""
import base64
import shutil
from pathlib import Path

PREVIEW = Path("tools/preview/out")
OUT = Path("docs/images")
PREVIEWS = ["upcoming", "tonight", "today", "stale", "low_battery", "offline", "charge", "setup"]
# Other themes' screens, from tools/preview/out/themes/<key>/
THEME_PREVIEWS = {"cyber": ["upcoming", "tonight", "today"], "formal": ["upcoming", "tonight", "today"],
                  "kawaii": ["upcoming", "tonight", "today"],
                  "manga": ["upcoming", "tonight", "today"],
                  "arcade": ["upcoming", "tonight", "today"]}

WIDTH = 960
SCALE = 2                       # preview PNGs are rendered at 2x
SCREEN_X, SCREEN_Y = 280, 40    # where the main screen sits in the diagram


def png(name):
    return base64.b64encode((PREVIEW / f"{name}.png").read_bytes()).decode()


def at(x, y, top=SCREEN_Y):
    """Screen pixel (200x200 space) to diagram coordinates."""
    return SCREEN_X + x * SCALE, top + y * SCALE


def label(x, y, title, sub="", anchor="start"):
    out = f'<text x="{x}" y="{y}" text-anchor="{anchor}" class="t">{title}</text>'
    if sub:
        out += f'<text x="{x}" y="{y + 17}" text-anchor="{anchor}" class="s">{sub}</text>'
    return out


def leader(x1, y1, x2, y2):
    return (f'<line x1="{x1}" y1="{y1}" x2="{x2}" y2="{y2}" class="l"/>'
            f'<circle cx="{x2}" cy="{y2}" r="4" class="d"/>')


def left_callout(target, title, sub):
    x, y = target
    return leader(240, y, x - 6, y) + label(232, y - 4, title, sub, "end")


def right_callout(target, title, sub):
    x, y = target
    return leader(720, y, x + 6, y) + label(728, y - 4, title, sub)


def bezel(x, y, w, h):
    return f'<rect x="{x - 24}" y="{y - 24}" width="{w + 48}" height="{h + 48}" rx="20" class="bezel"/>'


def cropped(name, x, y, top, height):
    """Screen rows top..top+height of a preview, at diagram scale."""
    return (f'<svg x="{x}" y="{y}" width="400" height="{height * SCALE}" '
            f'viewBox="0 {top * SCALE} 400 {height * SCALE}">'
            f'<image width="400" height="400" href="data:image/png;base64,{png(name)}"/></svg>')


def build_diagram():
    parts = []

    # Main screen: an ordinary day.
    parts.append(bezel(SCREEN_X, SCREEN_Y, 400, 400))
    parts.append(f'<image x="{SCREEN_X}" y="{SCREEN_Y}" width="400" height="400" '
                 f'href="data:image/png;base64,{png("upcoming")}"/>')
    parts.append(right_callout(at(150, 46), "Next pickup day",
                               "TONIGHT, then TODAY, in a black bubble"))
    parts.append(left_callout(at(82, 76), "Bins going out", "only the ones collected"))
    parts.append(left_callout(at(10, 154), "Binny", "face changes with the day"))
    parts.append(right_callout(at(188, 140), "Midday forecast", "today, or tomorrow after 2pm"))
    parts.append(right_callout(at(138, 184), "Temperature", "at midday"))

    # When something's wrong: the bottom of the screen with every problem.
    top = SCREEN_Y + 400 + 100
    strip_top, strip_h = 119, 81  # just below the speech bubble's tail
    parts.append(f'<text x="{SCREEN_X + 200}" y="{top - 38}" text-anchor="middle" class="h">'
                 f'When something needs attention</text>')
    parts.append(bezel(SCREEN_X, top, 400, strip_h * SCALE))
    parts.append(cropped("offline", SCREEN_X, top, strip_top, strip_h))
    shift = top - strip_top * SCALE  # maps screen rows in the strip to diagram y
    parts.append(left_callout(at(12, 152, shift), "Worried Binny", "offline or out of date"))
    parts.append(right_callout(at(113, 180, shift), "Status icons",
                               "offline, low battery, out of date"))
    parts.append(right_callout(at(172, 132, shift), "Indoor temperature",
                               "when there's no forecast"))
    parts.append(f'<text x="{SCREEN_X + 200}" y="{top + strip_h * SCALE + 46}" text-anchor="middle" class="s">'
                 f'Icons appear only when needed. The bubble says "Last known" when the dates may be old.</text>')

    return svg(parts, top + strip_h * SCALE + 70)


def build_gallery():
    parts = []
    # Moods.
    moods_y = 40
    parts.append(f'<text x="40" y="{moods_y}" class="h">Binny\'s moods</text>')
    parts.append(f'<line x1="40" y1="{moods_y + 12}" x2="920" y2="{moods_y + 12}" class="rule"/>')
    size = 92  # 84px faces at 1.1x

    def face_row(faces, y, step):
        x0 = 480 - (len(faces) - 1) * step // 2
        for i, (name, title, sub) in enumerate(faces):
            cx = x0 + i * step
            parts.append(f'<rect x="{cx - size // 2 - 4}" y="{y - 4}" width="{size + 8}" height="{size + 8}" '
                         f'rx="12" class="tile"/>')
            parts.append(f'<svg x="{cx - size // 2}" y="{y}" width="{size}" height="{size}" viewBox="0 0 168 168">'
                         f'<image width="400" height="400" href="data:image/png;base64,{png("face_" + name)}"/></svg>')
            parts.append(label(cx, y + size + 22, title, sub, "middle"))

    # Piece names follow the theme's face sets in src/ui/theme_doodle.cpp.
    ordinary = [("ordinary_0", "Happy", ""), ("ordinary_1", "Grinning", ""), ("ordinary_2", "Cheeky", ""),
                ("ordinary_3", "Blushing", ""), ("ordinary_4", "Whistling", ""), ("ordinary_5", "Melting", ""),
                ("ordinary_6", "Specs", ""), ("ordinary_7", "Hot", "")]
    parts.append(f'<text x="480" y="{moods_y + 40}" text-anchor="middle" class="s">'
                 f'Ordinary days: one at random, never the same two days running</text>')
    face_row(ordinary, moods_y + 56, 110)
    special_y = moods_y + 56 + size + 60
    face_row([("tonight_0", "Star-struck", "bin night"), ("tonight_1", "Party", "bin night"),
              ("tonight_2", "Heart eyes", "bin night"), ("today_0", "Cool", "collection day"),
              ("today_1", "Laughing", "collection day"), ("today_2", "Halo", "collection day"),
              ("worried", "Worried", "offline, old data"), ("sleepy", "Sleepy", "low battery")], special_y, 110)
    moods_end = special_y + size + 40

    # Weather icons.
    weather_y = moods_end + 70
    parts.append(f'<text x="40" y="{weather_y}" class="h">Weather icons</text>')
    parts.append(f'<line x1="40" y1="{weather_y + 12}" x2="920" y2="{weather_y + 12}" class="rule"/>')
    icons = [("clear", "Clear"), ("partly_cloudy", "Partly cloudy"), ("cloudy", "Cloudy"), ("fog", "Fog"),
             ("drizzle", "Drizzle"), ("rain", "Rain and showers"), ("snow", "Snow"), ("thunder", "Thunder")]
    iw, ih = 105, 88  # 84x70 icons at 1.25x
    for i, (name, title) in enumerate(icons):
        cx = 95 + i * 110
        y = weather_y + 32
        parts.append(f'<rect x="{cx - iw // 2}" y="{y - 4}" width="{iw}" height="{ih + 8}" rx="12" class="tile"/>')
        parts.append(f'<svg x="{cx - iw // 2}" y="{y}" width="{iw}" height="{ih}" viewBox="0 0 168 140">'
                     f'<image width="400" height="400" href="data:image/png;base64,{png("weather_" + name)}"/></svg>')
        parts.append(f'<text x="{cx}" y="{y + ih + 22}" text-anchor="middle" class="s">{title}</text>')

    return svg(parts, weather_y + 32 + ih + 50)


def svg(parts, height):
    return f'''<svg xmlns="http://www.w3.org/2000/svg" width="{WIDTH}" height="{height}" viewBox="0 0 {WIDTH} {height}">
<style>
  svg {{ --surface: #ffffff; --ink: #1f2328; --ink2: #59636e; --accent: #0969da; --rule: #d1d9e0;
         --bezel: #e7e9ec; --bezel-edge: #9aa3ad; --tile: #ffffff; }}
  @media (prefers-color-scheme: dark) {{
    svg {{ --surface: #0d1117; --ink: #f0f6fc; --ink2: #9198a1; --accent: #4493f8; --rule: #3d444d;
           --bezel: #262c36; --bezel-edge: #656c76; --tile: #f6f8fa; }}
  }}
  .t {{ font: 600 15px -apple-system, "Segoe UI", Helvetica, Arial, sans-serif; fill: var(--ink); }}
  .s {{ font: 13px -apple-system, "Segoe UI", Helvetica, Arial, sans-serif; fill: var(--ink2); }}
  .h {{ font: 700 18px -apple-system, "Segoe UI", Helvetica, Arial, sans-serif; fill: var(--ink); }}
  .l {{ stroke: var(--accent); stroke-width: 1.5; }}
  .d {{ fill: var(--accent); }}
  .rule {{ stroke: var(--rule); stroke-width: 1; }}
  .bezel {{ fill: var(--bezel); stroke: var(--bezel-edge); stroke-width: 2; }}
  .tile {{ fill: var(--tile); }}
  image {{ image-rendering: pixelated; }}
</style>
<rect width="{WIDTH}" height="{height}" fill="var(--surface)"/>
{"".join(parts)}
</svg>
'''


def main():
    OUT.mkdir(parents=True, exist_ok=True)
    for old in OUT.glob("screen_*.png"):
        old.unlink()
    for name in PREVIEWS:
        shutil.copy(PREVIEW / f"{name}.png", OUT / f"screen_{name}.png")
    for theme, names in THEME_PREVIEWS.items():
        for name in names:
            shutil.copy(PREVIEW / "themes" / theme / f"{name}.png", OUT / f"screen_{theme}_{name}.png")
    (OUT / "diagram.svg").write_text(build_diagram())
    (OUT / "gallery.svg").write_text(build_gallery())
    count = len(PREVIEWS) + sum(len(names) for names in THEME_PREVIEWS.values())
    print(f"wrote {count} previews, diagram.svg and gallery.svg to {OUT}/")


if __name__ == "__main__":
    main()
