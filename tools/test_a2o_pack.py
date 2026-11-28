#!/usr/bin/env python3
"""Gate A tests for a2o_pack.py - exact golden bytes, fixtures, boundaries.

Run:  python tools/test_a2o_pack.py     (from the repo root; stdlib only)
"""
import os
import sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from a2o_pack import pack, unpack, A2OError, MAX_BYTES

nfail = 0


def check(name, cond, detail=""):
    global nfail
    if cond:
        print("PASS %s" % name)
    else:
        nfail += 1
        print("FAIL %s %s" % (name, detail))


def expect_reject(name, text, want_line=None):
    try:
        pack(text)
    except A2OError as e:
        ok = want_line is None or e.line == want_line
        check(name, ok, "(line %s, want %s: %s)" % (e.line, want_line, e.reason))
        return
    check(name, False, "(accepted, expected reject)")


def expect_bad_file(name, data):
    try:
        unpack(data)
    except A2OError:
        check(name, True)
        return
    check(name, False, "(accepted, expected reject)")


# --- exact 11-byte golden: one page 'D', key K labelled 'Up' ----------------
GOLDEN = bytes([0x41, 0x32, 0x01, 0x01, 0x01, 0x44, 0x01, 0x4B, 0x02, 0x55, 0x70])
g = pack("[D]\nUp = K\n")
check("golden-11-exact", g == GOLDEN, "(got %s)" % g.hex())
check("golden-11-unpack", unpack(GOLDEN) == [(b"D", [(0x4B, b"Up")])])

# --- 82-byte Dungeon fixture ------------------------------------------------
DUNGEON_SRC = """[Dungeon]
Climb ladder = K
Open coffin = O
Search = I
Attack = A
Unlock chest = U
Cast spell = C
"""
d = pack(DUNGEON_SRC)
check("dungeon-82-size", len(d) == 82, "(got %d)" % len(d))
DUNGEON_HEX = ("41320101" "07" + b"Dungeon".hex() + "06"
               "4b0c" + b"Climb ladder".hex() +
               "4f0b" + b"Open coffin".hex() +
               "4906" + b"Search".hex() +
               "4106" + b"Attack".hex() +
               "550c" + b"Unlock chest".hex() +
               "430a" + b"Cast spell".hex())
check("dungeon-82-exact", d == bytes.fromhex(DUNGEON_HEX))
check("dungeon-roundtrip",
      unpack(d) == [(b"Dungeon", [(0x4B, b"Climb ladder"), (0x4F, b"Open coffin"),
                                  (0x49, b"Search"), (0x41, b"Attack"),
                                  (0x55, b"Unlock chest"), (0x43, b"Cast spell")])])

# --- named keys, case preservation, comments, duplicate keys ----------------
src = ("# comment\n\n[P]\nWait / Eat = SPACE\nSave & Quit = Q\nStats = Z\n"
       "Return = RETURN\nEscape = ESC\nLower = k\n")
p = pack(src)
pg = unpack(p)
check("named-keys", [k for k, _ in pg[0][1]] == [0x20, 0x51, 0x5A, 0x0D, 0x1B, 0x6B])
check("case-preserved", pg[0][1][5] == (0x6B, b"Lower"))
check("label-trim", pg[0][1][0][1] == b"Wait / Eat")
dup = pack("[P]\nA = K\nB = K\n")
check("duplicate-keys-allowed", len(unpack(dup)[0][1]) == 2)

# --- multi-page round trip (8 pages, 6 cmds each = max shape) ---------------
big = "".join("[Page%d]\n" % i + "".join("L%d_%d = %c\n" % (i, j, chr(0x41 + j))
                                         for j in range(6)) for i in range(8))
bp = pack(big)
check("8pages-roundtrip", [(n, len(c)) for n, c in unpack(bp)] ==
      [(b"Page%d" % i, 6) for i in range(8)])
check("8pages-size", len(bp) == 4 + 8 * (1 + 5 + 1 + 6 * (2 + 4)))

