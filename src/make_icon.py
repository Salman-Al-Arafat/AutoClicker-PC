#!/usr/bin/env python3
"""Regenerate autoclicker.ico: every size rendered from vector shapes
(supersampled), small sizes get a simplified bolder design so they stay
crisp instead of turning muddy when Windows scales them."""
import struct, io
from PIL import Image, ImageDraw

SIZES = [16, 20, 24, 28, 32, 40, 48, 64, 96, 128, 256]
TOP = (57, 66, 100)
BOT = (33, 39, 61)
RING = (201, 209, 246, 255)
OUTLINE = (24, 29, 48, 255)


def render(size):
    ss = max(4, min(32, 1024 // size))
    n = size * ss
    k = n / 256.0  # design space is 256x256
    img = Image.new("RGBA", (n, n), (0, 0, 0, 0))
    # vertical gradient clipped to squircle
    grad = Image.new("RGB", (1, n))
    for y in range(n):
        t = y / max(1, n - 1)
        grad.putpixel((0, y), tuple(int(TOP[i] + (BOT[i] - TOP[i]) * t) for i in range(3)))
    grad = grad.resize((n, n)).convert("RGBA")
    mask = Image.new("L", (n, n), 0)
    ImageDraw.Draw(mask).rounded_rectangle([0, 0, n - 1, n - 1], radius=57 * k, fill=255)
    img.paste(grad, (0, 0), mask)
    d = ImageDraw.Draw(img)
    small = size <= 32
    cx = cy = 128 * k
    if small:
        r, w = 92 * k, 21 * k
        d.ellipse([cx - r, cy - r, cx + r, cy + r], outline=RING, width=max(1, round(w)))
    else:
        for r, w in ((90 * k, 13 * k), (67 * k, 11 * k)):
            d.ellipse([cx - r, cy - r, cx + r, cy + r], outline=RING, width=max(1, round(w)))
    # cursor arrow, slightly enlarged on small sizes
    pts = [(102, 84), (102, 180), (129, 153), (151, 198), (170, 189), (147, 144), (188, 144)]
    if small:
        pts = [(128 + (x - 128) * 1.14, 128 + (y - 128) * 1.14) for x, y in pts]
    pts = [(x * k, y * k) for x, y in pts]
    ow = (15 if small else 10) * k
    d.line(pts + [pts[0]], fill=OUTLINE, width=max(1, round(ow)), joint="curve")
    for x, y in pts:
        d.ellipse([x - ow / 2, y - ow / 2, x + ow / 2, y + ow / 2], fill=OUTLINE)
    d.polygon(pts, fill=(255, 255, 255, 255))
    return img.resize((size, size), Image.LANCZOS)


def main():
    pngs = []
    for s in SIZES:
        buf = io.BytesIO()
        render(s).save(buf, "PNG", optimize=True)
        pngs.append((s, buf.getvalue()))
    out = io.BytesIO()
    out.write(struct.pack("<HHH", 0, 1, len(pngs)))
    offset = 6 + 16 * len(pngs)
    for s, data in pngs:
        out.write(struct.pack("<BBBBHHII", s % 256, s % 256, 0, 0, 1, 32, len(data), offset))
        offset += len(data)
    for _, data in pngs:
        out.write(data)
    open("autoclicker.ico", "wb").write(out.getvalue())
    print("autoclicker.ico", len(out.getvalue()), "bytes,", len(pngs), "sizes", SIZES)


if __name__ == "__main__":
    main()
