#!/usr/bin/env python3
"""Builds theme packs: one file per theme with its art, lettering, wording
and layout, which the firmware reads in place. Run from the repo root:

    python3 tools/themes/build_pack.py [theme ...]
    python3 tools/themes/build_pack.py --export DIR

With no themes named, builds every theme in themes/themes.json. Each theme's
source is a folder, themes/<key>/, with a theme.json and its art as PNGs
(see docs/themes.md). Every pack is written as C to components/theme_packs/,
with a catalogue of them all (key, name, size and SHA-256); the firmware
compiles in only the "builtIn" ones and downloads the rest.

--export writes the committed packs to DIR as <key>.theme, the files a board
downloads from a release. It needs nothing but Python.

Fonts are converted with lv_font_conv, so the first build needs Node.js
(npx) and an internet connection; converted fonts are cached in
tools/themes/.cache/. The pack format is described in docs/theme-packs.md.
"""
import hashlib
import json
import os
import re
import struct
import subprocess
import sys
import urllib.parse
import urllib.request
import zlib

sys.path.insert(0, os.path.dirname(__file__))
import png  # noqa: E402

ROOT = os.path.normpath(os.path.join(os.path.dirname(__file__), "..", ".."))
THEMES = os.path.join(ROOT, "themes")
OUT = os.path.join(ROOT, "components", "theme_packs")
CACHE = os.path.join(ROOT, "tools", "themes", ".cache")
FONT_CONV = "lv_font_conv@1.5.3"

MAGIC = b"BTHM"
FORMAT = 1
HEADER, ENTRY = 16, 16
STR, INT, IMAGE, FONT = 1, 2, 3, 4
I1 = 0x07  # LV_COLOR_FORMAT_I1

KEY_MAX = 15  # the board saves the key in a 16-byte field

# Image slots and their default sizes in pixels; a theme can set its own in
# art.sizes. Every image in a slot shares its size.
SIZES = {"bubble": (184, 108), "bin": (34, 34), "weather": (84, 70), "mascot": (84, 84), "status": (22, 22)}
BUBBLE, BIN, WEATHER, MASCOT, STATUS = (SIZES[k] for k in ("bubble", "bin", "weather", "mascot", "status"))
BINS = ["rubbish", "recycling", "food", "garden"]
SKIES = ["clear", "partly_cloudy", "cloudy", "fog", "drizzle", "rain", "snow", "thunder"]
STATUSES = ["offline", "battery", "stale"]
MOODS = ["ordinary", "tonight", "today"]
PHRASES = ["binsOut", "lastKnown", "tonightWord", "todayWord", "inside", "batteryFlat", "charge", "plugIn", "usbC"]
LETTERING = ["day", "loud", "temperature", "small"]
SPACING = ["introTop", "introGap", "dayGap", "loudTop", "loudGap"]
SCREEN_SIZE = 200

# The main screen: parts drawn in order, later ones on top. A theme can give
# its own list in layout.screen; this is the one every theme used before
# that. The firmware draws them in src/ui/bin_screen.cpp.
DEFAULT_SCREEN = [
    {"draw": "panel", "x": 8, "y": 4},
    {"draw": "heading", "x": 100, "y": 4},  # centred on the bubble's body
    {"draw": "bins", "x": 100, "y": 0, "belowHeading": True, "stepX": 42},
    {"draw": "mascot", "x": 8, "y": 112},
    {"draw": "status", "x": 90, "y": 116, "stepY": 25},
    # The temperature sits left of the icon so most of it shows, unless a
    # third status icon is there.
    {"draw": "weather", "x": 112, "y": 116, "dx": -8, "dy": 46, "crowdedX": 3},
]

