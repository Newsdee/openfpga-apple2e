#!/usr/bin/env python
# -*- coding: utf-8 -*-
"""gen_a2o_vectors.py - build Gate-B TB vectors for tb_a2o_loader.sv.

Emits into verilog/tb/a2o_vec/:
  <name>.hex     one byte per line, the packed file image
  expected.svh   descriptor expectations for the valid multi-entry cases
                 (generated from the a2o_pack reference model)
Run from the repo root with the MSYS2 UCRT64 python.
"""
import os
import sys

sys.path.insert(0, os.path.join(os.path.dirname(__file__)))
import a2o_pack as P

OUT = os.path.join(os.path.dirname(__file__), "..", "verilog", "tb", "a2o_vec")
os.makedirs(OUT, exist_ok=True)


def emit(name, data):
    with open(os.path.join(OUT, name + ".hex"), "w", newline="\n") as f:
        for b in data:
            f.write("%02x\n" % b)
    return len(data)


def page(name, cmds):
    """cmds: list of (key_int, label_str)"""
    out = bytes([len(name)]) + name.encode("ascii") + bytes([len(cmds)])
    for k, lbl in cmds:
        out += bytes([k, len(lbl)]) + lbl.encode("ascii")
    return out


def build(pages):
    return bytes([0x41, 0x32, 0x01, len(pages)]) + b"".join(pages)


cases = {}

# valid cases -----------------------------------------------------------
cases["golden"] = bytes([0x41, 0x32, 0x01, 0x01, 0x01, 0x44, 0x01, 0x4B, 0x02, 0x55, 0x70])
cases["dungeon"] = open(os.path.join(OUT, "..", "..", "..", "sd_root", "Assets",
                          "apple2e", "common", "Commands", "Dungeon.a2o"), "rb").read()
cases["ultima1"] = open(os.path.join(OUT, "..", "..", "..", "sd_root", "Assets",
                          "apple2e", "common", "Commands", "Ultima1.a2o"), "rb").read()
# max counts: 8 pages x 6 commands, 1-char names/labels
cases["maxcnt"] = build([page(chr(65 + i),
                              [(ord("a") + j, chr(65 + j)) for j in range(6)])
                         for i in range(8)])
# max strings: 4 pages x 6 commands, 16-char names and labels (508 bytes)
cases["maxstr"] = build([page("Page%012d" % i,
                              [(ord("A") + j, "Label%011d" % j) for j in range(6)])
                         for i in range(4)])
# exactly 512: 3 full 126-byte pages + page4 with a 14-char last label + page5
p126 = page("N" * 16, [(ord("K"), "L" * 16) for _ in range(6)])
p4 = bytes([16]) + b"Q" * 16 + bytes([6]) + b"".join(
    bytes([ord("K"), 16]) + b"L" * 16 for _ in range(5)) + bytes([ord("K"), 14]) + b"L" * 14
p5 = bytes([1, ord("F"), 1, ord("R"), 1, ord("X")])
cases["exact512"] = build([p126, p126, p126, p4, p5])
assert len(cases["exact512"]) == 512, len(cases["exact512"])
cases["exact513"] = cases["exact512"] + b"Z"

# malformed cases (each must reject; reason in the comment) --------------
g = cases["golden"]
cases["badmagic"] = b"\x42" + g[1:]                    # RJ_MAGIC
cases["badver"] = g[:2] + b"\x02" + g[3:]              # RJ_MAGIC
cases["pages0"] = g[:3] + b"\x00" + g[4:]              # RJ_MAGIC
cases["pages9"] = g[:3] + b"\x09" + g[4:]              # RJ_MAGIC
cases["nlen0"] = g[:4] + b"\x00" + g[5:]               # RJ_BOUNDS
cases["nlen17"] = g[:4] + b"\x11" + g[5:]              # RJ_BOUNDS
cases["cnt0"] = g[:6] + b"\x00" + g[7:]                # RJ_BOUNDS
cases["cnt7"] = g[:6] + b"\x07" + g[7:]                # RJ_BOUNDS
cases["llen0"] = g[:8] + b"\x00" + g[9:]               # RJ_BOUNDS
cases["llen17"] = g[:8] + b"\x11" + g[9:]              # RJ_BOUNDS
cases["badname"] = g[:5] + b"\x1f" + g[6:]             # RJ_PRINT
cases["badlabel"] = g[:9] + b"\x7f" + g[10:]           # RJ_PRINT
cases["keyhigh"] = g[:7] + b"\xcb" + g[8:]             # RJ_PRINT (bit7 set)
cases["keyctrl"] = g[:7] + b"\x01" + g[8:]             # RJ_PRINT
cases["trunc10"] = g[:10]                              # RJ_TRUNC (size 10)
cases["trunc4"] = g[:4]                                # RJ_TRUNC (header only)
cases["truncmid"] = cases["dungeon"][:40]              # RJ_TRUNC mid-record
cases["junk"] = g + b"Z"                               # RJ_JUNK

# same-size replacement pair (82 bytes each, one label byte differs)
d = bytearray(cases["dungeon"])
assert len(d) == 82
cases["repl_a"] = bytes(d)
# find the 'K' key of "Climb ladder" and flip its label's first byte
i = d.index(b"Climb ladder")
d[i] = ord("X")
cases["repl_b"] = bytes(d)

for name, data in cases.items():
    n = emit(name, data)
    print("%-10s %3d bytes" % (name, n))

# expected descriptors for the valid multi-entry cases ------------------
def expect(name, data):
    pages = P.unpack(data)
    lines = []
    starts, lens, counts, keys, offs, lens_c = [], [], [], [], [], []
    off = 4
    for pname, cmds in pages:
        starts.append(off)
        rec = 1 + len(pname) + 1 + sum(2 + len(lbl) for _, lbl in cmds)
        lens.append(rec)
        counts.append(len(cmds))
        o = off + 1 + len(pname) + 1
        for k, lbl in cmds:
            keys.append(k)
            offs.append(o + 2)
            lens_c.append(len(lbl))
            o += 2 + len(lbl)
        off += rec
    def arr(nm, vals, w):
        lines.append("localparam int %s_N = %d;" % (nm, len(vals)))
        lines.append("localparam logic [%d:0] %s [0:%d] = '{" % (w - 1, nm, len(vals) - 1))
        lines.append("    " + ", ".join("%d'h%x" % (w, v) for v in vals) + "};")
    pre = name.upper()
    arr(pre + "_PGS", starts, 10)
    arr(pre + "_PGL", lens, 10)
    arr(pre + "_PGC", counts, 3)
    arr(pre + "_KEY", keys, 7)
    arr(pre + "_OFF", offs, 10)
    arr(pre + "_LEN", lens_c, 5)
    lines.append("localparam int %s_NP = %d;" % (pre, len(pages)))
    lines.append("localparam int %s_NC = %d;" % (pre, len(keys)))
    return "\n".join(lines)

with open(os.path.join(OUT, "expected.svh"), "w", newline="\n") as f:
    f.write("// generated by tools/gen_a2o_vectors.py - do not edit\n")
    for nm in ("dungeon", "ultima1", "maxcnt", "maxstr", "exact512"):
        f.write(expect(nm, cases[nm]) + "\n")
print("expected.svh written")