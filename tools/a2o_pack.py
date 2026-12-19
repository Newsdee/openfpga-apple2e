#!/usr/bin/env python3
"""a2o_pack.py - pack .a2o command-overlay profiles for the Apple IIe Pocket core.

Format v2 (packed byte stream, file order, 512 bytes MAXIMUM, no padding):

    header   4 bytes : 41 32 02 pp        ("A2", version 2, pp = page count 1..8)
    page     1+N+1   : name length N (1..16), N printable ASCII bytes,
                       command count (1..9)
    command  1+K+1+L : key length K (1..8), K key bytes, label length L (1..16),
                       L printable ASCII bytes

Format v3 (2026-12-19, M3): identical record layout and the same "A2"
magic; the version byte is 03 and files may use the full 2048-byte storage
capacity (the v2 512-byte packed limit stays a v2 rule). K is 0..8 in the
format; this release's loader and reference model accept K=0..2 only:
  - K=0 marks a DISPLAY-ONLY reference cell: no key bytes follow, the cell
    is focusable, and Confirm does nothing (no key, release, command,
    repeat or panel change). Classification is by the explicit length -
    ASCII zero is never a display-only marker.
  - K=3..8 stay UNSUPPORTED until multi-key (paced) dispatch lands.
In v3 a NUL key byte is legal at ANY position (K counts the keys); the v2
positional "key2 == 0 means no second key" rule is unchanged for v2 files.
A v3 file larger than its last legal record is rejected as trailing junk:
2048 is capacity, not permission to append.

Printable = 0x20..0x7E. Keys additionally allow the 32 control codes
0x00-0x1F (IIe Ctrl codes; an IIe Ctrl+<key> produces exactly these bytes).
0x00 (NUL) is legal as the FIRST key only in v2 - key2 == 0 marks "no
second key"; in v3 K classifies (see above). Bit 7 is never set - the
Apple keyboard path supplies its own strobe.
The stream must end exactly at the file size.

The format DEFINES a sequence of 0..8 keys per command; THIS RELEASE
executes at most two: key_len=1 sends the key; key_len=2 sends the two keys
sequentially (key1, an imperceptible gap, then key2 held ~10 ms); v3
key_len=0 is a display-only cell (Confirm does nothing). The packer and the
RTL loader reject key_len=3..8 as UNSUPPORTED (they do not accept the
profile and silently send byte zero). key_len >8 is malformed (v2: also
key_len=0). A key byte of 0x0D is the literal Apple RETURN key; it is
never appended implicitly.

Author syntax (UTF-8/ASCII text):

    [Page name]          page header, 1..16 printable chars
    Label = k1 k2 ...    one command; the right-hand side is a whitespace-
                         separated key sequence. Each token is a single
                         printable character (case preserved) or a named key:
                         SPACE, RETURN, ESC. Up to TWO keys per command in
                         this release (a 2-key command is typed as a
                         sequential tap sequence); a sequence of 3..8 is
                         rejected as unsupported.
    # comment            whole-line comments and blank lines are ignored
    (a ';' is an ordinary key character; comments are whole-line '#' only)

Usage:
    python a2o_pack.py profile.ini [-o profile.a2o]
    python a2o_pack.py --unpack profile.a2o      (inspect/verify a packed file)

The authoring file is .ini (INI-style: [Page] headers, Label = key lines);
legacy .txt files with the same content still load.

Rejects rather than truncates; reports source line, reason and packed size.
No partial output is written on failure. Dependency-free (stdlib only).
"""
import argparse
import sys

MAGIC = b"A2"
VERSION = 2
VERSION_3 = 3
MAX_BYTES = 512          # v2 packed limit (a v2 rule, kept for compatibility)
CAPACITY_BYTES = 2048    # storage capacity of the .a2o slot (both versions)
MAX_PAGES = 8
MAX_CMDS = 9
MAX_NAME = 16
MAX_KEYSEQ = 8

NAMED_KEYS = {"SPACE": 0x20, "RETURN": 0x0D, "ESC": 0x1B}
KEY_NAMES = {0x20: "SPACE", 0x0D: "RETURN", 0x1B: "ESC"}


class A2OError(Exception):
    def __init__(self, line, reason):
        self.line = line          # 1-based source line, or None for packed-file errors
        self.reason = reason
        super().__init__(("line %d: " % line if line else "") + reason)


def _printable(b):
    return 0x20 <= b <= 0x7E


def _key_ok(b):
    # control codes 0x00-0x1F (IIe Ctrl codes) are legal keys; 0x00 is
    # rejected in the second-key position (it marks "no second key")
    return b <= 0x1F or _printable(b)


