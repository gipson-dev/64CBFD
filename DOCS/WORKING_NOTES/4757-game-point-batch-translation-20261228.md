# Game point batch - 2026-12-28

[transformPointBatch](../../conker/src/game_16EE20.c#L1786)
(func_15145DB4) now reads the three signed offsets through one pointer
and writes them through the matrix translation row. IDO emits the Y and Z
loads and transfers directly at +0x64, +0x68, +0x78 and +0x7C. The remaining
13 of 17 guards cover the saved-register cycle for count and destination
components. Both call relocations, the 60-word body length and the 152-byte
frame stayed fixed. The spray caller func_1518CD20 supplies 25 to 35 points
plus their center. No calling convention or assembly changed.

[Regression test](../../scripts/verify-point-batch.py) checks the raw guard
pairs, linked slot, caller and matrix kernel. With rotation fixed to identity,
114 cases exercise signed limits, counts from -1 through 36 and the untouched
output tail on MIPS with the retail kernel and on native C with a translation
stub at -O0, -O2 and -O3. Only this function changed among 84 compact symbols.
The native alias check verified 827 names. The existing IDO warning at line
1557 is outside this function.

Independent and production links reproduced the previous ELF.
All 1,475 object hashes, 20,292 symbols, map, binary, progress CSV and
full Make plan stayed identical. All 5,919 linked functions match with zero
drift. The assembly inventory retained 132 entries. The complete 67,108,864-byte
US ROM verified against SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a.