# What each part takes, besides "draw", "when" and "unless". Numbers default
# to 0 and flags to false, except as listed in PART_DEFAULTS.
PARTS = {
    "panel": {"x", "y"},
    "heading": {"x", "y", "cutOut"},
    "bins": {"x", "y", "stepX", "stepY", "belowHeading", "labels", "dy", "font", "cutOut"},
    "mascot": {"x", "y"},
    "status": {"x", "y", "stepX", "stepY"},
    "weather": {"x", "y", "dx", "dy", "crowdedX"},
    "sky": {"x", "y", "align", "font"},
    "text": {"x", "y", "align", "font", "text"},
    "art": {"x", "y", "image"},
}
PART_DEFAULTS = {"heading": {"cutOut": True}, "bins": {"cutOut": True}}
NUMBERS = {"x", "y", "stepX", "stepY", "dx", "dy", "crowdedX"}
FLAGS = {"belowHeading", "labels", "cutOut"}
STATES = ["tonight", "today", "loud", "stale", "offline", "lowBattery", "forecast", "problem"]
ALIGNS = ["left", "centre", "right"]
FONT_SLOTS = LETTERING
MAX_PARTS = 64
MAX_COORDINATE = 400


class BuildError(Exception):
    pass


# ---------------------------------------------------------------- images

BAYER = [[0, 32, 8, 40, 2, 34, 10, 42], [48, 16, 56, 24, 50, 18, 58, 26],
         [12, 44, 4, 36, 14, 46, 6, 38], [60, 28, 52, 20, 62, 30, 54, 22],
         [3, 35, 11, 43, 1, 33, 9, 41], [51, 19, 59, 27, 49, 17, 57, 25],
         [15, 47, 7, 39, 13, 45, 5, 37], [63, 31, 55, 23, 61, 29, 53, 21]]


def convert(path, size, how):
    """Rows of booleans (True = ink) at the slot's size, from a PNG drawn at
    that size or a whole multiple of it, and a note about greys if any were
    rounded."""
    w, h = size
    sw, sh, grey = png.read(path)
    if sw % w or sh % h or sw // w != sh // h:
        raise BuildError(f"{os.path.relpath(path, ROOT)} is {sw}x{sh}; it must be {w}x{h} or a whole multiple of it")
    k = sw // w
    if k > 1:  # average each k x k block
        grey = [[sum(grey[y * k + j][x * k + i] for j in range(k) for i in range(k)) / (k * k)
                 for x in range(w)] for y in range(h)]
    method = how.get("convert", "threshold")
    level = how.get("level", 128)
    if method == "threshold":
        unclear = sum(1 for row in grey for v in row if 40 < v < 215)
        note = f"{unclear} grey pixels rounded to black or white" if unclear and k == 1 else ""
        return [[v < level for v in row] for row in grey], note
    if method == "ordered":  # an 8x8 Bayer pattern: stable dots, like screentone
        return [[v < (BAYER[y % 8][x % 8] + 0.5) * 255 / 64 for x, v in enumerate(row)]
                for y, row in enumerate(grey)], ""
    if method == "diffuse":  # Floyd-Steinberg error diffusion
        g = [list(row) for row in grey]
        out = [[False] * w for _ in range(h)]
        for y in range(h):
            for x in range(w):
                ink = g[y][x] < level
                out[y][x] = ink
                err = g[y][x] - (0 if ink else 255)
                for dx, dy, f in ((1, 0, 7), (-1, 1, 3), (0, 1, 5), (1, 1, 1)):
                    if 0 <= x + dx < w and y + dy < h:
                        g[y + dy][x + dx] += err * f / 16
        return out, ""
    raise BuildError(f"unknown convert method {method!r}: use threshold, ordered or diffuse")


def image_blob(rows):
    """An image entry: width, height, LVGL colour format and stride, then the
    I1 data (a transparent/ink palette, then rows of bits)."""
    h, w = len(rows), len(rows[0])
    stride = (w + 7) // 8
    data = bytearray(struct.pack("<HHBBH", w, h, I1, 0, stride))
    data += bytes([0xFF, 0xFF, 0xFF, 0x00, 0x00, 0x00, 0x00, 0xFF])
    for row in rows:
        for b in range(stride):
            byte = 0
            for bit in range(8):
                x = b * 8 + bit
                if x < w and row[x]:
                    byte |= 0x80 >> bit
            data.append(byte)
    return bytes(data)


