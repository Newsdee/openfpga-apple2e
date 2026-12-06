level_m2 BareBone - SD deploy package (delta only)
==================================================
Copy the CONTENTS of this folder onto the SD card root. This package
adds ONLY Newsdee.Apple2eBareBone; the shipping core folder on the card
is never touched -> both cores appear in the core list and can be
switched freely (per-core settings under /Settings/<Author.Core>/,
per-core Memories/savestates, shared platform disk assets).

Files
  Cores/Newsdee.Apple2eBareBone/   7 manifests + icon + bitstream.rbf_r
  Platforms/apple2e.json           content-identical to the card copy
                                   (verified 2026-12-06; EOL-only diff)
                                   -> overwriting it is a content no-op,
                                   and it makes this package sufficient
                                   for a fresh card too
  SHA256SUMS.txt                   SHA-256 of every staged file
  DEPLOY.md                        this file

After copying, verify (PowerShell, card mounted as <S:>):
  Get-FileHash -Algorithm SHA256 (dir <S:>\Cores\Newsdee.Apple2eBareBone\* -File).FullName
and compare against SHA256SUMS.txt. The critical one is
  bitstream.rbf_r = b18543c468d96798022b250f5914c6e1eb8a253497e09302d0ef24f68d2248c9
Rebuild rule: any new compile means re-run
  /c/msys64/ucrt64/bin/python.exe fast/level_m2/make_sd_root_fast.py
then re-copy and re-verify - a stale bitstream.rbf_r loads the OLD core
silently.

Assets note: the BareBone data.json declares slots 1 (woz) + 5
(dsk/do/po) only. Existing /Assets/system/apple2e/ disk images work
unchanged. The .a2k/.a2o asset folders on the card are ignored by this
core (no such slots) and stay untouched for the shipping core.
