# Trace impact stack allocation - 2027-01-02

[resolveTraceImpact](../../conker/src/game/generated_AEB40.c#L348)
(func_15081E78) compares the u8 hit kind with 1U, consistent with the
2U and 3U cases. The promotion preserves equality for all 256 values.
This follows [Note 5468](5468-game-init-comparison-screen-20270102.md).

Only four raw instructions changed. Two stores at 0x2AC and 0x2C8
and their reloads at 0x610 and 0x62C now use retail stack offsets
0x30 and 0x2C. All four ledger rows were deleted. The 466-word body
retains its 944-byte frame and all 36 relocation sites. The remaining
33 rows include branch adjustments, a load delay and jump table bindings.
All 29 other primary functions and the fitted object stayed identical.

The [original replay](3883-game-trace-impact-20261223.md) passed 2,400
cases each for retail, freshly relocated raw and fitted MIPS across five
call sites and 18 controlled helpers. The raw jump table came from offset
0x124 in the current object's .rodata. The [native test](../../scripts/verify-trace-impact.py)
uses current helper declarations and passed 4,864 cases at both O0 and O2,
rejecting both health and damage mutations at each level. These tests
do not verify live impact visuals.

The private link reproduced the ELF and binary. Targeted production Make
preserved all 1,475 object hashes, ELF, map, binary and progress CSV.
All 5,919 converted functions matched. The 67,108,864-byte US ROM retained
SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a.