# ----------------------------------------------------------------- fonts

def font_file(source, theme_dir):
    """A local path for a font given as a URL (downloaded once, to the cache)
    or a file in the theme's folder."""
    if not re.match(r"https?://", source):
        path = os.path.join(theme_dir, source)
        if not os.path.exists(path):
            raise BuildError(f"font {source} not found in {os.path.relpath(theme_dir, ROOT)}")
        return path
    name = urllib.parse.unquote(os.path.basename(urllib.parse.urlparse(source).path))
    path = os.path.join(CACHE, "ttf", name)
    if not os.path.exists(path):
        os.makedirs(os.path.dirname(path), exist_ok=True)
        print(f"  downloading {name}")
        with urllib.request.urlopen(source) as r:
            data = r.read()
        open(path, "wb").write(data)
    return path


def convert_font(spec, theme_dir):
    """The C that lv_font_conv writes for one font, from the cache if it's
    been converted before."""
    ttf = font_file(spec["font"], theme_dir)
    args = ["--bpp", str(spec["bpp"]), "--size", str(spec["size"]), "--symbols", spec["characters"]]
    digest = hashlib.sha1(open(ttf, "rb").read() + json.dumps([FONT_CONV] + args).encode()).hexdigest()[:16]
    out = os.path.join(CACHE, "fonts", f"{digest}.c")
    if not os.path.exists(out):
        os.makedirs(os.path.dirname(out), exist_ok=True)
        print(f"  converting {os.path.basename(ttf)} at {spec['size']}px")
        subprocess.run(["npx", "--yes", FONT_CONV, "--no-compress", "--format", "lvgl", "--lv-include", "lvgl.h",
                        "--font", ttf, *args, "--lv-font-name", "font", "-o", out + ".tmp"], check=True,
                       stdout=subprocess.DEVNULL)
        os.replace(out + ".tmp", out)
    return open(out).read()


def _ints(text):
    return [int(v, 0) for v in re.findall(r"-?(?:0x[0-9a-fA-F]+|\d+)", text)]


def _fields(text):
    return dict(re.findall(r"\.(\w+)\s*=\s*([^,}\n]+)", text))


def parse_font(c):
    """The tables in lv_font_conv's C output."""
    c = re.sub(r"/\*.*?\*/|//[^\n]*", "", c, flags=re.S)
    arrays = {}
    for m in re.finditer(r"const\s+(\w+)\s+(\w+)\[\]\s*=\s*\{(.*?)\};", c, re.S):
        kind, name, body = m.groups()
        if kind == "lv_font_fmt_txt_glyph_dsc_t":
            arrays[name] = [_fields(g) for g in re.findall(r"\{([^{}]*)\}", body)]
        elif kind == "lv_font_fmt_txt_cmap_t":
            arrays[name] = [_fields(g) for g in re.findall(r"\{([^{}]*)\}", body)]
        else:
            arrays[name] = (kind, _ints(body))
    dsc = _fields(re.search(r"lv_font_fmt_txt_dsc_t font_dsc = \{(.*?)\};", c, re.S).group(1))
    public = _fields(re.search(r"const lv_font_t font = \{(.*?)\};", c, re.S).group(1))
    font = {
        "line_height": int(public["line_height"]), "base_line": int(public["base_line"]),
        "underline_position": int(public["underline_position"]),
        "underline_thickness": int(public["underline_thickness"]),
        "bpp": int(dsc["bpp"]), "kern_scale": int(dsc["kern_scale"]), "bitmap_format": int(dsc["bitmap_format"]),
        "bitmap": bytes(arrays["glyph_bitmap"][1]),
        "glyphs": [(int(g["bitmap_index"]), int(g["adv_w"]), int(g["box_w"]), int(g["box_h"]),
                    int(g["ofs_x"]), int(g["ofs_y"])) for g in arrays["glyph_dsc"]],
        "cmaps": [], "kern": None,
    }
    types = {"LV_FONT_FMT_TXT_CMAP_FORMAT0_FULL": 0, "LV_FONT_FMT_TXT_CMAP_SPARSE_FULL": 1,
             "LV_FONT_FMT_TXT_CMAP_FORMAT0_TINY": 2, "LV_FONT_FMT_TXT_CMAP_SPARSE_TINY": 3}
    for cm in arrays["cmaps"]:
        ref = lambda key: None if cm[key].strip() == "NULL" else arrays[cm[key].strip()]
        font["cmaps"].append({"range_start": int(cm["range_start"]), "range_length": int(cm["range_length"]),
                              "glyph_id_start": int(cm["glyph_id_start"]), "list_length": int(cm["list_length"]),
                              "type": types[cm["type"].strip()], "unicode_list": ref("unicode_list"),
                              "glyph_id_ofs_list": ref("glyph_id_ofs_list")})
    kern = dsc["kern_dsc"].strip()
    if kern == "&kern_classes":
        k = _fields(re.search(r"kern_classes =\s*\{(.*?)\};", c, re.S).group(1))
        font["kern"] = ("classes", int(k["left_class_cnt"]), int(k["right_class_cnt"]),
                        arrays["kern_class_values"][1], arrays["kern_left_class_mapping"][1],
                        arrays["kern_right_class_mapping"][1])
    elif kern == "&kern_pairs":
        k = _fields(re.search(r"kern_pairs =\s*\{(.*?)\};", c, re.S).group(1))
        kind, ids = arrays["kern_pair_glyph_ids"]
        font["kern"] = ("pairs", int(k["pair_cnt"]), 1 if kind == "uint16_t" else 0, ids,
                        arrays["kern_pair_values"][1])
    elif kern != "NULL":
        raise BuildError(f"unexpected kerning {kern}")
    return font


