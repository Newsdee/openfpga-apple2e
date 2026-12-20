#!/usr/bin/env python
# -*- coding: utf-8 -*-
"""gen_a2o_vectors.py - build Gate-B TB vectors for tb_a2o_loader.sv (v2 + v3).

Emits into verilog/tb/a2o_vec/:
  <name>.hex     one byte per line, the packed file image
  expected.svh   descriptor expectations for the valid multi-entry cases
                 (generated from the a2o_pack reference model; v2 single-key
                 fixtures only - the v3 fixtures are hand-built and checked
                 inline by the TB against hand-computed descriptors)

Format v2: header "A2",2,pages(1..8); per page name_len(1..16)+name+
count(1..12); per command key_len(1..8)+K key bytes+label_len(1..16)+label.
The expect() list holds the single-key v2 fixtures (the TB checks other
valid cases inline, e.g. klen2ok). Format v3 (M3, 2026-12-19; M4a same day): version byte 03, K=0..8
accepted (0 = display-only, NUL legal at any position), 2048-byte capacity
with the v2 512-B packed limit kept version-conditional. The
malformed/unsupported cases exercise key_len=0, >8 and the v2-only
rejects (K=0, K=3..8).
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


def page3(name, cmds):
    """v3 page. cmds: list of (keys_bytes, label_str); K = len(keys_bytes)
    (0 = display-only reference cell, no key bytes follow)."""
    out = bytes([len(name)]) + name.encode("ascii") + bytes([len(cmds)])
    for keys, lbl in cmds:
        out += bytes([len(keys)]) + keys + bytes([len(lbl)]) + lbl.encode("ascii")
    return out


def build3(pages):
    return bytes([0x41, 0x32, 0x03, len(pages)]) + b"".join(pages)


cases = {}

# valid cases -----------------------------------------------------------
# golden: 1 page, 1 command, single key 'K', label "Up"
cases["golden"] = bytes([0x41, 0x32, 0x02, 0x01, 0x01, 0x44, 0x01, 0x01, 0x4B, 0x02, 0x55, 0x70])
cases["dungeon"] = open(os.path.join(OUT, "..", "..", "..", "sd_root", "Assets",
                          "apple2e", "common", "Overlays", "Dungeon.a2o"), "rb").read()
# ultima1: FROZEN fixture. The live Ultima1.a2o asset was rebased to the
# 5-page two-key profile (commit 0ff3e5e) without regenerating this vector;
# T3 stays on the historical 4-page single-key image. Read the committed
# .hex back so regeneration is idempotent. Rebase deliberately (klen-aware
# expect() + TB size/comment updates) if ever wanted.
cases["ultima1"] = bytes(int(l, 16) for l in
                         open(os.path.join(OUT, "ultima1.hex")) if l.strip())
# max counts: 8 pages x 12 commands (M5 MAX_CMDS), 1-char names/labels
cases["maxcnt"] = build([page(chr(65 + i),
                              [(ord("a") + j, chr(65 + j)) for j in range(12)])
                            for i in range(8)])
assert len(cases["maxcnt"]) == 412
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
# exactly 511: exact512 with the final label 13 chars instead of 14.
# 511 % 4 = 3 -> the DMA tail word is a PARTIAL word: accepted-file
# boundary case for M2 (2048-B storage).
p4b = bytes([16]) + b"Q" * 16 + bytes([6]) + b"".join(
    bytes([1, ord("K"), 16]) + b"L" * 16 for _ in range(5)) + bytes([1, ord("K"), 13]) + b"L" * 13
cases["exact511"] = build([p126, p126, p4b])
assert len(cases["exact511"]) == 511, len(cases["exact511"])

# ---- v3 fixtures (M3, 2026-12-19; M4a lifted K=3..8): version byte 03 ----
# Hand-built like the malformed cases below; the v3-aware reference model
# (P.unpack) re-validates every structure and the hand-computed page
# descriptors the TB checks inline. v3 accepts K=0..8 (M4a); v2 keeps
# rejecting K=0 and K=3..8.
# v3golden: the golden file with version 03 (12 bytes).
cases["v3golden"] = bytes([0x41, 0x32, 0x03, 0x01, 0x01, 0x44, 0x01, 0x01, 0x4B, 0x02, 0x55, 0x70])
# v3mix: K=0 display-only + K=1 + K=2 with NUL as key2 (legal in v3 only).
# 4 + (1+3+1) + (2+9) + (3+12) + (4+2) = 41 bytes; page desc 4/37/3.
cases["v3mix"] = build3([page3("Mix", [
    (b"", "Reference"),
    (b"K", "Climb ladder"),
    (b"T\x00", "AB"),
])])
assert len(cases["v3mix"]) == 41
# v3disp: all-label page - 9 x K=0 display-only cells, 4-char labels.
# 4 + (1+4+1) + 9*(2+4) = 64 bytes; page desc 4/60/9.
cases["v3disp"] = build3([page3("Refs", [(b"", "Ref%d" % j) for j in range(9)])])
assert len(cases["v3disp"]) == 64


def v3page(ch, n=9):
    """max-entry v3 page: 16-char name, 9 x (K=2, 16-char label) = 198 B."""
    return page3(ch * 16, [(bytes([ord("A") + j, ord("a") + j]), "L" * 16)
                           for j in range(n)])


# v3big = 598 bytes > 512: a v2 file of this size would be rejected, the
# v3 rule accepts it (the 512 limit is version-conditional). v3max = 8
# pages = 1588 bytes at 9 cmds/page (M5: 12-cmd pages would reach 2068 B,
# past the 2048 capacity - req_over gates those first). K<=8 maximum 2020 B.
cases["v3big"] = build3([v3page("PQR"[i]) for i in range(3)])
cases["v3max"] = build3([v3page("ABCDEFGH"[i]) for i in range(8)])
assert len(cases["v3big"]) == 598, len(cases["v3big"])
assert len(cases["v3max"]) == 1588, len(cases["v3max"])
# v3klen3: K=3 is ACCEPTED in v3 since M4a (the walk consumes all 3 key
# bytes; the loader descriptor keeps the first two). Was RJ_UNSUPPORTED in M3.
cases["v3klen3"] = build3([page3("D", [(b"ABC", "AB")])])
assert len(cases["v3klen3"]) == 14
# v3seq8: 8-key literal with repeats (M4b storage / M4 paced-dispatch
# fixture): A B R A C A D A - 'A' repeats at positions 0,3,5,7.
# 4 + (1+3+1) + (1+8+1+4) = 23 bytes; page desc 4/19/1.
cases["v3seq8"] = build3([page3("Seq", [(b"ABRACADA", "Seq8")])])
assert len(cases["v3seq8"]) == 23
# v3 rejects
cases["v3klen9"] = build3([page3("D", [(bytes(range(1, 10)), "AB")])])  # RJ_BOUNDS
cases["v3badver"] = b"\x41\x32\x04" + cases["v3golden"][3:]           # RJ_MAGIC
cases["v3junk"] = cases["v3golden"] + b"Z"                            # RJ_JUNK
cases["v3junkmax"] = cases["v3max"] + b"Z" * 32                       # RJ_JUNK (capacity is not permission)

# v3 self-checks: the reference model must agree with the hand-built
# structures and the hand-computed page descriptors the TB checks inline.
assert P.unpack(cases["v3golden"]) == [(b"D", [([0x4B], b"Up")])]
_mx = P.unpack(cases["v3mix"])
assert len(_mx) == 1 and _mx[0][0] == b"Mix"
assert [len(k) for k, _ in _mx[0][1]] == [0, 1, 2]
assert _mx[0][1][2][0] == [0x54, 0x00], "v3 NUL as key2 must unpack"
_ds = P.unpack(cases["v3disp"])
assert len(_ds[0][1]) == 9 and all(len(k) == 0 for k, _ in _ds[0][1])
_bg = P.unpack(cases["v3big"])
assert len(_bg) == 3 and all(len(c) == 9 for _, c in _bg)
assert len(P.unpack(cases["v3max"])) == 8
# M4a accepts: v3 K=3 and the 8-key repeat literal must unpack intact
assert P.unpack(cases["v3klen3"]) == [(b"D", [([0x41, 0x42, 0x43], b"AB")])]
assert P.unpack(cases["v3seq8"]) == [
    (b"Seq", [([0x41, 0x42, 0x52, 0x41, 0x43, 0x41, 0x44, 0x41], b"Seq8")])]
for _bad in ("v3badver", "v3klen9", "v3junk", "v3junkmax"):
    try:
        P.unpack(cases[_bad])
    except P.A2OError:
        pass
    else:
        raise SystemExit("self-check: %s must reject" % _bad)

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
# M5 (MAX_CMDS 12): count 10/12 are LEGAL - real single-key pages, 1-char
# labels; count 13 rejects at the count byte (before the command walk).
cases["cnt10"] = build([page("C10", [(ord("a") + j, chr(65 + j)) for j in range(10)])])
assert len(cases["cnt10"]) == 49
cases["cnt12"] = build([page("C12", [(ord("a") + j, chr(65 + j)) for j in range(12)])])
assert len(cases["cnt12"]) == 57
cases["cnt13"] = g[:6] + b"\x0D" + g[7:]               # RJ_BOUNDS (count 13 > 12)
# M5 count bounds (packer MAX_CMDS 12): 10/12-command pages unpack intact;
# 13 rejects at the count byte. Self-checks live here (not with the v3
# block above) because the cnt fixtures are defined below that block.
assert len(P.unpack(cases["cnt10"])[0][1]) == 10
assert len(P.unpack(cases["cnt12"])[0][1]) == 12
try:
    P.unpack(cases["cnt13"])
except P.A2OError:
    pass
else:
    raise SystemExit("self-check: cnt13 must reject")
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
    print("%-10s %5d bytes" % (name, n))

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
    arr(pre + "_PGS", starts, 11)
    arr(pre + "_PGL", lens, 12)
    arr(pre + "_PGC", counts, 4)
    arr(pre + "_KEY", keys, 7)
    arr(pre + "_OFF", offs, 12)
    arr(pre + "_LEN", lens_c, 5)
    lines.append("localparam int %s_NP = %d;" % (pre, len(pages)))
    lines.append("localparam int %s_NC = %d;" % (pre, len(keys)))
    return "\n".join(lines)

with open(os.path.join(OUT, "expected.svh"), "w", newline="\n") as f:
    f.write("// generated by tools/gen_a2o_vectors.py - do not edit\n")
    for nm in ("dungeon", "ultima1", "maxcnt", "maxstr", "exact512", "exact511", "regr",
               "keyctrl", "keynul"):
        f.write(expect(nm, cases[nm]) + "\n")
print("expected.svh written")
