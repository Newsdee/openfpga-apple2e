#!/usr/bin/env python3
"""Python side of the a2o editor pack/unpack byte-parity gate (M6d).

Packs the JSON corpus read from stdin with a2o_pack.py and writes the
results (hex / error per case) as JSON on stdout. test_a2o_parity.js
compares these against the editor's JS port of the same packer, so the
browser editor can never drift from the Python reference that mirrors the
RTL loader's rules.

Driven by the node harness - run:  node tools/test_a2o_parity.js
(stdlib only; import path is relative to this file, like test_a2o_pack.py)
"""
import sys, json, os
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import a2o_pack
corpus = json.load(sys.stdin)
out = []
for it in corpus:
    try:
        b = a2o_pack.pack(it['text'], v3=(it['version'] == 3))
        out.append({'hex': bytes(b).hex().upper(), 'err': None})
    except Exception as e:
        out.append({'hex': None, 'err': type(e).__name__ + ': ' + str(e)})
json.dump(out, sys.stdout)