def font_blob(font, base):
    """A font entry placed at pack offset `base` (offsets inside it are from
    the start of the pack)."""
    out = bytearray(40)

    def place(data, align):
        while len(out) % align:
            out.append(0)
        at = len(out)
        out.extend(data)
        return base + at

    glyphs = b"".join(struct.pack("<IBBbb", i | (adv << 20), bw, bh, ox, oy) for i, adv, bw, bh, ox, oy in font["glyphs"])
    glyph_at = place(glyphs, 4)
    records = []
    for cm in font["cmaps"]:
        uni = place(struct.pack(f"<{len(cm['unicode_list'][1])}H", *cm["unicode_list"][1]), 2) if cm["unicode_list"] else 0
        ofs = 0
        if cm["glyph_id_ofs_list"]:
            kind, values = cm["glyph_id_ofs_list"]
            ofs = place(struct.pack(f"<{len(values)}{'H' if kind == 'uint16_t' else 'B'}", *values), 2)
        records.append(struct.pack("<IHHHBBII", cm["range_start"], cm["range_length"], cm["glyph_id_start"],
                                   cm["list_length"], cm["type"], 0, uni, ofs))
    cmap_at = place(b"".join(records), 4)
    kern_type, kern_at = 0, 0
    if font["kern"] and font["kern"][0] == "classes":
        _, left_n, right_n, values, left, right = font["kern"]
        v = place(struct.pack(f"<{len(values)}b", *values), 1)
        lm = place(bytes(left), 1)
        rm = place(bytes(right), 1)
        kern_type, kern_at = 2, place(struct.pack("<BBHIII", left_n, right_n, 0, v, lm, rm), 4)
    elif font["kern"]:
        _, count, wide, ids, values = font["kern"]
        i = place(struct.pack(f"<{len(ids)}{'H' if wide else 'B'}", *ids), 2)
        v = place(struct.pack(f"<{len(values)}b", *values), 1)
        kern_type, kern_at = 1, place(struct.pack("<IBBBBII", count, wide, 0, 0, 0, i, v), 4)
    bitmap_at = place(font["bitmap"], 4)
    out[0:40] = struct.pack("<hhbBBBHHHBBIIIII", font["line_height"], font["base_line"], font["underline_position"],
                            font["underline_thickness"], font["bpp"], font["bitmap_format"], font["kern_scale"],
                            len(font["cmaps"]), len(font["glyphs"]), kern_type, 0, glyph_at, bitmap_at,
                            len(font["bitmap"]), cmap_at, kern_at) + bytes(4)
    return bytes(out)


