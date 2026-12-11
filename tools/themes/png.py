"""Reads and writes PNGs with only the standard library, so the theme tools
need nothing installed and run on any system.

read() handles every standard PNG: greyscale, RGB, palette, with or without
alpha, 1 to 16 bits, interlaced or not. It returns each pixel as a grey
level from 0 (black) to 255 (white), composited over white, so transparent
areas count as paper.
"""
import struct
import zlib

SIGNATURE = b"\x89PNG\r\n\x1a\n"

# Adam7 interlacing: (x start, y start, x step, y step) for each pass
ADAM7 = [(0, 0, 8, 8), (4, 0, 8, 8), (0, 4, 4, 8), (2, 0, 4, 4), (0, 2, 2, 4), (1, 0, 2, 2), (0, 1, 1, 2)]
CHANNELS = {0: 1, 2: 3, 3: 1, 4: 2, 6: 4}


class PngError(Exception):
    pass


def _unfilter(data, pos, width_bytes, height, bpp):
    """Undoes the per-row filters. Returns the rows and where they ended."""
    rows, prev = [], bytearray(width_bytes)
    for _ in range(height):
        kind = data[pos]
        row = bytearray(data[pos + 1:pos + 1 + width_bytes])
        pos += 1 + width_bytes
        if kind == 1:
            for i in range(bpp, width_bytes):
                row[i] = (row[i] + row[i - bpp]) & 0xFF
        elif kind == 2:
            for i in range(width_bytes):
                row[i] = (row[i] + prev[i]) & 0xFF
        elif kind == 3:
            for i in range(width_bytes):
                left = row[i - bpp] if i >= bpp else 0
                row[i] = (row[i] + ((left + prev[i]) >> 1)) & 0xFF
        elif kind == 4:
            for i in range(width_bytes):
                a = row[i - bpp] if i >= bpp else 0
                b = prev[i]
                c = prev[i - bpp] if i >= bpp else 0
                p = a + b - c
                pa, pb, pc = abs(p - a), abs(p - b), abs(p - c)
                row[i] = (row[i] + (a if pa <= pb and pa <= pc else b if pb <= pc else c)) & 0xFF
        elif kind != 0:
            raise PngError(f"unknown row filter {kind}")
        rows.append(row)
        prev = row
    return rows, pos


def _samples(row, count, depth):
    """The row's samples as integers."""
    if depth == 8:
        return list(row[:count])
    if depth == 16:
        return [(row[2 * i] << 8) | row[2 * i + 1] for i in range(count)]
    per_byte, mask = 8 // depth, (1 << depth) - 1
    return [(row[i // per_byte] >> (8 - depth * (i % per_byte + 1))) & mask for i in range(count)]


def read(path):
    """(width, height, rows of grey levels 0-255) from a PNG file."""
    data = open(path, "rb").read()
    if data[:8] != SIGNATURE:
        raise PngError(f"{path} is not a PNG")
    pos, idat, palette, trns = 8, [], None, None
    while pos < len(data):
        length, kind = struct.unpack_from(">I4s", data, pos)
        body = data[pos + 8:pos + 8 + length]
        pos += 12 + length
        if kind == b"IHDR":
            w, h, depth, colour, _, _, interlace = struct.unpack(">IIBBBBB", body)
        elif kind == b"PLTE":
            palette = [tuple(body[i:i + 3]) for i in range(0, len(body), 3)]
        elif kind == b"tRNS":
            trns = body
        elif kind == b"IDAT":
            idat.append(body)
        elif kind == b"IEND":
            break
    if colour not in CHANNELS:
        raise PngError(f"{path}: unknown colour type {colour}")
    raw = zlib.decompress(b"".join(idat))
    channels = CHANNELS[colour]
    top = (1 << depth) - 1

    def grey_of(px):
        """Grey level of one pixel's samples, over white."""
        if colour == 3:
            r, g, b = palette[px[0]]
            a = trns[px[0]] if trns and px[0] < len(trns) else 255
            return _over_white(0.299 * r + 0.587 * g + 0.114 * b, a)
        scale = 255 / top
        if colour in (0, 4):
            v = px[0] * scale
            if colour == 4:
                return _over_white(v, px[1] * scale)
            if trns and px[0] == struct.unpack(">H", trns[:2])[0]:
                return 255.0
            return v
        r, g, b = (s * scale for s in px[:3])
        if colour == 6:
            return _over_white(0.299 * r + 0.587 * g + 0.114 * b, px[3] * scale)
        if trns and tuple(px[:3]) == struct.unpack(">HHH", trns[:6]):
            return 255.0
        return 0.299 * r + 0.587 * g + 0.114 * b

    out = [[255.0] * w for _ in range(h)]
    passes = ADAM7 if interlace else [(0, 0, 1, 1)]
    pos = 0
    bpp = max(1, channels * depth // 8)
    for x0, y0, dx, dy in passes:
        pw, ph = (w - x0 + dx - 1) // dx, (h - y0 + dy - 1) // dy
        if pw <= 0 or ph <= 0:
            continue
        rows, pos = _unfilter(raw, pos, (pw * channels * depth + 7) // 8, ph, bpp)
        for j, row in enumerate(rows):
            samples = _samples(row, pw * channels, depth)
            for i in range(pw):
                out[y0 + j * dy][x0 + i * dx] = grey_of(samples[i * channels:(i + 1) * channels])
    return w, h, out


def _over_white(v, a):
    return v * a / 255 + 255 * (1 - a / 255)


def write(path, rows, ink=(0, 0, 0), paper=(255, 255, 255)):
    """Writes rows of booleans (True = ink) as an RGB PNG."""
    with open(path, "wb") as f:
        f.write(to_bytes(rows, ink, paper))


def encode(w, h, colour, raw):
    """A PNG from filtered rows (colour type 0 grey or 2 RGB, 8 bits)."""
    def chunk(kind, body):
        return struct.pack(">I", len(body)) + kind + body + struct.pack(">I", zlib.crc32(kind + body))
    return (SIGNATURE + chunk(b"IHDR", struct.pack(">IIBBBBB", w, h, 8, colour, 0, 0, 0))
            + chunk(b"IDAT", zlib.compress(raw, 9)) + chunk(b"IEND", b""))


def to_bytes(rows, ink=(0, 0, 0), paper=(255, 255, 255)):
    """Rows of booleans as RGB PNG bytes, for embedding."""
    h, w = len(rows), len(rows[0])
    raw = b"".join(b"\0" + b"".join(bytes(ink if c else paper) for c in row) for row in rows)
    return encode(w, h, 2, raw)
