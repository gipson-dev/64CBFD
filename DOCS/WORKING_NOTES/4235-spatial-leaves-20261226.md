# Spatial leaf collection

Game `collectNearbySpatialLeaves` (`func_1510F720`) now emits all 56 words and two relocations directly from C. This removes all 21 register guards from [Note 1879](1879-relative-spatial-query-match-20261030.md).

A local spatial node layout names the unsigned extent, signed coordinates and signed relative links. Reading the extent through the typed node resolves the last reversed addition. The shared absolute-value macro preserves unsigned wrapping at the signed minimum. The query tests X before reading Z and reads the next offset after emitting a leaf because the output can overlap a record.

## Verification

- `python3 -B scripts/verify-spatial-leaves.py` compares both compiler and padded output against the 224 retail bytes at ROM 0x13CBD0. The guest model uses retail register roles in all three streams. It covered all 53 reachable words across 8,400 cases. The remaining three words are unreachable in retail.
- Additional checks passed for 2,430 guest aliases, 144 access prefixes including 56 delay-slot cuts, and 108 rebased cases across three GNU link layouts. The seven-word caller window in `func_1518652C` exercised both branch exits across 1,296 cases. This covers the call site only.
- Native 32-bit tests passed 4,200 cases each at -O0, -O2 and -O3 with undefined behavior checks. Six deliberately incorrect implementations were rejected.
- The focused production build preserved all 1,475 object hashes, the ELF, map, binary and progress rows. All 5,919 linked C functions match and 132 assembly slots remain. The independent 67,108,864-byte US ROM matched SHA-1 `4cbadd3c4e0729dec46af64ad018050eada4f47a`.

Game reaches 3,984 of 5,246 direct matches (75.94%). Overall, 4,586 of 5,919 match directly (77.48%). The remaining 1,333 guarded functions use 93,444 rows.
