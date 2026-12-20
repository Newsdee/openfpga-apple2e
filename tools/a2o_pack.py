#!/usr/bin/env python3
"""a2o_pack.py - pack .a2o command-overlay profiles for the Apple IIe Pocket core.

Format v2 (packed byte stream, file order, 512 bytes MAXIMUM, no padding):

    header   4 bytes : 41 32 02 pp        ("A2", version 2, pp = page count 1..8)
    page     1+N+1   : name length N (1..16), N printable ASCII bytes,
                       command count (1..12)
    command  1+K+1+L : key length K (1..8), K key bytes, label length L (1..16),
                       L printable ASCII bytes

Format v3 (2026-12-19, M3): identical record layout and the same "A2"
magic; the version byte is 03 and files may use the full 2048-byte storage
capacity (the v2 512-byte packed limit stays a v2 rule). K is 0..8 in the
format; the RTL loader and this reference model accept v3 K=0..8 (M4a,
2026-12-19 - paced multi-key dispatch executes them in M4). The PACKER
emits v2 by default (byte-identical to the pre-v3 releases) and v3 with
--v3 (M4 tools milestone):
  - K=0 marks a DISPLAY-ONLY reference cell: no key bytes follow, the cell
    is focusable, and Confirm does nothing (no key, release, command,
    repeat or panel change). Classification is by the explicit length -
    ASCII zero is never a display-only marker.
  - K=3..8 are accepted in v3 (paced dispatch); v2 keeps rejecting them
    as UNSUPPORTED.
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

The format DEFINES a sequence of 0..8 keys per command; key_len=1 sends the
key; key_len=2 sends the two keys sequentially (key1, an imperceptible gap,
then key2 held ~10 ms); v3 key_len=0 is a display-only cell (Confirm does
nothing); v3 key_len=3..8 are paced press/release sequences (M4). The RTL
loader accepts v3 key_len 3..8 since M4a. The PACKER emits v2 by default
and v3 with --v3; under v2 a 3..8-key sequence or an empty right-hand side
is rejected with a pointer to --v3 (never silently truncated or zero-
filled). key_len >8 is malformed (v2: also key_len=0). A
key byte of 0x0D is the literal Apple RETURN key; it is
never appended implicitly.

Author syntax (UTF-8/ASCII text):

    [Page name]          page header, 1..16 printable chars
    Label = k1 k2 ...    one command; the right-hand side is a whitespace-
                         separated key sequence. Each token is a single
                         printable character (case preserved), a named key
                         (SPACE, RETURN, ESC), a caret code (^A-^Z, ^@), or
                         a QUOTED LITERAL "..." - a run of printable ASCII
                         typed as individual keys with spaces, case and
                         punctuation preserved ("GOTO " keeps its trailing
                         space; "RETURN" types six letters while the bare
                         RETURN token sends one 0x0D). \" and \\ are the
                         only escapes, inside or outside quotes (the quote /
                         backslash character keys); any other backslash
                         sequence is an error.
                         v2: up to TWO keys per command. v3 (--v3): 0..8 -
                         3..8 are paced dispatch sequences (M4) and an
                         explicitly EMPTY right-hand side ("Label =") is a
                         display-only reference cell. Limits count DECODED
                         key bytes, not source characters.
    # comment            whole-line comments and blank lines are ignored
    (a ';' is an ordinary key character; comments are whole-line '#' only)

Usage:
    python a2o_pack.py profile.ini [-o profile.a2o] [--v2|--v3]
    python a2o_pack.py --unpack profile.a2o      (inspect/verify a packed file)

    --v2 (default) emits format v2: 1..2 keys per command, the 512-byte
    packed limit, the positional key2-NUL rule. --v3 emits format v3:
    0..8 keys (0 = display-only), the 2048-byte capacity, NUL legal at any
    position. A v2 pack that needs a v3 feature is rejected with a pointer
    to --v3 - the output version is never switched silently.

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
MAX_CMDS = 12          # M5 (2026-12-20): 9 -> 12 (owner decision: v2+v3)
MAX_NAME = 16
MAX_KEYSEQ = 8

NAMED_KEYS = {"SPACE": 0x20, "RETURN": 0x0D, "ESC": 0x1B}
KEY_NAMES = {0x20: "SPACE", 0x0D: "RETURN", 0x1B: "ESC"}


def _keytok(b):
    """Author-text token for a key byte (mirror of a2o_editor.html keyTok)."""
    if b in KEY_NAMES:
        return KEY_NAMES[b]
    if b == 0x22:
        return '\\"'          # a bare " would start a quoted literal
    if b <= 0x1F:
        return '^' + ('@' if b == 0 else chr(b | 0x40))
    return chr(b)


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


def _tokenize_rhs(rhs, lineno):
    """Quote-aware RHS tokenizer (mirror of a2o_editor.html parseText).

    Returns a list of tokens; each is a plain string (named key / caret /
    single char / escape-resolved char) or a ('lit', bytes) quoted literal.
    Rules:
      - whitespace separates tokens (same predicate as str.split());
      - '"' starts a quoted literal running to the next unescaped '"';
        \" and \\ resolve inside it, any other backslash sequence is an
        unknown-escape error, and the content must be printable ASCII.
        An unterminated literal is an error - write \" for the quote
        character key;
      - \" and \\ outside quotes resolve to the quote / backslash char keys;
      - any other token runs to the next whitespace or '"'.
    """
    tokens = []
    i, n = 0, len(rhs)
    while i < n:
        c = rhs[i]
        if c.isspace():
            i += 1
            continue
        if c == '\\' and i + 1 < n and rhs[i + 1] in ('"', '\\'):
            tokens.append(rhs[i + 1])       # escape-resolved single char
            i += 2
            continue
        if c == '"':
            j = i + 1
            content = []
            closed = False
            while j < n:
                d = rhs[j]
                if d == '\\' and j + 1 < n:
                    if rhs[j + 1] in ('"', '\\'):
                        content.append(rhs[j + 1])
                        j += 2
                        continue
                    raise A2OError(lineno, "unknown escape \\%s inside a quoted "
                                   "literal - only \\\" and \\\\ are defined"
                                   % rhs[j + 1])
                if d == '"':
                    closed = True
                    j += 1
                    break
                content.append(d)
                j += 1
            if not closed:
                raise A2OError(lineno, 'unterminated quoted literal - close it '
                               'with a " (write \\" for the quote character key)')
            lb = bytes(ord(ch) for ch in content)
            for b in lb:
                if not _printable(b):
                    raise A2OError(lineno, "quoted literal must be printable "
                                   "ASCII (0x20-0x7E), got 0x%02X" % b)
            tokens.append(('lit', lb))
            i = j
            continue
        j = i
        while j < n and not rhs[j].isspace() and rhs[j] != '"':
            j += 1
        tokens.append(rhs[i:j])
        i = j
    return tokens


def _parse_keyseq(rhs, lineno, v3=False):
    """Parse a whitespace-separated key sequence into a list of key bytes.

    Tokens are single printable characters (case preserved), named keys
    (SPACE/RETURN/ESC), caret codes, or quoted literals (each literal
    contributes its decoded bytes; named/caret rules never apply inside
    quotes). Raises A2OError on an illegal token, a decoded sequence longer
    than MAX_KEYSEQ, or - in v2 - an empty sequence, more than two keys, or
    NUL in the second-key position. In v3 an empty sequence is legal (the
    K=0 display-only cell) and NUL is allowed at any position.
    """
    tokens = _tokenize_rhs(rhs, lineno)
    keys = []
    for tok in tokens:
        if isinstance(tok, tuple):          # ('lit', bytes): quoted literal
            keys.extend(tok[1])
            continue
        if tok.upper() in NAMED_KEYS:
            keys.append(NAMED_KEYS[tok.upper()])
        elif len(tok) == 2 and tok[0] == '^':
            # caret notation: ^C = Ctrl+C = 0x03; ^@ = NUL (v2: first key only)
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
    # limits count DECODED key bytes, not source characters (one quoted
    # literal can carry up to 8 of them)
    if len(keys) > MAX_KEYSEQ:
        raise A2OError(lineno, "key sequence longer than %d (%d decoded keys "
                       "given)" % (MAX_KEYSEQ, len(keys)))
    if not keys:
        if v3:
            return []                       # explicit empty RHS = display-only
        raise A2OError(lineno, "no key after '=' - format v2 requires 1..2 "
                       "keys; an explicitly empty RHS is a v3 display-only "
                       "cell (re-run with --v3)")
    if not v3:
        if len(keys) > 2:
            raise A2OError(lineno, "up to two keys per command in v2 (%d "
                           "given); format v3 allows 3..8 paced sequences "
                           "(re-run with --v3)" % len(keys))
        if len(keys) > 1 and keys[1] == 0:
            raise A2OError(lineno, "'@' as second key is illegal - 0x00 (NUL) "
                           "marks 'no second key'")
    return keys


def pack(text, v3=False):
    """Pack author text -> bytes. Raises A2OError(line, reason) on any violation.

    v3=True emits format v3 (version byte 03, K=0..8 including the
    display-only cell, 2048-byte capacity, NUL legal at any position).
    Default v2 output is byte-identical to the pre-v3 packer.
    """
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
        keys = _parse_keyseq(rhs, lineno, v3)
        cur[1].append((keys, lb))

    if not pages:
        raise A2OError(None, "no pages defined")
    for name, cmds in pages:
        if not cmds:
            raise A2OError(None, "page '%s' has no commands" % name.decode())

    out = bytearray(MAGIC + bytes([VERSION_3 if v3 else VERSION, len(pages)]))
    for name, cmds in pages:
        out.append(len(name))
        out += name
        out.append(len(cmds))
        for keys, lb in cmds:
            out.append(len(keys))
            out += bytes(keys)
            out.append(len(lb))
            out += lb
    limit = CAPACITY_BYTES if v3 else MAX_BYTES
    if len(out) > limit:
        raise A2OError(None, "packed size %d exceeds %d bytes%s"
                       % (len(out), limit,
                          "" if v3 else " (v2 limit; v3 capacity is %d - "
                          "re-run with --v3 if the profile needs it)"
                          % CAPACITY_BYTES))
    return bytes(out)


def unpack(data):
    """Validate + decode a packed stream (reference model for the RTL validator).

    Returns [(name, [(key_list, label), ...]), ...]. Raises A2OError(None, reason).
    Bounds are checked BEFORE every read; the cursor must end exactly at len(data).
    Versions 2 and 3 are accepted. key_len>2 is rejected in v2 only (v3
    accepts 3..8 since M4a; the paced dispatcher executes them); key_len=0 is
    malformed in v2 and the display-only marker in v3; key_len>8 is
    malformed. v2 keeps the 512-byte packed limit and the positional
    key2-NUL rule; v3 uses the 2048-byte capacity and allows NUL at any key
    position.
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
            raise A2OError(None, "command count %d out of range 1..%d at offset %d"
                           % (nc, MAX_CMDS, c - 1))
        cmds = []
        for _ in range(nc):
            kl = take(1, "key length")[0]
            if (kl == 0 and ver != VERSION_3) or kl > MAX_KEYSEQ:
                raise A2OError(None, "malformed key length %d at offset %d"
                               % (kl, c - 1))
            if kl > 2 and ver != VERSION_3:
                raise A2OError(None, "unsupported key length %d (key_len 3..8 "
                               "are reserved in v2) at offset %d" % (kl, c - kl))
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
    ver = ap.add_mutually_exclusive_group()
    ver.add_argument("--v2", action="store_true",
                     help="pack format v2 (default): 1..2 keys, 512-byte limit")
    ver.add_argument("--v3", action="store_true",
                     help="pack format v3: 0..8 keys (0 = display-only), "
                          "2048-byte capacity")
    args = ap.parse_args()
    try:
        if args.unpack:
            with open(args.input, "rb") as f:
                data = f.read()
            pages = unpack(data)
            print("%d bytes, v%d, %d page(s)" % (len(data), data[2], len(pages)))
            for name, cmds in pages:
                print("[%s]" % name.decode())
                for keys, lb in cmds:
                    kn = (" ".join(_keytok(k) for k in keys) if keys
                          else "(display-only)")
                    print("  %s = %s" % (lb.decode(), kn))
            return 0
        with open(args.input, "r", encoding="utf-8") as f:
            text = f.read()
        v3 = bool(args.v3)
        data = pack(text, v3=v3)
        out = args.output
        if out is None:
            out = (args.input[:-4] if args.input.lower().endswith((".txt", ".ini"))
                   else args.input) + ".a2o"
        with open(out, "wb") as f:
            f.write(data)
        print("OK: %s -> %s (v%d, %d bytes)"
              % (args.input, out, VERSION_3 if v3 else VERSION, len(data)))
        return 0
    except A2OError as e:
        print("REJECT: %s" % e, file=sys.stderr)
        return 1
    except OSError as e:
        print("ERROR: %s" % e, file=sys.stderr)
        return 2


if __name__ == "__main__":
    sys.exit(main())
