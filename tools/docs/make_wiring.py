#!/usr/bin/env python3
"""Draws the README's wiring diagram for the version 2 hardware.

Run from the repo root:
    python3 tools/docs/make_wiring.py

Writes docs/images/wiring_v2.svg: the XIAO ESP32C6, the 1.54" e-paper module,
the battery, the battery divider and the button, with every connection drawn
as a wire. The boards are drawn roughly to scale with their real pin order.
Wire colours follow the e-paper module's own lead. The text follows the
reader's light or dark mode.
"""
import base64
from pathlib import Path

OUT = Path("docs/images/wiring_v2.svg")
SCREEN = Path("docs/images/screen_today.png")

W, H = 1000, 690

# XIAO ESP32C6, top view with USB-C at the top. 21 x 17.8mm at 12px per mm.
BX, BY, BW, BH = 400, 190, 214, 252
PITCH = 30.5
PIN0 = BY + 34.5
LEFT_PINS = ["D0", "D1", "D2", "D3", "D4", "D5", "D6"]
RIGHT_PINS = ["5V", "GND", "3V3", "D10", "D9", "D8", "D7"]


def xiao_pin(name):
    if name in LEFT_PINS:
        return BX, PIN0 + LEFT_PINS.index(name) * PITCH
    return BX + BW, PIN0 + RIGHT_PINS.index(name) * PITCH


# 1.54" e-paper module with its 8-pin header on the left edge.
MX, MY, MW, MH = 720, 180, 256, 304
MODULE_PINS = ["VCC", "GND", "DIN", "CLK", "CS", "DC", "RST", "BUSY"]


def module_pin(name):
    return MX + 16, MY + 35 + MODULE_PINS.index(name) * 30


# The module's lead colours.
WIRE = {
    "VCC": "#8e8e8e", "GND": "#7b4a22", "DIN": "#2a6fd6", "CLK": "#e2b100",
    "CS": "#e8730c", "DC": "#2e9a3e", "RST": "#ffffff", "BUSY": "#8a3fc8",
}
RED, BLACK, TEAL, PINK = "#d32f2f", "#2b2b2b", "#0f9488", "#c2185b"

# Which XIAO pin each module wire goes to. The four on the left side run
# under the board; the innermost goes to the highest module pin so none cross.
HOOKUP = [
    ("3V3", "VCC"), ("GND", "GND"), ("D10", "DIN"), ("D8", "CLK"),
    ("D6", "CS"), ("D5", "DC"), ("D4", "RST"), ("D3", "BUSY"),
]

parts = []


def add(s):
    parts.append(s)


def wire(points, colour, dashed=False):
    d = "M" + " L".join(f"{x:.1f},{y:.1f}" for x, y in points)
    dash = ' stroke-dasharray="7 6"' if dashed else ""
    add(f'<path d="{d}" class="halo"{dash}/>')
    if colour == "#ffffff":  # a white wire needs an edge to show on white
        add(f'<path d="{d}" fill="none" stroke="#8d8d8d" stroke-width="6" stroke-linejoin="round"{dash}/>')
    add(f'<path d="{d}" fill="none" stroke="{colour}" stroke-width="4" stroke-linejoin="round" stroke-linecap="round"{dash}/>')


def dot(x, y):
    add(f'<circle cx="{x}" cy="{y}" r="5" class="junction"/>')


def ground(x, y):
    """A ground symbol hanging from (x, y)."""
    add(f'<path d="M{x},{y} V{y + 12} M{x - 12},{y + 12} H{x + 12} M{x - 8},{y + 17} H{x + 8} '
        f'M{x - 4},{y + 22} H{x + 4}" class="sym"/>')


# Colour bands, then gold tolerance.
BANDS = {"1MΩ": ["#6b3b16", "#111111", "#1e8a3a"],    # brown, black, green
         "10kΩ": ["#6b3b16", "#111111", "#e07b16"]}   # brown, black, orange


def resistor_v(x, y1, y2, label, value="1MΩ", left=False):
    """A through-hole resistor standing between (x, y1) and (x, y2)."""
    mid = (y1 + y2) / 2
    add(f'<path d="M{x},{y1} V{y2}" class="halo"/>')
    add(f'<path d="M{x},{y1} V{y2}" stroke="#9a9a9a" stroke-width="3"/>')
    add(f'<rect x="{x - 9}" y="{mid - 22}" width="18" height="44" rx="8" fill="#d9c08f" stroke="#a88b55"/>')
    for i, c in enumerate(BANDS[value]):
        add(f'<rect x="{x - 9}" y="{mid - 15 + i * 8}" width="18" height="4" fill="{c}"/>')
    add(f'<rect x="{x - 9}" y="{mid + 13}" width="18" height="4" fill="#c9a227"/>')
    tx, anchor = (x - 16, "end") if left else (x + 16, "start")
    add(f'<text x="{tx}" y="{mid - 2}" class="lbl" text-anchor="{anchor}">{label}</text>')
    add(f'<text x="{tx}" y="{mid + 14}" class="sub" text-anchor="{anchor}">{value}</text>')


