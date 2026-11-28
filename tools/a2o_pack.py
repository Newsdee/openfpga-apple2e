#!/usr/bin/env python3
"""a2o_pack.py - pack .a2o command-overlay profiles for the Apple IIe Pocket core.

Format v1 (packed byte stream, file order, 512 bytes MAXIMUM, no padding):

    header   4 bytes : 41 32 01 pp        ("A2", version 1, pp = page count 1..8)
    page     1+N+1   : name length N (1..16), N printable ASCII bytes,
                       command count (1..6)
    command  2+L     : literal 7-bit Apple key code, label length L (1..16),
                       L printable ASCII bytes

Printable = 0x20..0x7E. Keys additionally allow RETURN=0x0D and ESC=0x1B
(SPACE is the printable 0x20). Bit 7 is never set - the Apple keyboard path
supplies its own strobe. The stream must end exactly at the file size.

Author syntax (UTF-8/ASCII text):

    [Page name]          page header, 1..16 printable chars
    Label = key          one command; key is a single printable character
                         (case preserved) or a named key: SPACE, RETURN, ESC
    # comment            whole-line comments and blank lines are ignored

Usage:
    python a2o_pack.py profile.txt [-o profile.a2o]
    python a2o_pack.py --unpack profile.a2o      (inspect/verify a packed file)

Rejects rather than truncates; reports source line, reason and packed size.
No partial output is written on failure. Dependency-free (stdlib only).
"""
import argparse
import sys

MAGIC = b"A2"
VERSION = 1
MAX_BYTES = 512
MAX_PAGES = 8
MAX_CMDS = 6
MAX_NAME = 16

NAMED_KEYS = {"SPACE": 0x20, "RETURN": 0x0D, "ESC": 0x1B}


class A2OError(Exception):
    def __init__(self, line, reason):
        self.line = line          # 1-based source line, or None for packed-file errors
        self.reason = reason
        super().__init__(("line %d: " % line if line else "") + reason)


def _printable(b):
    return 0x20 <= b <= 0x7E


def _key_ok(b):
    return _printable(b) or b in (0x0D, 0x1B)


def pack(text):
    """Pack author text -> bytes. Raises A2OError(line, reason) on any violation."""
    pages = []                    # list of (name_bytes, [(key, label_bytes), ...])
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
        if rhs.upper() in NAMED_KEYS:
            key = NAMED_KEYS[rhs.upper()]
        elif len(rhs) == 1:
            try:
                key = rhs.encode("ascii")[0]
            except UnicodeEncodeError:
                raise A2OError(lineno, "key must be printable ASCII or SPACE/RETURN/ESC")
            if not _key_ok(key):
                raise A2OError(lineno, "key '%s' is not a printable ASCII char "
                               "or SPACE/RETURN/ESC" % rhs)
        else:
            raise A2OError(lineno, "key must be one character or SPACE/RETURN/ESC "
                           "(got '%s')" % rhs)
        cur[1].append((key, lb))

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
        for key, lb in cmds:
            out.append(key)
            out.append(len(lb))
            out += lb
    if len(out) > MAX_BYTES:
        raise A2OError(None, "packed size %d exceeds %d bytes" % (len(out), MAX_BYTES))
    return bytes(out)


def unpack(data):
    """Validate + decode a packed stream (reference model for the RTL validator).

    Returns [(name, [(key, label), ...]), ...]. Raises A2OError(None, reason).
    Bounds are checked BEFORE every read; the cursor must end exactly at len(data).
    """
    if not isinstance(data, (bytes, bytearray)):
        raise A2OError(None, "not a byte stream")
    n = len(data)
    if n > MAX_BYTES:
        raise A2OError(None, "file size %d exceeds %d bytes" % (n, MAX_BYTES))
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
    if hdr[2] != VERSION:
        raise A2OError(None, "unsupported version %d" % hdr[2])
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
            raise A2OError(None, "command count %d out of range 1..6 at offset %d"
                           % (nc, c - 1))
        cmds = []
        for _ in range(nc):
            key = take(1, "key")[0]
            if not _key_ok(key):
                raise A2OError(None, "illegal key 0x%02X at offset %d" % (key, c - 1))
            ll = take(1, "label length")[0]
            if not 1 <= ll <= MAX_NAME:
                raise A2OError(None, "label length %d out of range 1..16 at offset %d"
                               % (ll, c - 1))
            lb = take(ll, "label")
            if not all(_printable(b) for b in lb):
                raise A2OError(None, "non-printable label at offset %d" % (c - ll))
            cmds.append((key, bytes(lb)))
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
                for key, lb in cmds:
                    kn = {0x20: "SPACE", 0x0D: "RETURN", 0x1B: "ESC"}.get(
                        key, chr(key))
                    print("  %s = %s" % (lb.decode(), kn))
            return 0
        with open(args.input, "r", encoding="utf-8") as f:
            text = f.read()
        data = pack(text)
        out = args.output
        if out is None:
            out = (args.input[:-4] if args.input.lower().endswith(".txt")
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