def _parse_keyseq(rhs, lineno):
    """Parse a whitespace-separated key sequence into a list of key bytes.

    Each token is a single printable character (case preserved) or a named
    key (SPACE/RETURN/ESC). Raises A2OError on an empty sequence, a sequence
    longer than MAX_KEYSEQ, or an illegal token.
    """
    tokens = rhs.split()
    if not tokens:
        raise A2OError(lineno, "no key after '='")
    if len(tokens) > MAX_KEYSEQ:
        raise A2OError(lineno, "key sequence longer than %d (%d given)"
                       % (MAX_KEYSEQ, len(tokens)))
    keys = []
    for tok in tokens:
        if tok.upper() in NAMED_KEYS:
            keys.append(NAMED_KEYS[tok.upper()])
        elif len(tok) == 2 and tok[0] == '^':
            # caret notation: ^C = Ctrl+C = 0x03; ^@ = NUL (first key only)
            c = tok[1].upper()
            if c == '@':
                keys.append(0)
            elif 'A' <= c <= 'Z':
                keys.append(ord(c) & 0x1F)
            else:
                raise A2OError(lineno, "key token '%s' must be ^A-^Z or ^@" % tok)
        elif len(tok) == 1:
            try:
                key = tok.encode("ascii")[0]
            except UnicodeEncodeError:
                raise A2OError(lineno, "key '%s' must be printable ASCII "
                               "or SPACE/RETURN/ESC" % tok)
            if key < 0x20:
                raise A2OError(lineno, "key is a raw control byte 0x%02X - "
                               "use caret notation (e.g. ^C for Ctrl+C)" % key)
            if not _key_ok(key):
                raise A2OError(lineno, "key '%s' is not a printable ASCII char "
                               "or SPACE/RETURN/ESC" % tok)
            keys.append(key)
        else:
            raise A2OError(lineno, "key token '%s' must be one printable char "
                           "or SPACE/RETURN/ESC" % tok)
    if len(keys) > 1 and keys[1] == 0:
        raise A2OError(lineno, "'@' as second key is illegal - 0x00 (NUL) "
                       "marks 'no second key'")
    return keys


def pack(text):
    """Pack author text -> bytes. Raises A2OError(line, reason) on any violation."""
    pages = []                    # list of (name_bytes, [(key_list, label_bytes), ...])
    cur = None
    for lineno, raw in enumerate(text.splitlines(), 1):
        line = raw.strip()
        if not line or line.startswith("#"):
            continue
        if line.startswith("["):
            if not line.endswith("]"):
                raise A2OError(lineno, "page header must be [Name]")
            name = line[1:-1].strip()
            try:
                nb = name.encode("ascii")
            except UnicodeEncodeError:
                raise A2OError(lineno, "page name must be printable ASCII")
            if not 1 <= len(nb) <= MAX_NAME or not all(_printable(b) for b in nb):
                raise A2OError(lineno, "page name must be 1..16 printable ASCII chars")
            if len(pages) >= MAX_PAGES:
                raise A2OError(lineno, "more than %d pages" % MAX_PAGES)
            cur = (nb, [])
            pages.append(cur)
            continue
        if "=" not in line:
            raise A2OError(lineno, "expected 'Label = key' or [Page]")
        if cur is None:
            raise A2OError(lineno, "command before any [Page] header")
        label, rhs = line.split("=", 1)
        label = label.strip()
        rhs = rhs.strip()
        try:
            lb = label.encode("ascii")
        except UnicodeEncodeError:
            raise A2OError(lineno, "label must be printable ASCII")
        if not 1 <= len(lb) <= MAX_NAME or not all(_printable(b) for b in lb):
            raise A2OError(lineno, "label must be 1..16 printable ASCII chars")
        if len(cur[1]) >= MAX_CMDS:
            raise A2OError(lineno, "more than %d commands on page '%s'"
                           % (MAX_CMDS, cur[0].decode()))
        keys = _parse_keyseq(rhs, lineno)
        if len(keys) > 2:
            raise A2OError(lineno, "up to two keys per command in this release "
                           "(%d given); the format reserves key_len 3..8" % len(keys))
        cur[1].append((keys, lb))

    if not pages:
        raise A2OError(None, "no pages defined")
    for name, cmds in pages:
        if not cmds:
            raise A2OError(None, "page '%s' has no commands" % name.decode())

    out = bytearray(MAGIC + bytes([VERSION, len(pages)]))
    for name, cmds in pages:
        out.append(len(name))
        out += name
        out.append(len(cmds))
        for keys, lb in cmds:
            out.append(len(keys))
            out += bytes(keys)
            out.append(len(lb))
            out += lb
    if len(out) > MAX_BYTES:
        raise A2OError(None, "packed size %d exceeds %d bytes" % (len(out), MAX_BYTES))
    return bytes(out)