# ------------------------------------------------------------------ pack

class Pack:
    """Entries by name; data placed 4-byte aligned after the table."""

    def __init__(self):
        self.entries = []  # (name, type, payload or callable(base) -> bytes, share key)

    def add(self, name, kind, payload, share=None):
        self.entries.append((name, kind, payload, share))

    def text(self, name, value):
        self.add(name, STR, value.encode() + b"\0")

    def number(self, name, value):
        self.add(name, INT, struct.pack("<i", int(value)))

    def bytes(self):
        names = bytearray()
        name_at = []
        start = HEADER + ENTRY * len(self.entries)
        for name, *_ in self.entries:
            name_at.append(start + len(names))
            names += name.encode() + b"\0"
        data = bytearray(names)
        placed, table = {}, []
        for (name, kind, payload, share), n in zip(self.entries, name_at):
            if share is not None and share in placed:
                table.append((n, kind) + placed[share])
                continue
            while (start + len(data)) % 4:
                data.append(0)
            at = start + len(data)
            blob = payload(at) if callable(payload) else payload
            data += blob
            if share is not None:
                placed[share] = (at, len(blob))
            table.append((n, kind, at, len(blob)))
        while len(data) % 4:
            data.append(0)
        body = b"".join(struct.pack("<IBBBBII", n, kind, 0, 0, 0, at, size) for n, kind, at, size in table) + data
        total = HEADER + len(body)
        return MAGIC + struct.pack("<HHII", FORMAT, len(self.entries), total, zlib.crc32(body)) + body