def resistor_h(x1, x2, y, label):
    mid = (x1 + x2) / 2
    add(f'<path d="M{x1},{y} H{x2}" stroke="#9a9a9a" stroke-width="3"/>')
    add(f'<rect x="{mid - 22}" y="{y - 9}" width="44" height="18" rx="8" fill="#d9c08f" stroke="#a88b55"/>')
    for i, c in enumerate(["#6b3b16", "#111111", "#1e8a3a"]):
        add(f'<rect x="{mid - 15 + i * 8}" y="{y - 9}" width="4" height="18" fill="{c}"/>')
    add(f'<rect x="{mid + 13}" y="{y - 9}" width="4" height="18" fill="#c9a227"/>')
    add(f'<text x="{mid}" y="{y - 32}" class="lbl" text-anchor="middle">{label}</text>')
    add(f'<text x="{mid}" y="{y - 17}" class="sub" text-anchor="middle">1MΩ</text>')


def capacitor(x, y1, y2):
    mid = (y1 + y2) / 2
    add(f'<path d="M{x},{y1} V{y2}" stroke="#9a9a9a" stroke-width="3"/>')
    add(f'<ellipse cx="{x}" cy="{mid}" rx="13" ry="11" fill="#e0a526" stroke="#a87412"/>')
    add(f'<text x="{x}" y="{mid + 3.5}" text-anchor="middle" font-size="9" font-weight="600" fill="#5a3b00">104</text>')
    add(f'<text x="{x - 20}" y="{mid - 2}" class="lbl" text-anchor="end">C1</text>')
    add(f'<text x="{x - 20}" y="{mid + 14}" class="sub" text-anchor="end">100nF</text>')


def button(x1, x2, y):
    """A 6x6mm tactile button in line between x1 and x2."""
    mid = (x1 + x2) / 2
    add(f'<path d="M{x1},{y} H{x2}" stroke="#9a9a9a" stroke-width="3"/>')
    add(f'<rect x="{mid - 18}" y="{y - 18}" width="36" height="36" rx="3" fill="#3a3a3a" stroke="#1d1d1d"/>')
    add(f'<circle cx="{mid}" cy="{y}" r="10" fill="#1a1a1a" stroke="#555"/>')
    add(f'<text x="{mid}" y="{y + 36}" class="lbl" text-anchor="middle">Button</text>')


def xiao():
    add(f'<rect x="{BX}" y="{BY}" width="{BW}" height="{BH}" rx="10" fill="#1f2428" class="edge"/>')
    # USB-C
    ux = BX + BW / 2 - 28
    add(f'<rect x="{ux}" y="{BY - 16}" width="56" height="34" rx="9" fill="#c4c8cd" stroke="#8b9096"/>')
    add(f'<rect x="{ux + 10}" y="{BY - 9}" width="36" height="14" rx="6" fill="#2a2d31"/>')
    # RF shield
    add(f'<rect x="{BX + 42}" y="{BY + 40}" width="{BW - 84}" height="120" rx="4" fill="#c9ccd1" stroke="#9ca0a6"/>')
    add(f'<text x="{BX + BW / 2}" y="{BY + 96}" text-anchor="middle" font-size="15" font-weight="600" fill="#4a4e54">ESP32-C6</text>')
    add(f'<text x="{BX + BW / 2}" y="{BY + 116}" text-anchor="middle" font-size="11" fill="#5f646b">under the shield</text>')
    add(f'<text x="{BX + BW / 2}" y="{BY + 186}" text-anchor="middle" font-size="14" font-weight="600" fill="#e8e8e8">XIAO ESP32C6</text>')
    # Battery pads on the underside, shown dashed
    for i, name in enumerate(["BAT+", "BAT−"]):
        cx = BX + 80 + i * 54
        add(f'<circle cx="{cx}" cy="{BY + 222}" r="9" fill="none" stroke="#d4af37" stroke-width="2" stroke-dasharray="3 3"/>')
        add(f'<text x="{cx}" y="{BY + 244}" text-anchor="middle" font-size="10" fill="#cfcfcf">{name}</text>')
    used = {p for p, _ in HOOKUP} | {"D0", "D1"}
    for names, side in ((LEFT_PINS, 0), (RIGHT_PINS, 1)):
        for name in names:
            x, y = xiao_pin(name)
            on = name in used
            add(f'<circle cx="{x}" cy="{y}" r="8" fill="{"#e3bd4c" if on else "#8f7a3c"}" stroke="#a6862a"/>')
            tx = x + 16 if side == 0 else x - 16
            anchor = "start" if side == 0 else "end"
            fill = "#f2f2f2" if on else "#7d838a"
            add(f'<text x="{tx}" y="{y + 4.5}" text-anchor="{anchor}" font-size="12" font-weight="600" fill="{fill}">{name}</text>')
    add(f'<text x="{BX + BW / 2}" y="{BY - 28}" text-anchor="middle" class="sub">Top view. Battery pads are on the underside.</text>')


