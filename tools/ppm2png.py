#!/usr/bin/env python
# -*- coding: utf-8 -*-
# ppm2png.py - convert a whitespace-separated RGB pixel dump (3 ints per
# pixel, row-major) to a PNG. Stdlib only (zlib + struct) - no PIL.
#
# Usage:  python ppm2png.py in.txt out.png WIDTH HEIGHT
#
# The dump is Verilator $fwrite output: values may be space-padded to the
# argument bit width, so split on whitespace (padding is irrelevant).
import struct
import sys
import zlib


def chunk(tag, data):
    c = struct.pack(">I", len(data)) + tag + data
    return c + struct.pack(">I", zlib.crc32(tag + data) & 0xFFFFFFFF)


def main():
    if len(sys.argv) != 5:
        print("usage: ppm2png.py in.txt out.png WIDTH HEIGHT")
        return 2
    path, out, w, h = sys.argv[1], sys.argv[2], int(sys.argv[3]), int(sys.argv[4])
    toks = open(path, "r").read().split()
    need = w * h * 3
    if len(toks) < need:
        print("short: have %d tokens, need %d" % (len(toks), need))
        return 1
    vals = [int(t) & 0xFF for t in toks[:need]]
    raw = bytearray()
    for y in range(h):
        raw.append(0)  # filter type 0 (None) per scanline
        row = vals[y * w * 3:(y + 1) * w * 3]
        raw.extend(row)
    ihdr = struct.pack(">IIBBBBB", w, h, 8, 2, 0, 0, 0)  # 8-bit RGB
    png = (b"\x89PNG\r\n\x1a\n"
           + chunk(b"IHDR", ihdr)
           + chunk(b"IDAT", zlib.compress(bytes(raw), 6))
           + chunk(b"IEND", b""))
    open(out, "wb").write(png)
    print("%s -> %s (%dx%d, %d bytes)" % (path, out, w, h, len(png)))
    return 0


if __name__ == "__main__":
    sys.exit(main())
