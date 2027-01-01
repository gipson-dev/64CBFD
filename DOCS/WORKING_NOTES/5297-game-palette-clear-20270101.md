# Palette byte-clear cursor scheduling

[initializePaletteStateRows](../../conker/src/game_2DDF0.c#L16)
(func_15000940) now emits 44 of 95 retail words directly, up from 42 in
[Note 5285](5285-game-palette-rows-20270101.md). Among 480 combinations
of pointer order and scheduling boundaries, the existing pointer order
with an IDO-only label before zeroByte recovered words 42 and 45.
Seven relocation positions changed. All 26 binding targets and the
40-byte frame are preserved.

The [palette verifier](../../scripts/verify-palette-state-rows.py) checks
the caller, 51 remaining rows, complete direct-word set and linked slot.
Symbolic comparison preserved all 130 ordered accesses and 16 branch
outcomes. Raw and retail execution agreed in 304 guest cases and 48
caller windows. Native SDK32 checks passed 2,168 cases and ten negative
controls per profile at -O0, -O2 and -O3 with strict aliasing and UBSan.
These tests cover the preset table domain. No visual test ran.

All 1,475 production objects, ELF, binary, map and progress matched 042d6b1de.
The 67,108,864-byte US ROM retained SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a.
