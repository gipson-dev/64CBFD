# Actor dimensions and the list caller - 2026-12-20

Tools `81ffecf8` uses the production signature for `func_1507C3E0` without editing its forward declaration. The [previous experiment](3476-game-dimension-water-priority-20261220.md) qualified a pointer parameter as volatile. This version uses local output pointers and retains the experimental volatile scratch array. The first conditional now matches retail in position, primary opcode and target.

The complete IDO build matches 122 of 317 bound words. Of 49 retail branches, 45 align by position, primary opcode and target. Only retail indices 287, 290, 298 and 306 and candidate indices 291, 300 and 309 remain unmatched by that measure. The 160-byte frame and all 122 switch entries are preserved. A fresh control compile verified identical instruction bytes and relative relocations for all four neighboring functions.

The 28 words of `func_1507C370` in the production ELF match the original ROM. The guest test executes that caller with both bodies. Six signed list counts from -1 to 4 crossed with all 16 state pointer masks give 96 scenarios per body. Each run checks call order, all four argument registers at entry, output halfwords, adjacent sentinel bytes, skipped entries, stack restoration, ra, s0 and s1. This covers one of the direct callers, not the complete caller inventory.

Both checks from [Note 3472](3472-game-actor-dimension-retail-tables-20261220.md) passed, including the earlier direct and state cases. Native O0 and O2 checks each reproduced all 49,152 reference bytes and all four mutation controls detected differences. Next investigate the final scaling branch and pointer reloads. The 195 differing body words still include register allocation throughout the function. No production credit.
