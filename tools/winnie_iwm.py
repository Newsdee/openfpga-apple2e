#!/usr/bin/env python3
"""
winnie_iwm.py - idealized IWM golden for the Pocket WOZ engine.

Reconstructed 2026-12-04 (the original was lost to an AV wipe of untracked
files). Re-derives everything from the RTL (source of truth):

  - WOZ2 parse (INFO + TMAP + TRKS), big-endian fields.
  - GCR sector decode, ADAPTIVE: find prologs, decode consecutive clean GCR
    nibbles, try 5&3 and 6&2 byte re-encodings + Apple CRC-13 to identify
    the real sector structure (do NOT assume the format).
  - Per-track per-cell IWM byte stream: the exact disk_ii_woz.sv IWM model
    (sr shift-in of the cell's flux bit at every cell boundary; QA hold on
    sr[7]; one-cell-later restart sr={6'b0,1,bit}; 8-clock stall = no-op at
    cell granularity). This is the byte stream a continuously-reading CPU
    sees.

Outputs (under verilog/tb/golden/):
  winnie_golden_t%02d.hex   per-cell byte stream, 16 bytes/line, "%02x "
  winnie_golden_summary.txt prologs, sectors, CRC results per track.

Usage:  python3 winnie_iwm.py <file.woz> [outdir]
"""
import os
import struct
import sys

# ---------------------------------------------------------------- WOZ parse

def chunks(data):
    pos = 12   # header is 12 bytes: "WOZ2" + 0xFF 0x0A 0x0D 0x0A + 4 reserved
    out = {}
    while pos + 8 <= len(data):
        name = data[pos:pos+4].decode('latin1')
        # WOZ2 multi-byte fields are LITTLE-endian (matches our controller's
        # chunk_size_acc accumulation: woz_floppy_controller.sv:1444).
        (size,) = struct.unpack_from('<I', data, pos+4)
        body = data[pos+8:pos+8+size]
        if len(body) < size:
            break
        out[name] = body
        pos += 8 + size
    return out

def parse(path):
    data = open(path, 'rb').read()
    assert data[:4] == b'WOZ2', 'not WOZ2'
    ch = chunks(data)
    info = ch['INFO']
    # layout (verified against Applesauce v1.36.1 output, 2026-12-04):
    # +0 u8 ?, +1 u8 type, +2 u8 wp, +3 u8 synced, +4 u8 cleaned,
    # +5..36 creator[32], +37 u8 ?, +38 u8 bootFormat, +39 u8 timing,
    # +40..60 misc (u16 fields incl. track-ish counters)
    dinfo = dict(
        type=info[1], wp=info[2], synced=info[3], cleaned=info[4],
        bootformat=info[38], timing=info[39],
    )
    tracks = []
    off = 0
    while off + 6 <= len(ch['TRKS']):
        bitcount, tflags, ttiming = struct.unpack_from('<Ibb', ch['TRKS'], off)
        nbytes = (bitcount + 7) // 8
        bits = []
        for b in ch['TRKS'][off+6:off+6+nbytes]:
            for k in range(7, -1, -1):   # MSB first (Applesauce bit order)
                bits.append((b >> k) & 1)
        assert len(bits) == bitcount
        tracks.append(dict(bitcount=bitcount, bits=bits, timing=ttiming))
        off += 6 + nbytes
    return dinfo, tracks

# ---------------------------------------------------------------- GCR decode

def nib_bits(n):
    b = []
    for g in range(8):
        b.append((n >> (7 - g)) & 1)
        b += [0, 0, 0, 0]
    return b

def find_prologs(bits, nbits, pattern_bits):
    p = bytes(pattern_bits)
    blob = bytes(bits[:nbits])
    hits = []
    start = 0
    while True:
        j = blob.find(p, start)
        if j < 0:
            break
        hits.append(j)
        start = j + 1
    return hits

def decode_run(bits, nbits, base):
    """Decode consecutive clean GCR nibbles from `base`. A nibble is 40
    cells: 8 groups of 5 cells, each group a pulse (or not) at the first
    cell + four zero cells. Stops at the first invalid group."""
    nibs = []
    i = base
    while i + 40 <= nbits:
        ok = True
        val = 0
        for g in range(8):
            cell = i + g * 5
            val = (val << 1) | bits[cell]
            for z in range(1, 5):
                if bits[cell + z]:
                    ok = False
                    break
            if not ok:
                break
        if not ok:
            break
        nibs.append(val)
        i += 40
    return nibs

def crc13(data_bytes):
    crc = 0
    for b in data_bytes:
        crc ^= b << 5
        for _ in range(8):
            crc = ((crc << 1) ^ 0x2C5) if (crc & 0x1000) else (crc << 1)
            crc &= 0x1FFF
    return crc

def bytes_from_nibs53(nibs):
    out = bytearray()
    for k in range(0, len(nibs) - 1, 2):
        out.append(((nibs[k] >> 1) << 3) | (nibs[k+1] & 7))
    return bytes(out)

def bytes_from_nibs62(nibs):
    out = bytearray()
    for k in range(0, len(nibs) - 1, 2):
        out.append((nibs[k] >> 2) | ((nibs[k+1] & 3) << 6))
    return bytes(out)

