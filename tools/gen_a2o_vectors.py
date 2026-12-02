#!/usr/bin/env python
# -*- coding: utf-8 -*-
"""gen_a2o_vectors.py - build Gate-B TB vectors for tb_a2o_loader.sv (format v2).

Emits into verilog/tb/a2o_vec/:
  <name>.hex     one byte per line, the packed file image
  expected.svh   descriptor expectations for the valid multi-entry cases
                 (generated from the a2o_pack reference model)

Format v2: header "A2",2,pages(1..8); per page name_len(1..16)+name+
count(1..9); per command key_len(1..8)+K key bytes+label_len(1..16)+label.
This release executes exactly one key per command, so all VALID vectors use
key_len=1. The malformed/unsupported cases exercise key_len=0, 2..8, >8.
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
    """cmds: list of (key_int, label_str)  (single-key commands, key_len=1)"""
    out = bytes([len(name)]) + name.encode("ascii") + bytes([len(cmds)])
    for k, lbl in cmds:
        out += bytes([1, k, len(lbl)]) + lbl.encode("ascii")
    return out


def build(pages):
    return bytes([0x41, 0x32, 0x02, len(pages)]) + b"".join(pages)


cases = {}

# valid cases -----------------------------------------------------------
# golden: 1 page, 1 command, single key 'K', label "Up"
cases["golden"] = bytes([0x41, 0x32, 0x02, 0x01, 0x01, 0x44, 0x01, 0x01, 0x4B, 0x02, 0x55, 0x70])
cases["dungeon"] = open(os.path.join(OUT, "..", "..", "..", "sd_root", "Assets",
                          "apple2e", "common", "Overlays", "Dungeon.a2o"), "rb").read()
cases["ultima1"] = open(os.path.join(OUT, "..", "..", "..", "sd_root", "Assets",
                          "apple2e", "common", "Overlays", "Ultima1.a2o"), "rb").read()
# max counts: 8 pages x 9 commands, 1-char names/labels
cases["maxcnt"] = build([page(chr(65 + i),
                              [(ord("a") + j, chr(65 + j)) for j in range(9)])
                         for i in range(8)])
# max strings: 4 pages x 5 commands, 16-char names and labels (fits 512)
cases["maxstr"] = build([page("Page%012d" % i,
                              [(ord("A") + j, "Label%011d" % j) for j in range(5)])
                         for i in range(4)])
# regression: page1 = 2 commands, page2 = 9 distinct commands (acceptance test)
cases["regr"] = build([
    page("Alpha", [(ord("K"), "Climb ladder"), (ord("O"), "Open coffin")]),
    page("Beta",  [(ord(chr(65 + j)), "Cmd%01d" % j) for j in range(9)]),
])
# exactly 512: two full 189-byte pages + a page that fills the remainder
p126 = page("N" * 16, [(ord("K"), "L" * 16) for _ in range(9)])
# page4: 16-char name, 5 x 16-char labels + 1 x 14-char label
p4 = bytes([16]) + b"Q" * 16 + bytes([6]) + b"".join(
    bytes([1, ord("K"), 16]) + b"L" * 16 for _ in range(5)) + bytes([1, ord("K"), 14]) + b"L" * 14
cases["exact512"] = build([p126, p126, p4])
assert len(cases["exact512"]) == 512, len(cases["exact512"])
cases["exact513"] = cases["exact512"] + b"Z"

# malformed cases (each must reject; reason in the comment) --------------
g = cases["golden"]
# golden layout: [0]=41 [1]=32 [2]=02 [3]=01(pages) [4]=01(nlen) [5]=44
#                 [6]=01(count) [7]=01(key_len) [8]=4B(key) [9]=02(llen)
#                 [10]=55 [11]=70
cases["badmagic"] = b"\x42" + g[1:]                    # RJ_MAGIC
cases["badver"] = g[:2] + b"\x01" + g[3:]              # RJ_MAGIC (version 1)
cases["pages0"] = g[:3] + b"\x00" + g[4:]              # RJ_MAGIC
cases["pages9"] = g[:3] + b"\x09" + g[4:]              # RJ_MAGIC
cases["nlen0"] = g[:4] + b"\x00" + g[5:]               # RJ_BOUNDS
cases["nlen17"] = g[:4] + b"\x11" + g[5:]              # RJ_BOUNDS
cases["cnt0"] = g[:6] + b"\x00" + g[7:]                # RJ_BOUNDS
cases["cnt10"] = g[:6] + b"\x0A" + g[7:]               # RJ_BOUNDS (count 10 > 9)
cases["klen0"] = g[:7] + b"\x00" + g[8:]               # RJ_BOUNDS (key_len 0)
cases["klen9"] = g[:7] + b"\x09" + g[8:]               # RJ_BOUNDS (key_len 9 > 8)
cases["klen2"] = g[:7] + b"\x02" + g[8:]               # RJ_UNSUPPORTED (multi-key)
cases["klen8"] = g[:7] + b"\x08" + g[8:]               # RJ_UNSUPPORTED (multi-key)
cases["llen0"] = g[:9] + b"\x00" + g[10:]              # RJ_BOUNDS
cases["llen17"] = g[:9] + b"\x11" + g[10:]             # RJ_BOUNDS
cases["badname"] = g[:5] + b"\x1f" + g[6:]             # RJ_PRINT
cases["badlabel"] = g[:10] + b"\x7f" + g[11:]          # RJ_PRINT
cases["keyhigh"] = g[:8] + b"\xcb" + g[9:]             # RJ_PRINT (bit7 set)
# 2026-12-02 Ctrl support: control codes 0x00-0x1F are legal keys
# (IIe Ctrl+<key> bytes). keyctrl (0x01=Ctrl+A) and keynul (0x00=NUL as
# FIRST key) are VALID; key2nul (NUL as SECOND key = "no second key"
# marker) and keydel (0x7F, above the key space) still reject.
cases["keyctrl"] = g[:8] + b"\x01" + g[9:]             # VALID: Ctrl+A
cases["keynul"] = g[:8] + b"\x00" + g[9:]              # VALID: NUL as key1
cases["key2nul"] = g[:7] + b"\x02" + b"\x4b\x00" + g[9:]  # RJ_PRINT: NUL as key2
cases["keydel"] = g[:8] + b"\x7f" + g[9:]              # RJ_PRINT (DEL not a key)
cases["trunc10"] = g[:10]                              # RJ_TRUNC (size 10)
cases["trunc4"] = g[:4]                                # RJ_TRUNC (header only)
cases["truncmid"] = cases["dungeon"][:40]              # RJ_TRUNC mid-record
cases["junk"] = g + b"Z"                               # RJ_JUNK

# same-size replacement pair (88 bytes each, one label byte differs)
d = bytearray(cases["dungeon"])
assert len(d) == 88, len(d)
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
        rec = 1 + len(pname) + 1 + sum(3 + len(lbl) for _, lbl in cmds)
        lens.append(rec)
        counts.append(len(cmds))
        o = off + 1 + len(pname) + 1
        for keys_seq, lbl in cmds:
            assert len(keys_seq) == 1, "valid vectors are single-key"
            keys.append(keys_seq[0])
            offs.append(o + 3)          # v2: key_len(1)+key(1)+label_len(1)
            lens_c.append(len(lbl))
            o += 3 + len(lbl)
        off += rec
    def arr(nm, vals, w):
        lines.append("localparam int %s_N = %d;" % (nm, len(vals)))
        lines.append("localparam logic [%d:0] %s [0:%d] = '{" % (w - 1, nm, len(vals) - 1))
        lines.append("    " + ", ".join("%d'h%x" % (w, v) for v in vals) + "};")
    pre = name.upper()
    arr(pre + "_PGS", starts, 10)
    arr(pre + "_PGL", lens, 10)
    arr(pre + "_PGC", counts, 4)
    arr(pre + "_KEY", keys, 7)
    arr(pre + "_OFF", offs, 10)
    arr(pre + "_LEN", lens_c, 5)
    lines.append("localparam int %s_NP = %d;" % (pre, len(pages)))
    lines.append("localparam int %s_NC = %d;" % (pre, len(keys)))
    return "\n".join(lines)

with open(os.path.join(OUT, "expected.svh"), "w", newline="\n") as f:
    f.write("// generated by tools/gen_a2o_vectors.py - do not edit\n")
    for nm in ("dungeon", "ultima1", "maxcnt", "maxstr", "exact512", "regr",
               "keyctrl", "keynul"):
        f.write(expect(nm, cases[nm]) + "\n")
print("expected.svh written")