def unpack(data):
    """Validate + decode a packed stream (reference model for the RTL validator).

    Returns [(name, [(key_list, label), ...]), ...]. Raises A2OError(None, reason).
    Bounds are checked BEFORE every read; the cursor must end exactly at len(data).
    Versions 2 and 3 are accepted. key_len>2 is rejected as unsupported
    (paced multi-key dispatch lands in M4); key_len=0 is malformed in v2 and
    the display-only marker in v3; key_len>8 is malformed. v2 keeps the
    512-byte packed limit and the positional key2-NUL rule; v3 uses the
    2048-byte capacity and allows NUL at any key position.
    """
    if not isinstance(data, (bytes, bytearray)):
        raise A2OError(None, "not a byte stream")
    n = len(data)
    if n > CAPACITY_BYTES:
        raise A2OError(None, "file size %d exceeds the %d-byte capacity"
                       % (n, CAPACITY_BYTES))
    c = 0

    def need(k, what):
        nonlocal c
        if c + k > n:
            raise A2OError(None, "truncated: need %d byte(s) for %s at offset %d"
                           % (k, what, c))

    def take(k, what):
        nonlocal c
        need(k, what)
        v = data[c:c + k]
        c += k
        return v

    hdr = take(4, "header")
    if hdr[0:2] != MAGIC:
        raise A2OError(None, "bad magic %r (want 'A2')" % bytes(hdr[0:2]))
    ver = hdr[2]
    if ver not in (VERSION, VERSION_3):
        raise A2OError(None, "unsupported version %d" % ver)
    if ver == VERSION and n > MAX_BYTES:
        raise A2OError(None, "v2 file size %d exceeds the %d-byte packed limit"
                       % (n, MAX_BYTES))
    npages = hdr[3]
    if not 1 <= npages <= MAX_PAGES:
        raise A2OError(None, "page count %d out of range 1..%d" % (npages, MAX_PAGES))
    pages = []
    for _ in range(npages):
        nl = take(1, "page name length")[0]
        if not 1 <= nl <= MAX_NAME:
            raise A2OError(None, "page name length %d out of range 1..16 at offset %d"
                           % (nl, c - 1))
        name = take(nl, "page name")
        if not all(_printable(b) for b in name):
            raise A2OError(None, "non-printable page name at offset %d" % (c - nl))
        nc = take(1, "command count")[0]
        if not 1 <= nc <= MAX_CMDS:
            raise A2OError(None, "command count %d out of range 1..9 at offset %d"
                           % (nc, c - 1))
        cmds = []
        for _ in range(nc):
            kl = take(1, "key length")[0]
            if (kl == 0 and ver != VERSION_3) or kl > MAX_KEYSEQ:
                raise A2OError(None, "malformed key length %d at offset %d"
                               % (kl, c - 1))
            if kl > 2:
                raise A2OError(None, "unsupported key length %d (key_len 3..8 "
                               "are reserved) at offset %d" % (kl, c - kl))
            keys = take(kl, "key sequence")
            for i, k in enumerate(keys):
                if not _key_ok(k):
                    raise A2OError(None, "illegal key 0x%02X at offset %d"
                                   % (k, c - 1))
                if ver == VERSION and i == 1 and k == 0:
                    raise A2OError(None, "key2 = 0x00 marks 'no second key'; "
                                   "NUL is illegal in the second-key position "
                                   "at offset %d" % (c - 1))
            ll = take(1, "label length")[0]
            if not 1 <= ll <= MAX_NAME:
                raise A2OError(None, "label length %d out of range 1..16 at offset %d"
                               % (ll, c - 1))
            lb = take(ll, "label")
            if not all(_printable(b) for b in lb):
                raise A2OError(None, "non-printable label at offset %d" % (c - ll))
            cmds.append((list(keys), bytes(lb)))
        pages.append((bytes(name), cmds))
    if c != n:
        raise A2OError(None, "trailing junk: %d byte(s) after last page" % (n - c))
    return pages


def main():
    ap = argparse.ArgumentParser(description="Pack/inspect .a2o command overlays")
    ap.add_argument("input")
    ap.add_argument("-o", "--output")
    ap.add_argument("--unpack", action="store_true", help="inspect a packed .a2o")
    args = ap.parse_args()
    try:
        if args.unpack:
            with open(args.input, "rb") as f:
                data = f.read()
            pages = unpack(data)
            print("%d bytes, %d page(s)" % (len(data), len(pages)))
            for name, cmds in pages:
                print("[%s]" % name.decode())
                for keys, lb in cmds:
                    kn = " ".join(KEY_NAMES.get(k, chr(k)) for k in keys)
                    print("  %s = %s" % (lb.decode(), kn))
            return 0
        with open(args.input, "r", encoding="utf-8") as f:
            text = f.read()
        data = pack(text)
        out = args.output
        if out is None:
            out = (args.input[:-4] if args.input.lower().endswith((".txt", ".ini"))
                   else args.input) + ".a2o"
        with open(out, "wb") as f:
            f.write(data)
        print("OK: %s -> %s (%d bytes)" % (args.input, out, len(data)))
        return 0
    except A2OError as e:
        print("REJECT: %s" % e, file=sys.stderr)
        return 1
    except OSError as e:
        print("ERROR: %s" % e, file=sys.stderr)
        return 2


if __name__ == "__main__":
    sys.exit(main())