def build(key):
    """A theme's pack, from themes/<key>/theme.json."""
    theme_dir = os.path.join(THEMES, key)
    spec = json.load(open(os.path.join(theme_dir, "theme.json")))
    if spec.get("format") != 1:
        raise BuildError(f"{key}: theme.json needs \"format\": 1")
    if spec["key"] != key or not re.fullmatch(r"[a-z0-9_-]{1,%d}" % KEY_MAX, key):
        raise BuildError(f"{key}: the key must match the folder and be 1-{KEY_MAX} of a-z, 0-9, - and _")
    pack = Pack()
    pack.text("key", key)
    pack.text("name", spec["name"])
    pack.number("dark", spec.get("dark", False))

    lettering = spec["lettering"]
    for slot in LETTERING:
        ref = lettering[slot]
        font = spec["fonts"].get(ref) or _fail(f"{key}: lettering.{slot} names an unknown font {ref!r}")
        parsed = parse_font(convert_font(font, theme_dir))
        pack.add(f"font.{slot}", FONT, lambda base, f=parsed: font_blob(f, base), share=f"font:{ref}")
    pack.number("capHeightPercent", lettering.get("capHeightPercent", 0))

    phrases = spec["phrases"]
    for phrase in PHRASES:
        pack.text(f"text.{phrase}", phrases[phrase])
    # Optional words, for screens that show them: the bins' names, the
    # forecast, and any other phrase a "text" part names.
    for group, names in (("bins", BINS), ("skies", SKIES)):
        words = phrases.get(group)
        if words is not None:
            missing = [n for n in names if n not in words]
            if missing:
                raise BuildError(f"{key}: phrases.{group} is missing {', '.join(missing)}")
            for n in names:
                pack.text(f"text.{group}.{n}", words[n])
    for phrase, value in phrases.items():
        if phrase not in PHRASES and phrase not in ("bins", "skies"):
            if not isinstance(value, str) or not re.fullmatch(r"[A-Za-z0-9_]+", phrase):
                raise BuildError(f"{key}: phrases.{phrase} must be text, named with letters, digits and _")
            pack.text(f"text.{phrase}", value)

    layout = spec.get("layout", {})
    for group in layout:
        if group not in ("spacing", "introOnBorder", "screen"):
            raise BuildError(f"{key}: unknown layout value {group!r}")
    for name in SPACING:
        pack.number(f"layout.spacing.{name}", layout["spacing"][name])
    pack.number("layout.introOnBorder", layout.get("introOnBorder", False))

    art = spec["art"]
    defaults = {k: art[k] for k in ("convert", "level") if k in art}
    notes = []

    def image(name, ref, size):
        how = dict(defaults)
        if isinstance(ref, dict):
            how.update(ref)
            ref = ref["file"]
        rows, note = convert(os.path.join(theme_dir, "art", ref), size, how)
        if note:
            notes.append(f"{ref}: {note}")
        pack.add(f"img.{name}", IMAGE, image_blob(rows))

    sizes = dict(SIZES)
    for slot, size in art.get("sizes", {}).items():
        if slot not in SIZES or len(size) != 2 or not all(isinstance(v, int) and 1 <= v <= SCREEN_SIZE for v in size):
            raise BuildError(f"{key}: art.sizes.{slot} must be one of {', '.join(SIZES)} with a [width, height] "
                             f"of 1-{SCREEN_SIZE}")
        sizes[slot] = tuple(size)

    image("bubble", art["bubble"], sizes["bubble"])
    image("bubbleLoud", art["bubbleLoud"], sizes["bubble"])
    for b in BINS:
        image(f"bin.{b}", art["bins"][b], sizes["bin"])
    for sky in SKIES:
        image(f"weather.{sky}", art["weather"][sky], sizes["weather"])
    mascot = art["mascot"]
    for mood in MOODS:
        if not mascot[mood]:
            raise BuildError(f"{key}: art.mascot.{mood} needs at least one image")
        for n, ref in enumerate(mascot[mood]):
            image(f"mascot.{mood}.{n}", ref, sizes["mascot"])
    image("mascot.worried", mascot["worried"], sizes["mascot"])
    image("mascot.sleepy", mascot["sleepy"], sizes["mascot"])
    for s in STATUSES:
        image(f"status.{s}", art["status"][s], sizes["status"])
    # Other art, placed by "art" parts. Each gives its file and size.
    extras = {}
    for name, ref in art.get("extra", {}).items():
        if not re.fullmatch(r"[A-Za-z0-9_]+", name) or not isinstance(ref, dict) or "size" not in ref:
            raise BuildError(f"{key}: art.extra.{name} needs a name of letters, digits and _, and a "
                             "{\"file\": ..., \"size\": [width, height]}")
        extras[name] = tuple(ref["size"])
        image(f"art.{name}", {k: v for k, v in ref.items() if k != "size"}, extras[name])

    screen = layout.get("screen", DEFAULT_SCREEN)
    write_screen(pack, key, screen, sizes, extras, phrases)

    for note in notes:
        print(f"  note: {note}")
    return pack.bytes()


