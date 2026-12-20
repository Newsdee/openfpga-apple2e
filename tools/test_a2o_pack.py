#!/usr/bin/env python3
"""Gate A tests for a2o_pack.py - exact golden bytes, fixtures, boundaries.

Format v2 (2026-11-28 migration): header "A2",2,pages; per page
1+N+1; per command 1+K+1+L (key length K; this release K=1..2, K=3..8
reserved/unsupported).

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


def expect_ok_file(name, data, want=None):
    try:
        got = unpack(data)
    except A2OError as e:
        check(name, False, "(rejected: %s)" % e.reason)
        return
    check(name, want is None or got == want,
          ("(got %s)" % (got,)) if want is not None else "")


# --- exact 12-byte golden: one page 'D', key K labelled 'Up' ----------------
# 41 32 02 01 | 01 44 01 | 01 4B 02 55 70
GOLDEN = bytes.fromhex("41320201014401014b025570")
g = pack("[D]\nUp = K\n")
check("golden-12-exact", g == GOLDEN, "(got %s)" % g.hex())
# v2 unpack returns [(name, [(key_list, label), ...])]
check("golden-12-unpack", unpack(GOLDEN) == [(b"D", [([0x4B], b"Up")])])

# --- 88-byte Dungeon fixture ------------------------------------------------
DUNGEON_SRC = """[Dungeon]
Climb ladder = K
Open coffin = O
Search = I
Attack = A
Unlock chest = U
Cast spell = C
"""
d = pack(DUNGEON_SRC)
check("dungeon-88-size", len(d) == 88, "(got %d)" % len(d))
DUNGEON_HEX = ("41320201" "07" + b"Dungeon".hex() + "06"
               "01" + "4b0c" + b"Climb ladder".hex() +
               "01" + "4f0b" + b"Open coffin".hex() +
               "01" + "4906" + b"Search".hex() +
               "01" + "4106" + b"Attack".hex() +
               "01" + "550c" + b"Unlock chest".hex() +
               "01" + "430a" + b"Cast spell".hex())
check("dungeon-88-exact", d == bytes.fromhex(DUNGEON_HEX))
check("dungeon-roundtrip",
      unpack(d) == [(b"Dungeon", [([0x4B], b"Climb ladder"), ([0x4F], b"Open coffin"),
                                  ([0x49], b"Search"), ([0x41], b"Attack"),
                                  ([0x55], b"Unlock chest"), ([0x43], b"Cast spell")])])

# --- named keys, case preservation, comments, duplicate keys ----------------
src = ("# comment\n\n[P]\nWait / Eat = SPACE\nSave & Quit = Q\nStats = Z\n"
       "Return = RETURN\nEscape = ESC\nLower = k\n")
p = pack(src)
pg = unpack(p)
check("named-keys", [k[0] for k, _ in pg[0][1]] == [0x20, 0x51, 0x5A, 0x0D, 0x1B, 0x6B])
check("case-preserved", pg[0][1][5] == ([0x6B], b"Lower"))
check("label-trim", pg[0][1][0][1] == b"Wait / Eat")
dup = pack("[P]\nA = K\nB = K\n")
check("duplicate-keys-allowed", len(unpack(dup)[0][1]) == 2)

# --- two-key commands (2026-12-01): K=2 is legal, sequential tap -----------
two = pack("[P]\nTalk to guard = T B\nSingle = A\n")
check("two-key-roundtrip", unpack(two)[0][1] ==
      [([0x54, 0x42], b"Talk to guard"), ([0x41], b"Single")])
# page hdr 3 + cmd1 (1+2+1+13) + cmd2 (1+1+1+6) = 3 + 17 + 9
check("two-key-size", len(two) == 4 + 3 + 17 + 9)
expect_reject("three-keys", "[D]\nUp = K K K\n", 2)
kf = bytes.fromhex("41320201014401025442027279")
check("two-key-file-roundtrip", unpack(kf) == [(b"D", [([0x54, 0x42], b"ry")])])

# --- multi-page round trip (8 pages x 6 cmds = max page count) --------------
big = "".join("[Page%d]\n" % i + "".join("L%d_%d = %c\n" % (i, j, chr(0x41 + j))
                                         for j in range(6)) for i in range(8))
bp = pack(big)
check("8pages-roundtrip", [(n, len(c)) for n, c in unpack(bp)] ==
      [(b"Page%d" % i, 6) for i in range(8)])
# v2 command = 1(key len) + 1(key) + 1(label len) + 4(label) = 7 bytes
check("8pages-size", len(bp) == 4 + 8 * (1 + 5 + 1 + 6 * 7))

# --- 12 commands per page accepted, 13 rejected (M5: MAX_CMDS 9 -> 12) ------
nine = "[P]\n" + "".join("L%d = K\n" % i for i in range(9))
check("9-cmds-ok", len(unpack(pack(nine))[0][1]) == 9)
twelve = "[P]\n" + "".join("L%d = K\n" % i for i in range(12))
check("12-cmds-ok", len(unpack(pack(twelve))[0][1]) == 12)
expect_reject("13-cmds", "[D]\n" + "".join("L%d = K\n" % i for i in range(13)), 14)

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
expect_reject("empty-page", "[D]\n[E]\nA = K\n")

# --- 16-char boundaries accepted --------------------------------------------
b16 = pack("[" + "P" * 16 + "]\n" + "L" * 16 + " = K\n")
check("16-char-boundaries", unpack(b16) == [(b"P" * 16, [([0x4B], b"L" * 16)])])

# --- exact 512 accepted, 513 rejected ----------------------------------------
# v2 sizes: full page (16-char name, 6 x 16-char-label cmds) =
#   1+16+1 + 6*(1+1+1+16) = 18 + 114 = 132.
# 3 full pages + header = 3*132 + 4 = 400.
# page4: 16-char name + 4 full cmds = 18 + 76 = 94  -> 494.
# page5: 9-char name + one cmd with L-char label = 1+9+1 + 3+L = 14+L.
# 494 + 14+L = 512  ->  L = 4;  L = 5 is 513.
def sized(last_label):
    s = "".join("[" + "P" * 16 + "]\n" + "".join("L" * 16 + " = K\n" for _ in range(6))
                for _ in range(3))
    s += "[" + "Q" * 16 + "]\n" + "".join("L" * 16 + " = K\n" for _ in range(4))
    s += "[" + "R" * 9 + "]\n" + "x" * last_label + " = K\n"
    return s

p512 = pack(sized(4))
check("exact-512", len(p512) == MAX_BYTES, "(got %d)" % len(p512))
check("exact-512-unpack", len(unpack(p512)) == 5)
expect_reject("513-rejected", sized(5))

# --- packed-file validator rejects -------------------------------------------
expect_bad_file("bad-magic", b"X2" + GOLDEN[2:])
expect_bad_file("bad-version", GOLDEN[:2] + b"\x01" + GOLDEN[3:])
expect_bad_file("zero-pages", GOLDEN[:3] + b"\x00" + GOLDEN[4:])
expect_bad_file("9-pages-file", GOLDEN[:3] + b"\x09" + GOLDEN[4:])
expect_bad_file("truncated-mid-label", GOLDEN[:-1])
expect_bad_file("truncated-header", GOLDEN[:3])
expect_bad_file("trailing-junk", GOLDEN + b"\x00")
expect_bad_file("oversize-file", b"\x00" * 513)
expect_bad_file("namelen-0", bytes.fromhex("4132020100") + b"D\x01\x01\x4b\x02Up")
expect_bad_file("namelen-17", bytes([0x41, 0x32, 0x02, 0x01, 17]) + b"D" * 17 +
                b"\x01\x01\x4b\x02Up")
expect_bad_file("cmdcount-0", bytes.fromhex("413202010144") + b"\x00")
expect_bad_file("cmdcount-13", bytes.fromhex("413202010144") + b"\x0d")
expect_bad_file("keylen-0", bytes.fromhex("41320201014401") + b"\x00")
# --- Ctrl codes (2026-12-02): binary keys accept 0x00-0x1F -----------------
# caret notation in .txt; raw control bytes rejected there; NUL legal as
# first key only (0x00 as key2 marks "no second key"); 0x7F still outside.
check("caret-text-packs-0x03",
      pack("[D]\nUp = ^C\n") == bytes.fromhex("413202010144010103025570"))
expect_ok_file("ctrl-key-file", bytes.fromhex("41320201014401") + b"\x01\x01\x02Up",
               [(b"D", [([0x01], b"Up")])])
expect_ok_file("ctrl-key2-file", bytes.fromhex("41320201014401024b") + b"\x02\x02Up",
               [(b"D", [([0x4B, 0x02], b"Up")])])
expect_bad_file("keylen-2-nul", bytes.fromhex("41320201014401024b") + b"\x00\x02Up")
expect_bad_file("keydel-file", bytes.fromhex("41320201014401") + b"\x01\x7f\x02Up")
expect_bad_file("keylen-3", bytes.fromhex("41320201014401") + b"\x03XYZ\x02Up")
expect_bad_file("high-bit-key-file", bytes.fromhex("41320201014401") + b"\x01\xcb\x02Up")
expect_bad_file("labellen-0", bytes.fromhex("413202010144014b00"))
expect_bad_file("nonprintable-label", bytes.fromhex("413202010144014b02") + b"\x01p")
expect_bad_file("nonprintable-pagename", bytes.fromhex("41320201") + b"\x01" +
                b"\x01\x01\x01\x4b\x02Up")
expect_bad_file("empty-file", b"")


# --- v3 (M4 tools milestone): packer v3 output, quoted literals, display-only ---
# pack(text, v3=True) / CLI --v3 emits version byte 03, accepts K=0..8 and
# uses the 2048-byte capacity. The v2 tests above are the byte-identity
# guard: the v3 work must not change a single v2 output byte.

def expect_reject_msg(name, src, frag, want_line=None, v3=False):
    try:
        pack(src, v3=v3)
    except A2OError as e:
        ok = (want_line is None or e.line == want_line) and frag in str(e)
        check(name, ok, "(line %s: %s)" % (e.line, e.reason))
        return
    check(name, False, "(accepted, expected reject)")

# v3 golden: same 12-byte structure as v2, version byte 03
check("v3-golden-exact",
      pack("[D]\nUp = K\n", v3=True) == bytes.fromhex("41320301014401014b025570"))
check("v3-version-byte", pack("[D]\nUp = K\n", v3=True)[2] == 3
      and pack("[D]\nUp = K\n")[2] == 2)

# K=3..8 paced sequences: exact bytes + round-trip; limits count DECODED keys
seq3 = pack("[D]\nSeq = A B C\n", v3=True)
check("v3-klen3-exact", seq3 == bytes.fromhex("413203010144010341424303536571"))
check("v3-klen3-roundtrip", unpack(seq3) == [(b"D", [([0x41, 0x42, 0x43], b"Seq")])])
check("v3-klen8-roundtrip", unpack(pack("[D]\nSeq = A B R A C A D A\n", v3=True))[0][1] ==
      [([0x41, 0x42, 0x52, 0x41, 0x43, 0x41, 0x44, 0x41], b"Seq")])
expect_reject("v3-9-decoded-keys", "[D]\nSeq = A B C D E F G H I\n", 2)

# display-only cells (explicitly empty RHS): K=0, no key bytes, focusable no-op
disp = pack("[D]\nRef =\n", v3=True)
check("v3-display-exact", disp == bytes.fromhex("413203010144010003526566"))
check("v3-display-roundtrip", unpack(disp) == [(b"D", [([], b"Ref")])])
check("v3-empty-literal-display", unpack(pack('[D]\nR = ""\n', v3=True))[0][1] ==
      [([], b"R")])

# v2 keeps rejecting v3-only features with a pointer to --v3 (never silent)
expect_reject_msg("v2-3keys-points-to-v3", "[D]\nUp = K K K\n", "--v3", 2)
expect_reject_msg("v2-empty-points-to-v3", "[D]\nUp =\n", "--v3", 2)
expect_reject_msg("v2-empty-literal-points-to-v3", '[D]\nR = ""\n', "--v3", 2)

# quoted literals: exact case/space/punctuation; named/caret rules never apply
# inside quotes
check("v3-literal-dios", unpack(pack('[D]\nHeal = "DIOS"\n', v3=True))[0][1] ==
      [([0x44, 0x49, 0x4F, 0x53], b"Heal")])
check("v3-literal-trailing-space",
      unpack(pack('[D]\nGo = "GOTO "\n', v3=True))[0][1] ==
      [([0x47, 0x4F, 0x54, 0x4F, 0x20], b"Go")])
check("v3-literal-inner-space",
      unpack(pack('[D]\nX = "A B"\n', v3=True))[0][1] ==
      [([0x41, 0x20, 0x42], b"X")])          # vs unquoted `A B` = two keys
check("v3-literal-mixed-named",
      unpack(pack('[D]\nList = "LIST" RETURN\n', v3=True))[0][1] ==
      [([0x4C, 0x49, 0x53, 0x54, 0x0D], b"List")])
check("v3-quoted-return-is-6-letters",
      unpack(pack('[D]\nR = "RETURN"\n', v3=True))[0][1] ==
      [([0x52, 0x45, 0x54, 0x55, 0x52, 0x4E], b"R")])
check("v3-caret-inside-literal-is-literal",
      unpack(pack('[D]\nC = "^C"\n', v3=True))[0][1] ==
      [([0x5E, 0x43], b"C")])                # '^' and 'C', not Ctrl+C 0x03

# escaping: \" and \ are defined inside and outside quotes; anything else errors
check("v3-quote-key-escape", unpack(pack('[D]\nQ = \\"\n', v3=True))[0][1] ==
      [([0x22], b"Q")])
check("v3-backslash-key-escape", unpack(pack('[D]\nB = \\\n', v3=True))[0][1] ==
      [([0x5C], b"B")])
check("v3-escapes-inside-literal", unpack(pack('[D]\nX = "a\\"b"\n', v3=True))[0][1] ==
      [([0x61, 0x22, 0x62], b"X")])
expect_reject_msg("v3-unknown-escape", '[D]\nX = "a\qb"\n', "unknown escape", 2, v3=True)
expect_reject_msg("v3-unterminated-literal", '[D]\nX = "abc\n', "unterminated", 2, v3=True)
expect_reject_msg("v3-literal-nonascii", '[D]\nX = "caf\u00e9"\n', "printable", 2, v3=True)
expect_reject_msg("v3-literal-raw-control", '[D]\nX = "a\x01b"\n', "printable", 2, v3=True)

# NUL: v3 legal at ANY position (K classifies); v2 keeps the positional rule
check("v3-nul-anywhere", unpack(pack("[D]\nN = A ^@\n", v3=True))[0][1] ==
      [([0x41, 0x00], b"N")])
check("v3-nul-first-key", unpack(pack("[D]\nN = ^@\n", v3=True))[0][1] ==
      [([0x00], b"N")])
check("v2-nul-first-key-unchanged", unpack(pack("[D]\nN = ^@\n"))[0][1] ==
      [([0x00], b"N")])
expect_reject("v2-nul-second-key", "[D]\nN = A ^@\n", 2)

# size limits: v3 uses the 2048-byte capacity; v2 keeps the 512-byte limit
big796 = "".join("[" + "P" * 16 + "]\n" +
                 "".join("L" * 16 + " = A B\n" for _ in range(9)) for _ in range(4))
check("v3-796-accepted", len(pack(big796, v3=True)) == 796)
expect_reject("v2-796-rejected", big796)     # 796 > 512 (v2 packed limit)
# largest legal v3 structure = 2020 bytes: 4 + 8 pages x (18 + 9 x 26)
max2020 = "".join("[" + "P" * 16 + "]\n" +
                  "".join("L" * 16 + " = A B C D E F G H\n" for _ in range(9))
                  for _ in range(8))
mm = pack(max2020, v3=True)
check("v3-max-2020", len(mm) == 2020 and len(unpack(mm)) == 8)

# shipped v2 fixtures stay valid and untouched by the v3 work (the Wizardry1
# .ini/.a2o pair carries PRE-EXISTING label drift - both files last changed
# together in d4abd00; the .a2o is the shipped artifact, do not re-pack)
root = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
ovl = os.path.join(root, "sd_root", "Assets", "apple2e", "common", "Overlays")
for fn in ("Dungeon.a2o", "Ultima1.a2o", "UltimaMulti.a2o", "Wizardry1.a2o"):
    try:
        with open(os.path.join(ovl, fn), "rb") as f:
            d = f.read()
        pg = unpack(d)
        check("shipped-" + fn, d[2] == 2 and len(pg) >= 1,
              "(ver=%d pages=%d)" % (d[2], len(pg)))
    except (OSError, A2OError) as e:
        check("shipped-" + fn, False, "(%s)" % e)

print("A2O PACK: %s (nfail=%d)" % ("ALL PASS" if nfail == 0 else "FAIL", nfail))
sys.exit(1 if nfail else 0)