# --- author-side rejects -----------------------------------------------------
expect_reject("no-pages", "# nothing\n")
expect_reject("cmd-before-page", "Up = K\n", 1)
expect_reject("bad-header", "[D\nUp = K\n", 1)
expect_reject("bad-line", "[D]\nUp K\n", 2)
expect_reject("empty-label", "[D]\n = K\n", 2)
expect_reject("empty-key", "[D]\nUp =\n", 2)
expect_reject("multi-char-key", "[D]\nUp = KK\n", 2)
expect_reject("named-typo", "[D]\nUp = RETURNN\n", 2)
expect_reject("high-bit-key", "[D]\nUp = \u00e9\n", 2)
expect_reject("control-key", "[D]\nUp = \x01\n", 2)
expect_reject("label-17", "[D]\n" + "x" * 17 + " = K\n", 2)
expect_reject("pagename-17", "[" + "x" * 17 + "]\nUp = K\n", 1)
expect_reject("empty-pagename", "[]\nUp = K\n", 1)
expect_reject("nonascii-label", "[D]\ncaf\u00e9 = K\n", 2)
expect_reject("9-pages", "".join("[P%d]\nA = K\n" % i for i in range(9)), 17)
expect_reject("7-cmds", "[D]\n" + "".join("L%d = K\n" % i for i in range(7)), 8)
expect_reject("empty-page", "[D]\n[E]\nA = K\n")

# --- 16-char boundaries accepted --------------------------------------------
b16 = pack("[" + "P" * 16 + "]\n" + "L" * 16 + " = K\n")
check("16-char-boundaries", unpack(b16) == [(b"P" * 16, [(0x4B, b"L" * 16)])])

# --- exact 512 accepted, 513 rejected ----------------------------------------
# full page = 1+16+1 + 6*(2+16) = 126 bytes. 3 full pages + header = 382;
# page4 = name16 + 5 full cmds + one 14-char label = 124 -> 506;
# page5 = name1 + one 1-char-label cmd = 6 -> 512 exactly.
def sized(last_label):
    s = "".join("[" + "P" * 16 + "]\n" + "".join("L" * 16 + " = K\n" for _ in range(6))
                for _ in range(3))
    s += "[" + "Q" * 16 + "]\n" + "".join("L" * 16 + " = K\n" for _ in range(5))
    s += "x" * 14 + " = K\n"
    s += "[R]\n" + "x" * last_label + " = K\n"
    return s

p512 = pack(sized(1))
check("exact-512", len(p512) == MAX_BYTES, "(got %d)" % len(p512))
check("exact-512-unpack", len(unpack(p512)) == 5)
expect_reject("513-rejected", sized(2))

# --- packed-file validator rejects -------------------------------------------
expect_bad_file("bad-magic", b"X2" + GOLDEN[2:])
expect_bad_file("bad-version", GOLDEN[:2] + b"\x02" + GOLDEN[3:])
expect_bad_file("zero-pages", GOLDEN[:3] + b"\x00" + GOLDEN[4:])
expect_bad_file("9-pages-file", GOLDEN[:3] + b"\x09" + GOLDEN[4:])
expect_bad_file("truncated-mid-label", GOLDEN[:-1])
expect_bad_file("truncated-header", GOLDEN[:3])
expect_bad_file("trailing-junk", GOLDEN + b"\x00")
expect_bad_file("oversize-file", b"\x00" * 513)
expect_bad_file("namelen-0", bytes.fromhex("4132010100") + b"D\x01\x4b\x02Up")
expect_bad_file("namelen-17", bytes([0x41, 0x32, 0x01, 0x01, 17]) + b"D" * 17 +
                b"\x01\x4b\x02Up")
expect_bad_file("cmdcount-0", bytes.fromhex("413201010144") + b"\x00")
expect_bad_file("cmdcount-7", bytes.fromhex("413201010144") + b"\x07")
expect_bad_file("high-bit-key-file", bytes.fromhex("41320101014401") + b"\xcb\x02Up")
expect_bad_file("control-key-file", bytes.fromhex("41320101014401") + b"\x01\x02Up")
expect_bad_file("labellen-0", bytes.fromhex("413201010144014b00"))
expect_bad_file("nonprintable-label", bytes.fromhex("413201010144014b02") + b"\x01p")
expect_bad_file("nonprintable-pagename", bytes.fromhex("4132010101") + b"\x01\x01\x4b\x02Up")
expect_bad_file("empty-file", b"")

print("A2O PACK: %s (nfail=%d)" % ("ALL PASS" if nfail == 0 else "FAIL", nfail))
sys.exit(1 if nfail else 0)