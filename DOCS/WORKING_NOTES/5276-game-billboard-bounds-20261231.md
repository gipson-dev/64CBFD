# Billboard bounds scheduling - 2026-12-31

[buildPositionBillboards](../../conker/src/game/generated_1A89B0.c#L246)
(func_1517BBAC) reads the final record index after computing maxX,
then calculates minZ, minX and maxZ. The scan comparisons and traversal
remain unchanged. Direct matches rose from 409 to 413 of 1,286 words.

Tools commit 9703fcfb maps the two independent arithmetic operations,
three halfword stores and first-record initialization back to the previous
order. Three spill slots rotate only during the earlier lifetimes.
The later t0 saves at 0x64 remain untouched. The generator reproduced
both the 877 old and 873 new guard rows without using the ROM.
Changes to the payload or relocation map were rejected.

## Verification

- The [live verifier](../../scripts/verify-position-billboards.py)
  checked the 216-byte frame, 163 relocation sites, caller at
  0x1517DF04, guard rows and complete linked slot. All 13 neighboring
  functions matched their original compiler output.
- The bound raw routine passed 2,048 guest and 4,096 callback cases,
  covering all 20 call sites and four callbacks. Native -O0 and -O2
  matched 7,027,034 bytes each over 2,048 cases. No hardware or visual
  gameplay test ran.
- All 1,475 production objects, ELF, map, binary and progress CSV matched
  their snapshots. All 5,919 converted functions matched without drift.
  The 67,108,864-byte US ROM reproduced SHA-1
  `4cbadd3c4e0729dec46af64ad018050eada4f47a`.
