# 0.4.8 RC build — DSK/WOZ import

State 2026-11-29:
- Tree: worktree apple2e-pocket-dsk2, branch feature/dsk-woz-mainbase (base
  main f376437 = 0.4.7-final).
- core.json: 0.4.8 / 2026-11-29; CHANGELOG + RELEASE_NOTES_0.4.8.md written.
- DEVKEY_DIAG reverted to 1'b0 (shipping).
- HW result driving this release (owner 2026-11-29, on the instrumented
  bring-up build): native WOZ + raw DSK both load; .po pending.
- Bring-up bitstream (DEVKEY_DIAG=1, for reference):
  raw rbf sha256 b32beb58e4e1d9ff7c24d849727d971208cb989320001a405341ed0bc03c5d5a
  rbf_r  sha256 44bb08457e1ca82dbf870b6edb5151b84f174930786c5bc22d43afccd72f2fba
  (on K: since 2026-11-29 10:xx; 10/10 files verified; see
  builds/2026-11-29_dskserial_dbg/NOTE.md).
- PENDING: owner RC compile (DEVKEY_DIAG=0 tree) -> package rbf_r here ->
  stage 10 files to K: -> verify -> .po hardware test -> release 0.4.8.