def module():
    add(f'<rect x="{MX}" y="{MY}" width="{MW}" height="{MH}" rx="6" fill="#244b6e" class="edge"/>')
    for name in MODULE_PINS:
        x, y = module_pin(name)
        add(f'<rect x="{x - 7}" y="{y - 7}" width="14" height="14" rx="2" fill="#e3bd4c" stroke="#a6862a"/>')
        add(f'<text x="{x + 14}" y="{y + 4.5}" font-size="12" font-weight="600" fill="#f2f2f2">{name}</text>')
    # Panel and its 200x200 active area, showing a real render of the screen
    px, py = MX + 74, MY + 40
    add(f'<rect x="{px}" y="{py}" width="174" height="200" rx="3" fill="#e9e7e1" stroke="#b9b6ad"/>')
    png = base64.b64encode(SCREEN.read_bytes()).decode()
    add(f'<image x="{px + 7}" y="{py + 10}" width="160" height="160" style="image-rendering:pixelated" '
        f'href="data:image/png;base64,{png}"/>')
    add(f'<rect x="{px + 40}" y="{py + 182}" width="94" height="10" rx="2" fill="#c9a86a"/>')
    add(f'<text x="{MX + MW / 2}" y="{MY + MH - 14}" text-anchor="middle" font-size="13" font-weight="600" fill="#f2f2f2">1.54" e-Paper Module (V2, SSD1681)</text>')
    add(f'<text x="{MX + MW / 2}" y="{MY + MH + 20}" text-anchor="middle" class="sub">Header shown on the edge; it\'s on the back.</text>')


def battery(x, y):
    add(f'<rect x="{x}" y="{y}" width="200" height="86" rx="10" fill="#cfd3d8" stroke="#9aa0a7"/>')
    add(f'<rect x="{x + 200}" y="{y + 14}" width="26" height="58" rx="3" fill="#3b6e3b" stroke="#2a4f2a"/>')
    add(f'<text x="{x + 100}" y="{y + 38}" text-anchor="middle" font-size="14" font-weight="600" fill="#33373c">3.7V LiPo</text>')
    add(f'<text x="{x + 100}" y="{y + 58}" text-anchor="middle" font-size="12" fill="#4a4e54">500mAh, protected</text>')
    add(f'<text x="{x + 236}" y="{y + 28}" font-size="13" font-weight="700" fill="{RED}">+</text>')
    add(f'<text x="{x + 236}" y="{y + 72}" font-size="13" font-weight="700" class="minus">−</text>')


# --- wires to the e-paper module -------------------------------------------
RIGHT_LANE = {"3V3": 632, "GND": 652, "D10": 642, "D8": 660}
LOOP = {  # left side pin: (left lane, bottom, right lane)
    "D6": (386, 470, 676), "D5": (373, 482, 690),
    "D4": (360, 494, 704), "D3": (347, 506, 714),
}


def hookup_wires():
    for pin, target in HOOKUP:
        sx, sy = xiao_pin(pin)
        tx, ty = module_pin(target)
        if pin in RIGHT_LANE:
            lane = RIGHT_LANE[pin]
            pts = [(sx, sy), (lane, sy), (lane, ty), (tx, ty)]
        else:
            left, bottom, right = LOOP[pin]
            pts = [(sx, sy), (left, sy), (left, bottom), (right, bottom), (right, ty), (tx, ty)]
        wire(pts, WIRE[target])


