# Init floating-point formatter setup - 2026-12-31

[formatInitFloatingPoint](../../conker/src/init_1420.c#L54)
(func_10001550) reads the input double before assigning the local
buffer pointer. IDO emits the retail load at 0x30 and address calculation
at 0x34. Both guard rows were removed. The remaining 73 are unchanged.
Direct matches rose from 221 to 223 of 296 words.

## Verification

- The [formatter verifier](../../scripts/verify-init-float-formatter.py)
  checked the call at 0x10002BF0, 216-byte frame, 14 relocation sites,
  guard rows, ELF and US function. Six neighboring functions were preserved.
- Raw IDO matched retail in 2,040 cases spanning 17 inputs, five format
  modes, six precisions and four flag combinations. Inputs included
  signed zero, infinities and NaN. Native -O0, -O2 and -O3 each passed
  the same 2,040 cases. No hardware test ran.
- All 1,475 production objects, ELF, map, binary and progress CSV matched
  their snapshots. All 5,919 converted functions matched without drift.
  The 67,108,864-byte US ROM reproduced SHA-1
  `4cbadd3c4e0729dec46af64ad018050eada4f47a`.