def write_screen(pack, key, screen, sizes, extras, phrases):
    """The screen's parts, as screen.<n>.<field> entries, after checking
    each one and that the art it places stays on the screen."""
    if not isinstance(screen, list) or not 1 <= len(screen) <= MAX_PARTS:
        raise BuildError(f"{key}: layout.screen must list 1-{MAX_PARTS} parts")
    pack.number("screen.count", len(screen))
    seen = set()
    for n, part in enumerate(screen):
        where = f"{key}: layout.screen[{n}]"
        kind = part.get("draw")
        if kind not in PARTS:
            raise BuildError(f"{where}: draw must be one of {', '.join(PARTS)}")
        unknown = set(part) - PARTS[kind] - {"draw", "when", "unless"}
        if unknown:
            raise BuildError(f"{where}: a {kind} doesn't take {', '.join(sorted(unknown))}")
        values = dict(PART_DEFAULTS.get(kind, {}), **part)
        if kind == "bins" and values.get("belowHeading") and "heading" not in seen:
            raise BuildError(f"{where}: belowHeading needs a heading earlier in the list")
        if kind == "bins" and values.get("labels") and "bins" not in phrases:
            raise BuildError(f"{where}: labels needs phrases.bins")
        if kind == "sky" and "skies" not in phrases:
            raise BuildError(f"{where}: a sky part needs phrases.skies")
        if kind == "text" and (values.get("text") in ("bins", "skies") or values.get("text") not in phrases):
            raise BuildError(f"{where}: text must name a phrase")
        if kind == "art" and values.get("image") not in extras:
            raise BuildError(f"{where}: image must name one of art.extra")
        seen.add(kind)
        at = f"screen.{n}."
        pack.text(at + "draw", kind)
        for field, value in values.items():
            if field in NUMBERS:
                if not isinstance(value, int) or not -MAX_COORDINATE <= value <= MAX_COORDINATE:
                    raise BuildError(f"{where}: {field} must be a whole number of pixels")
                pack.number(at + field, value)
            elif field in FLAGS:
                pack.number(at + field, bool(value))
            elif field in ("when", "unless"):
                states = value if isinstance(value, list) else [value]
                bad = [v for v in states if v not in STATES]
                if bad:
                    raise BuildError(f"{where}: {field} has unknown states {bad}; use {', '.join(STATES)}")
                pack.text(at + field, ",".join(states))
            elif field == "align":
                if value not in ALIGNS:
                    raise BuildError(f"{where}: align must be one of {', '.join(ALIGNS)}")
                pack.text(at + field, value)
            elif field == "font":
                if value not in FONT_SLOTS:
                    raise BuildError(f"{where}: font must be one of {', '.join(FONT_SLOTS)}")
                pack.text(at + field, value)
            elif field in ("text", "image"):
                pack.text(at + field, value)
        check_fits(where, kind, values, sizes, extras)
    missing = {"panel", "heading", "mascot", "weather"} - seen
    if missing:
        raise BuildError(f"{key}: layout.screen needs a {', '.join(sorted(missing))} (the charge screen uses them)")