def main():
    add(f'<rect width="{W}" height="{H}" class="bg"/>')
    add('<text x="24" y="38" class="title">Version 2 wiring</text>')
    add('<text x="24" y="60" class="note">Seeed XIAO ESP32C6, Waveshare 1.54" e-Paper Module, 500mAh LiPo. '
        'Dashed lines are on the underside.</text>')

    bat_x, bat_y = 40, 560

    # Battery: solid red up the left side to the divider, dashed to the pads.
    wire([(bat_x + 226, bat_y + 24), (bat_x + 250, bat_y + 24), (bat_x + 250, bat_y - 14),
          (60, bat_y - 14), (60, 120), (200, 120)], RED)
    wire([(bat_x + 250, bat_y + 24), (BX + 80, bat_y + 24), (BX + 80, BY + 231)], RED, dashed=True)
    wire([(bat_x + 226, bat_y + 64), (BX + 134, bat_y + 64), (BX + 134, BY + 231)], BLACK, dashed=True)
    dot(bat_x + 250, bat_y + 24)

    # Battery divider and filter capacitor on D0 (A0).
    d0x, d0y = xiao_pin("D0")
    resistor_v(200, 120, d0y, "R1")
    wire([(200, d0y), (d0x, d0y)], TEAL)
    resistor_h(120, 200, d0y, "R2")
    ground(120, d0y)
    capacitor(250, d0y, d0y + 70)
    ground(250, d0y + 70)
    dot(200, d0y)
    dot(250, d0y)
    add(f'<text x="214" y="105" class="sub">to BAT+</text>')

    # Button on D1 to ground, with a pull-up to 3V3: the chip's internal one
    # doesn't hold in deep sleep, and a floating pin keeps waking the board.
    d1x, d1y = xiao_pin("D1")
    wire([(345, d1y), (d1x, d1y)], PINK)
    button(295, 345, d1y)
    wire([(295, d1y), (285, d1y)], PINK)
    ground(285, d1y)
    resistor_v(368, 120, d1y, "R3", "10kΩ", left=True)
    dot(368, d1y)
    add(f'<text x="368" y="105" class="sub" text-anchor="middle">to 3V3</text>')

    hookup_wires()
    xiao()
    module()
    battery(bat_x, bat_y)

    # Key
    kx, ky = 720, 560
    add(f'<text x="{kx}" y="{ky}" class="lbl">Wire colours</text>')
    add(f'<text x="{kx}" y="{ky + 18}" class="sub">Display wires match the module\'s lead.</text>')
    for i, (name, colour) in enumerate([("Battery +", RED), ("Battery −", BLACK), ("Battery reading", TEAL), ("Button", PINK)]):
        y = ky + 42 + i * 22
        add(f'<path d="M{kx},{y - 4} h28" stroke="{colour}" stroke-width="4" class="keyline"/>')
        add(f'<text x="{kx + 38}" y="{y}" class="sub">{name}</text>')

    css = """
  svg { --surface: #ffffff; --ink: #0b0b0b; --ink2: #52514e; --edge: #c3c2b7; }
  @media (prefers-color-scheme: dark) {
    svg { --surface: #0d1117; --ink: #f0efec; --ink2: #c3c2b7; --edge: #5b5a55; }
  }
  text { font-family: -apple-system, BlinkMacSystemFont, "Segoe UI", Helvetica, Arial, sans-serif; }
  .bg { fill: var(--surface); }
  .title { font-size: 18px; font-weight: 600; fill: var(--ink); }
  .note { font-size: 13px; fill: var(--ink2); }
  .lbl { font-size: 13px; font-weight: 600; fill: var(--ink); }
  .sub { font-size: 12px; fill: var(--ink2); }
  .minus { fill: var(--ink); }
  .edge { stroke: var(--edge); stroke-width: 1.5; }
  .halo { fill: none; stroke: var(--surface); stroke-width: 9; stroke-linejoin: round; }
  .junction { fill: var(--ink); stroke: var(--surface); stroke-width: 2; }
  .sym { fill: none; stroke: var(--ink); stroke-width: 2; stroke-linecap: round; }
  .keyline { stroke-linecap: round; }
"""
    svg = (f'<svg xmlns="http://www.w3.org/2000/svg" viewBox="0 0 {W} {H}" width="{W}" height="{H}" '
           f'role="img" aria-label="Wiring diagram for the version 2 hardware">\n<style>{css}</style>\n'
           + "\n".join(parts) + "\n</svg>\n")
    OUT.write_text(svg)
    print(f"wrote {OUT}")


if __name__ == "__main__":
    main()
