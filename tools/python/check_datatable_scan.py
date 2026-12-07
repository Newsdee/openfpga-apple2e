#!/usr/bin/env python3
# check_datatable_scan.py - guard against the datatable poller range regression
# (found 2026-11-30: data.json grew to five slots, the apf_stream_video_top.v
# poller still wrapped at entry 3, so the a2o slot (declaration index 4) was
# never polled and a2o_size_q stayed 0 on hardware while every sim - which
# drives a2o_size directly - passed).
#
# Checks (repo root = parent of this script's dir):
#   1. data.json data_slots count == poller scan count. The poller
#      samples entries 0..WRAP (inclusive: the wrap test happens AFTER
#      entry WRAP is sampled), so a wrap constant of N samples N+1
#      entries. Every declared slot must be sampled, and nothing beyond
#      the table should be read.
#   2. Every slot id latched by the RTL (hdv=2, a2k=3, a2o=4) exists in
#      data.json (a latched id with no slot can only fire on garbage).
#
# Usage (MSYS2 UCRT64 python; Windows python stubs are blocked on this host):
#   /c/msys64/ucrt64/bin/python.exe tools/python/check_datatable_scan.py
# Exit 0 = PASS, 1 = FAIL.

import json
import os
import re
import sys

ROOT = os.path.dirname(os.path.dirname(os.path.dirname(os.path.abspath(__file__))))
DATA_JSON = os.path.join(ROOT, "sd_root", "Cores", "Newsdee.Apple2e", "data.json")
TOP_V = os.path.join(ROOT, "src", "fpga", "core", "apple2e", "apf_stream_video_top.v")
# ids the poller latches into a *_size_q register (see the a2k_timer block)
LATCHED_IDS = {2: "hdv_size_q", 3: "a2k_size_q", 4: "a2o_size_q"}


def main():
    fails = []

    with open(DATA_JSON, "r", encoding="utf-8-sig") as f:
        slots = json.load(f)["data"]["data_slots"]

    n_decl = len(slots)
    print("data.json declares %d slot(s):" % n_decl)
    ids = set()
    for i, s in enumerate(slots):
        sid = s.get("id")
        ids.add(sid)
        ext = ",".join(s.get("extensions", []))
        print("  entry %d: id=%-2d %-20s ext=[%s] addr=%s" %
              (i, sid, s.get("name", "?"), ext, s.get("address", "-")))

    with open(TOP_V, "r", encoding="utf-8", errors="replace") as f:
        src = f.read()
    m = re.search(r"if\s*\(\s*a2k_k\s*==\s*3'd(\d+)\s*\)", src)
    if not m:
        print("FAIL: poller wrap constant 'if (a2k_k == 3\'dN)' not found in %s" % TOP_V)
        return 1
    n_scan = int(m.group(1)) + 1   # wrap constant N samples entries 0..N
    print("poller wraps at a2k_k == 3'd%d -> samples entries 0..%d (%d entries)" %
          (n_scan - 1, n_scan - 1, n_scan))

    if n_scan != n_decl:
        if n_scan < n_decl:
            missed = [s.get("id") for s in slots[n_scan:]]
            fails.append("poller samples only %d of %d entries; "
                         "slot id(s) %s are never polled and their size "
                         "latch(es) stay 0 on hardware" % (n_scan, n_decl, missed))
        else:
            fails.append("poller samples %d entries but data.json declares "
                         "%d; entries beyond the table are garbage reads" % (n_scan, n_decl))

    missing = {sid: reg for sid, reg in LATCHED_IDS.items() if sid not in ids}
    if missing:
        fails.append("RTL latches id(s) %s but data.json has no such slot" %
                     [k for k in missing])

    for sid, reg in sorted(LATCHED_IDS.items()):
        if sid in ids:
            print("  latch check: id %d -> %s (declared)" % (sid, reg))

    if fails:
        for f_ in fails:
            print("FAIL: " + f_)
        print("DATATABLE SCAN CHECK: FAIL")
        return 1
    print("DATATABLE SCAN CHECK: PASS (scan covers all %d declared slots)" % n_decl)
    return 0


if __name__ == "__main__":
    sys.exit(main())