def check_fits(where, kind, part, sizes, extras):
    """Art placed at a fixed spot must stay on the screen. Text and bins
    below the heading depend on the lettering, so the previews check those
    (tools/preview warns about anything off screen)."""
    x, y = part.get("x", 0), part.get("y", 0)
    boxes = []
    if kind == "panel":
        boxes.append((x, y) + sizes["bubble"])
    elif kind in ("mascot", "weather"):
        boxes.append((x, y) + sizes[kind])
    elif kind == "art":
        boxes.append((x, y) + extras[part["image"]])
    elif kind == "status":  # all three icons
        w, h = sizes["status"]
        boxes += [(x + i * part.get("stepX", 0), y + i * part.get("stepY", 0), w, h) for i in range(3)]
    elif kind == "bins" and not part.get("belowHeading"):  # all three bins
        w, h = sizes["bin"]
        boxes += [(x + i * part.get("stepX", 0) // 2 - w // 2, y + i * part.get("stepY", 0) // 2, w, h)
                  for i in (-2, 0, 2)]
    for bx, by, w, h in boxes:
        if bx < 0 or by < 0 or bx + w > SCREEN_SIZE or by + h > SCREEN_SIZE:
            raise BuildError(f"{where}: a {kind} at ({bx}, {by}) sized {w}x{h} runs off the {SCREEN_SIZE}x"
                             f"{SCREEN_SIZE} screen")


def _fail(message):
    raise BuildError(message)


# ------------------------------------------------------------------ output

def c_array(key, data):
    lines = [f"// The {key} theme pack, built by tools/themes/build_pack.py from themes/{key}/.",
             "// Do not edit; rebuild it instead.", '#include "theme_packs.h"', "",
             f"static const uint8_t data[{len(data)}] __attribute__((aligned(4))) = {{"]
    for i in range(0, len(data), 24):
        lines.append("    " + ", ".join(f"0x{b:02x}" for b in data[i:i + 24]) + ",")
    lines += ["};", "", f"const theme_pack_t theme_pack_{key.replace('-', '_')} = {{data, sizeof(data)}};", ""]
    return "\n".join(lines)


def read_c(key):
    """A committed pack's bytes, from its C file."""
    src = open(os.path.join(OUT, f"pack_{key}.c")).read()
    body = src[src.index("= {") + 3:src.index("};")]
    return bytes(int(v, 16) for v in re.findall(r"0x([0-9a-f]{2})", body))


def write_catalogue(all_keys, built_in):
    """theme_catalog.c, listing every theme, and the component's
    CMakeLists.txt, which compiles in only the built-in packs. The preview
    and tests define THEME_PACKS_ALL to have every pack built in."""
    lines = ["// Every theme this firmware knows, in the order of themes/themes.json. The",
             "// built-in ones are compiled in; the rest are downloaded from this",
             "// firmware's release and must match the size and SHA-256 here.",
             "// Written by tools/themes/build_pack.py; do not edit.", '#include "theme_packs.h"', ""]
    for key in all_keys:
        ident = key.replace("-", "_")
        if key in built_in:
            lines.append(f"extern const theme_pack_t theme_pack_{ident};")
        else:
            lines += ["#ifdef THEME_PACKS_ALL", f"extern const theme_pack_t theme_pack_{ident};", "#endif"]
    lines += ["", "const theme_catalog_entry_t theme_catalog[] = {"]
    for key in all_keys:
        data = read_c(key)
        name = json.load(open(os.path.join(THEMES, key, "theme.json")))["name"]
        digest = ", ".join(f"0x{b:02x}" for b in hashlib.sha256(data).digest())
        ident = key.replace("-", "_")
        lines.append(f"    {{{json.dumps(key)}, {json.dumps(name, ensure_ascii=False)}, {len(data)}, {int(key in built_in)},")
        lines.append(f"     {{{digest}}},")
        if key in built_in:
            lines.append(f"     &theme_pack_{ident}}},")
        else:
            lines += ["#ifdef THEME_PACKS_ALL", f"     &theme_pack_{ident}}},", "#else", "     NULL},", "#endif"]
    lines += ["};", f"const size_t theme_catalog_count = {len(all_keys)};", ""]
    open(os.path.join(OUT, "theme_catalog.c"), "w").write("\n".join(lines))
    srcs = " ".join(["theme_catalog.c"] + [f"pack_{k}.c" for k in all_keys if k in built_in])
    cmake = ("# The theme catalogue and the packs built into the firmware. Written by\n"
             "# tools/themes/build_pack.py from themes/themes.json; do not edit.\n"
             f"idf_component_register(\n  SRCS {srcs}\n  INCLUDE_DIRS \".\")\n")
    open(os.path.join(OUT, "CMakeLists.txt"), "w").write(cmake)


def main():
    args = sys.argv[1:]
    listing = json.load(open(os.path.join(THEMES, "themes.json")))
    all_keys, built_in = listing["themes"], listing["builtIn"]
    if not all_keys or all_keys[0] not in built_in or any(k not in all_keys for k in built_in):
        sys.exit("error: in themes.json, the first theme (the default) must be in builtIn, "
                 "and builtIn may only name themes in the list")
    if args[:1] == ["--export"] and len(args) == 2:
        os.makedirs(args[1], exist_ok=True)
        for key in all_keys:
            open(os.path.join(args[1], f"{key}.theme"), "wb").write(read_c(key))
        print(f"wrote {len(all_keys)} packs to {args[1]}/")
        return
    if any(a.startswith("-") for a in args) or any(a not in all_keys for a in args):
        sys.exit(__doc__ + "\nThemes: " + ", ".join(all_keys))
    os.makedirs(OUT, exist_ok=True)
    try:
        for key in args or all_keys:
            print(f"{key}:")
            data = build(key)
            open(os.path.join(OUT, f"pack_{key}.c"), "w").write(c_array(key, data))
            print(f"  {len(data):,} bytes")
    except (BuildError, KeyError) as e:
        sys.exit(f"error: {e if isinstance(e, BuildError) else 'theme.json is missing ' + str(e)}")
    write_catalogue(all_keys, built_in)


if __name__ == "__main__":
    main()
