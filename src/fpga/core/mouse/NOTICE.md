# mouse/ - donor import from the MiSTer Apple II core

Byte-identical port of the MiSTer Apple II core's Apple Mouse II card
(341-0269-style: 6805 MCU (`jt6805`) + 6821 PIA + 2 ROMs, with the
signed pulse-backlog motion model). No modifications: the Pocket-side
integration (slot-5 IO/PIA decode, PD mux, IRQ merge, docked-USB/gamepad
input converter) lives in `apple2e` top-level files, so the donor files
stay diff-able against the upstream tree.

```
source: E:/MiSTer/Apple-II_FPGAdev/Apple-II_MiSTer/rtl/mouse/
donor at import (2026-12-05): Apple-II_MiSTer commit 5453fe1
  ("Apple Mouse II (341-0269) fixes: signed pulse backlog, motion-read
   ROM-fetch gating, scale support")
provenance: applemouse.v by Gyorgy Szombathelyi (GPL-family MiSTer core);
jt6805 6805 CPU by Jose Tejada (https://github.com/jotego/jtcores);
pia6821.v by John E. Kent
```

`jt6805/6805.vh` and `jt6805/6805_param.vh` are `include`d from the `.v`
files in the same directory (relative resolution) - they are copied but
NOT registered as Quartus sources, exactly as the MiSTer project does
(`files.qip:18-26` registers the eight `.v` files only). `jt6805/6805.uc`
is FUNCTIONAL, not metadata: the 6805's 4096x39 microcode ROM is loaded by
`$readmemb("6805.uc", ucode_rom)` inside `6805.vh` (167,936 bytes).
Resolution is CWD/source-dir-relative (the MiSTer project keeps it next to
the source, not at the project root - Quartus 17 resolves it from the
including file's directory). The CHIPS `6805.yaml` and `README.md` are not
copied.

## SHA-256 pin (verified 2026-12-05)

| File | SHA-256 | Status |
|------|---------|--------|
| `applemouse.v` | `05edbf93b78c574147f77374fef8770522a045ffe955c85315fecef554137561` | byte-identical |
| `applemouse_rom.v` | `08b7a07c2c0b6cbd27abf79e59bdc302ed8ebcb4804a8c4d0737ce9b915aff8a` | byte-identical |
| `applemouse_mcu_rom.v` | `9469ec16098feb59db7d4b04e4327f3a66d8c456964c76bbcd4a161c630aa5ac` | byte-identical |
| `pia6821.v` | `48edef5f265f587e330bdab1bd97c161ca666b8ea71b352c68cffd62738cf040` | byte-identical |
| `jt6805/jt6805.v` | `2957edd383a7dab2e71e80f908bb154cf554e526440939b5f09680e6f3082726` | byte-identical |
| `jt6805/jt6805_alu.v` | `dbe30f3774887cd67ee8f494facef421a49e615a065c11b9bd4156279bb94706` | byte-identical |
| `jt6805/jt6805_ctrl.v` | `06b5cd3435b0f7be9556c187102c041bb64828d4b0f5d99f7fca81931730d367` | byte-identical |
| `jt6805/jt6805_regs.v` | `ae93a04a8392b5be82649edd5f14bd361d8fc65af974f3d9c42d9633c12f35f6` | byte-identical |
| `jt6805/jtframe_6805mcu.v` | `08a1574f0fcd413ff69ccba98798d47fd749d4f621c2a88d4b6a611147f4af9a` | byte-identical |
| `jt6805/6805.uc` | `399451c3bb1df22bfa22c866f90bf8d1e43f5c83b090ed080c99c6ffcb9bfc47` | byte-identical |
| `jt6805/6805.vh` | `782a4b1a1d968f6c2275f23fcaebd25e735859cb45221876c1ebd216748af4b8` | byte-identical |
| `jt6805/6805_param.vh` | `2946735554f6ec30040329f35567f3c36791e917da7a232fef572a8b68d789d7` | byte-identical |

Re-verify:

```bash
sha256sum src/fpga/core/mouse/{applemouse.v,applemouse_rom.v,applemouse_mcu_rom.v,pia6821.v} \
  src/fpga/core/mouse/jt6805/{jt6805.v,jt6805_alu.v,jt6805_ctrl.v,jt6805_regs.v,jtframe_6805mcu.v,6805.vh,6805_param.vh,6805.uc}
```
