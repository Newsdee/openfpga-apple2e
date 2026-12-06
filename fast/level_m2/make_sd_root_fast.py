#!/usr/bin/env python3
# make_sd_root_fast.py - build the deployable delta folder sd_root_fast/
# at the repo root (idempotent: rebuilds from the worktree state on every
# run).
#
# Contents: ONLY the BareBone core folder (never the shipping
# Newsdee.Apple2e dir - the delta cannot clobber the working core on the
# card) + Platforms/apple2e.json. The platform file was verified
# content-identical to the main tree's copy (EOL-only diff: LF there,
# CRLF here), so overlaying it is a content no-op and also makes the
# package complete for a fresh card.
#
# SHA256SUMS.txt (CRLF) records every staged file for post-copy
# verification: rebuild -> re-run this script -> re-copy -> re-hash.
import json, hashlib, os, shutil, sys

# script lives in fast/level_m2/ -> repo root is two levels up
root_here = os.path.dirname(os.path.dirname(os.path.dirname(os.path.abspath(__file__))))
bone = os.path.join(root_here, 'sd_root', 'Cores', 'Newsdee.Apple2eBareBone')
out  = os.path.join(root_here, 'sd_root_fast')
dst  = os.path.join(out, 'Cores', 'Newsdee.Apple2eBareBone')

def sha(p):
    return hashlib.sha256(open(p, 'rb').read()).hexdigest()

shutil.rmtree(out, ignore_errors=True)
os.makedirs(dst, exist_ok=True)

artifact = sha(os.path.join(root_here, 'output', 'bitstream_level_m2.rbf_r'))
rows = []
for f in sorted(os.listdir(bone)):
    shutil.copyfile(os.path.join(bone, f), os.path.join(dst, f))
    h = sha(os.path.join(dst, f))
    if f == 'bitstream.rbf_r' and h != artifact:
        sys.exit('FATAL: staged bitstream differs from the build artifact')
    rows.append(f'{h}  Cores/Newsdee.Apple2eBareBone/{f}')

pf_src = os.path.join(root_here, 'sd_root', 'Platforms', 'apple2e.json')
os.makedirs(os.path.join(out, 'Platforms'), exist_ok=True)
shutil.copyfile(pf_src, os.path.join(out, 'Platforms', 'apple2e.json'))
rows.append(f'{sha(os.path.join(out, "Platforms", "apple2e.json"))}  Platforms/apple2e.json')

# keep the deploy instructions across rebuilds (rmtree wipes them)
dep_tpl = os.path.join(os.path.dirname(os.path.abspath(__file__)), 'DEPLOY_sd_root_fast.md')
if os.path.exists(dep_tpl):
    shutil.copyfile(dep_tpl, os.path.join(out, 'DEPLOY.md'))

with open(os.path.join(out, 'SHA256SUMS.txt'), 'wb') as fh:
    fh.write(('\r\n'.join(rows) + '\r\n').encode('ascii'))

# self-checks: every JSON parses from the staging location; the bitstream
# filename declared in core.json is actually present.
for dp, _, fs in os.walk(out):
    for f in fs:
        if f.endswith('.json'):
            json.load(open(os.path.join(dp, f)))
core = json.load(open(os.path.join(dst, 'core.json')))
fn = core['core']['cores'][0]['filename']
assert os.path.exists(os.path.join(dst, fn)), fn
print('sd_root_fast READY')
print('\n'.join(rows))
