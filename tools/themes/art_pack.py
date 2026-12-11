"""Works with a theme's art and an artist. Run from the repo root:

    python3 tools/themes/art_pack.py export <theme> <folder>
        Copies the theme's art to a folder to send to an artist, with
        MANIFEST.md saying which slot each file fills.
    python3 tools/themes/art_pack.py import <theme> <folder>
        Checks the artist's PNGs (same names; the slot's size or a whole
        multiple of it), copies them into themes/<theme>/art/ and rebuilds
        the theme's pack.
    python3 tools/themes/art_pack.py sheet <theme> <file.svg>
        Draws a review sheet: the screens, then every image and font in the
        theme's colours, as the device draws them. Run tools/preview/run.sh
        first.

Themes are the folders in themes/. After importing, the theme's generator
script (tools/themes/make_<theme>.py), if it has one, would overwrite the
artist's work, so stop running it for that theme.
"""
import base64
import json
import os
import shutil
import subprocess
import sys

sys.path.insert(0, os.path.dirname(__file__))
import build_pack  # noqa: E402
import png  # noqa: E402
from build_pack import SIZES, SKIES  # noqa: E402

MOOD_LABELS = {"ordinary": "Mascot, ordinary days", "tonight": "Mascot, bin night", "today": "Mascot, collection day",
               "worried": "Mascot, worried", "sleepy": "Mascot, sleepy"}
MOOD_USES = {"ordinary": "picked at random each day", "tonight": "with TONIGHT", "today": "with TODAY",
             "worried": "offline or out of date", "sleepy": "low battery and the charge screen"}


def theme_dir(key):
    return os.path.join("themes", key)


def preview_dir(key):
    order = json.load(open("themes/themes.json"))["builtIn"]
    return "tools/preview/out" if order and order[0] == key else f"tools/preview/out/themes/{key}"


def slots(key):
    """The theme's images in slot order: (file name, slot, use, size, how to
    convert), and the theme's spec."""
    spec = json.load(open(os.path.join(theme_dir(key), "theme.json")))
    art = spec["art"]
    out = []
    sizes = dict(SIZES, **{k: tuple(v) for k, v in art.get("sizes", {}).items()})
    BUBBLE, BIN, WEATHER, MASCOT, STATUS = (sizes[k] for k in ("bubble", "bin", "weather", "mascot", "status"))

    def add(ref, slot, use, size):
        how = {k: art[k] for k in ("convert", "level") if k in art}
        if isinstance(ref, dict):
            how.update(ref)
            ref = ref["file"]
        how.pop("size", None)
        out.append((ref, slot, use, size, how))

    add(art["bubble"], "Speech panel", "outline", BUBBLE)
    add(art["bubbleLoud"], "Speech panel", "filled, for TONIGHT and TODAY", BUBBLE)
    mascot = art["mascot"]
    for mood in ("ordinary", "tonight", "today"):
        for ref in mascot[mood]:
            add(ref, MOOD_LABELS[mood], MOOD_USES[mood], MASCOT)
    for mood in ("worried", "sleepy"):
        add(mascot[mood], MOOD_LABELS[mood], MOOD_USES[mood], MASCOT)
    for sky in SKIES:
        add(art["weather"][sky], "Weather", sky.replace("_", " "), WEATHER)
    for b, what in zip(("rubbish", "recycling", "food"), ("rubbish", "recycling", "food scraps")):
        add(art["bins"][b], "Bin", what, BIN)
    for s, what in zip(("offline", "battery", "stale"), ("offline", "low battery", "out of date")):
        add(art["status"][s], "Status icon", what, STATUS)
    for name, ref in art.get("extra", {}).items():
        add(ref, "Other art", name.replace("_", " "), tuple(ref["size"]))
    return out, spec


def export(key, folder):
    images, spec = slots(key)
    os.makedirs(folder, exist_ok=True)
    lines = [f"# {spec['name']} theme art", "",
             "Black is ink, white is background (transparent on the device). "
             + ("This theme is drawn white on a black screen, so ink shows white. " if spec.get("dark") else "")
             + "Keep each file's name. Draw at the size given or a whole multiple of it (2x, 4x...); "
               "see docs/themes.md for the full brief.", "",
             "| File | Slot | Size and use |", "| --- | --- | --- |"]
    for ref, slot, use, (w, h), _ in images:
        shutil.copy(os.path.join(theme_dir(key), "art", ref), os.path.join(folder, ref))
        lines.append(f"| `{ref}` | {slot} | {w}x{h}, {use} |")
    open(os.path.join(folder, "MANIFEST.md"), "w").write("\n".join(lines) + "\n")
    print(f"copied {len(images)} PNGs and wrote MANIFEST.md to {folder}/")


def import_(key, folder):
    images, _ = slots(key)
    problems = []
    for ref, _, _, size, how in images:
        path = os.path.join(folder, ref)
        if not os.path.exists(path):
            problems.append(f"{ref} is missing")
            continue
        try:
            _, note = build_pack.convert(path, size, how)
            if note:
                print(f"note: {ref}: {note}")
        except (build_pack.BuildError, png.PngError) as e:
            problems.append(str(e))
    known = {ref for ref, *_ in images}
    extra = sorted(f for f in os.listdir(folder) if f.endswith(".png") and f not in known)
    if extra:
        print("note: not used: " + ", ".join(extra))
    if problems:
        sys.exit("nothing imported:\n  " + "\n  ".join(problems))
    for ref in known:
        shutil.copy(os.path.join(folder, ref), os.path.join(theme_dir(key), "art", ref))
    print(f"imported {len(known)} images into {theme_dir(key)}/art/")
    subprocess.run([sys.executable, os.path.join(os.path.dirname(__file__), "build_pack.py"), key], check=True)


def sheet(key, out):
    images, spec = slots(key)
    name, dark, preview = spec["name"], spec.get("dark", False), preview_dir(key)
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
        picked = [img for m in members for img in images if img[1] == m]
        x, row_h = 30, 0
        for ref, slot, _, size, how in picked:
            n = ref[:-4]
            rows, _ = build_pack.convert(os.path.join(theme_dir(key), "art", ref), size, how)
            w, h = size
            pw, ph = w * scale, h * scale
            if x + max(pw, len(n) * 7.3 + 20) > width - 30:
                x, y = 30, y + row_h + 44
                row_h = 0
            parts.append(f'<rect x="{x - 3}" y="{y - 3}" width="{pw + 6}" height="{ph + 6}" class="tile"/>')
            parts.append(f'<image x="{x}" y="{y}" width="{pw}" height="{ph}" href="{uri(png.to_bytes(rows, ink, paper))}"/>')
            parts.append(f'<text x="{x}" y="{y + ph + 18}" class="s">{n}.png</text>')
            if title == "Mascot":
                parts.append(f'<text x="{x}" y="{y + ph + 33}" class="s">{slot.split(", ")[1]}</text>')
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