def crc_ok_13(data, crc_nibs):
    """CRC-13 split across two final nibbles: hi nibble holds bits 12..8 in
    its 5 data bits (5&3: >>1) or 6 data bits (6&2: >>2); lo holds 8..0."""
    calc = crc13(data) & 0x1FFF
    for enc in ('53', '62'):
        if enc == '53':
            hi, lo = crc_nibs[0] >> 1, crc_nibs[1] & 7
        else:
            hi, lo = crc_nibs[0] >> 2, crc_nibs[1] & 3
        stored = ((hi & 0x1F) << 8) | (lo & 0xFF)
        if calc == stored:
            return enc
    return None

def decode_track_sectors(bits, nbits):
    """Find D5 AA 96 prologs; for each, decode the run and test sector
    structure. Returns (prolog_count, sectors) where sectors is a list of
    dicts."""
    prolog = nib_bits(0xD5) + nib_bits(0xAA) + nib_bits(0x96)
    pro = find_prologs(bits, nbits, prolog)
    sectors = []
    for p in pro:
        nibs = decode_run(bits, nbits, base=p)
        if len(nibs) < 5:
            continue
        if nibs[0] != 0xD5 or nibs[1] != 0xAA or nibs[2] != 0x96:
            continue
        # try: addr nibble, then data, then 2 CRC nibbles
        best = None
        for enc in ('53', '62'):
            body = nibs[3:-2]
            if len(body) < 2 or len(body) % 2:
                continue
            data = bytes_from_nibs53(body) if enc == '53' else bytes_from_nibs62(body)
            ok = crc_ok_13(data, nibs[-2:])
            if ok:
                best = dict(addr=nibs[3], nbytes=len(data), enc=enc,
                            data=data, crc='ok')
                break
        if best:
            sectors.append(best)
    return len(pro), sectors

# ---------------------------------------------------------------- IWM model

def iwm_stream(bits, n_cells, nbits):
    """Exact disk_ii_woz.sv read-mode IWM, per-cell byte stream.

    bit i (0/1) = flux pulse in cell i. At each cell boundary:
      sr[7]==0:  sr = {sr[6:0], bit}
      sr[7]==1:  hold until a pulse cell arms, then restart one cell later:
                 sr = 0x40 | bit
    """
    n = nbits
    sr = 0
    armed = False
    out = []
    for i in range(n_cells):
        bit = bits[i % n]
        if sr & 0x80:
            if not armed:
                armed = bool(bit)
                out.append(sr)      # QA hold
            else:
                sr = 0x40 | bit     # restart
                armed = False
                out.append(sr)
        else:
            sr = ((sr << 1) | bit) & 0xFF
            armed = False
            out.append(sr)
    return out

# ---------------------------------------------------------------- main

def main():
    path = sys.argv[1]
    outdir = sys.argv[2] if len(sys.argv) > 2 else 'verilog/tb/golden'
    dinfo, tracks = parse(path)
    print('WOZ: %d tracks | type=%d wp=%d synced=%d cleaned=%d bootformat=%d timing=%d'
          % (len(tracks), dinfo['type'], dinfo['wp'], dinfo['synced'],
             dinfo['cleaned'], dinfo['bootformat'], dinfo['timing']))

    os.makedirs(outdir, exist_ok=True)
    summary = []
    tot_secs = tot_crc = 0
    for t, tr in enumerate(tracks):
        bits, n = tr['bits'], tr['bitcount']
        np, secs = decode_track_sectors(bits, n)
        for s in secs:
            if s['crc'] == 'ok':
                tot_crc += 1
        tot_secs += len(secs)
        # --- IWM golden byte stream (2 revolutions for alignment margin) ---
        stream = iwm_stream(bits, 2 * n, n)
        with open('%s/winnie_golden_t%02d.hex' % (outdir, t), 'w') as f:
            for i in range(0, len(stream), 16):
                f.write(''.join('%02x ' % b for b in stream[i:i+16]) + '\n')
        summary.append((t, n, np, len(secs)))
        addr0 = secs[0]['addr'] if secs else None
        sz0 = secs[0]['nbytes'] if secs else None
        enc0 = secs[0]['enc'] if secs else None
        print('T%02d: bits=%6d prologs=%2d sectors=%2d addr0=%02X sz0=%d enc=%s'
              % (t, n, np, len(secs), addr0 or 0, sz0 or 0, enc0 or '-'))

    with open('%s/winnie_golden_summary.txt' % outdir, 'w') as f:
        f.write('tracks=%d sectors=%d crc_ok=%d\n' % (len(summary), tot_secs, tot_crc))
        for s in summary:
            f.write('T%02d bits=%d prologs=%d sectors=%d\n' % s)
    print('ALL: %d tracks, %d sectors, %d CRC-ok' % (len(summary), tot_secs, tot_crc))
    bad = [s for s in summary if s[3] == 0]
    if bad:
        print('WARN tracks with no sectors:', [s[0] for s in bad])

if __name__ == '__main__':
    main()
