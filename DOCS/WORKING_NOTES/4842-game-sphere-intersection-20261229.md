# Game sphere intersection

[intersectRaySphere](../../conker/src/game_16EE20.c#L1501) (func_151452C4) now matches all 126 words and its dot-product relocation directly. This resolves the remaining multiply at +0x78 in [Note 4646](4646-game-sphere-intersection-20261228.md). IDO emits 0x46080282 when the partial projection uses the named X and Y fields and the separate Z accumulation uses the array view of the same snapshot. Using only named fields changed register allocation. The 112-byte frame and snapshots that protect overlapping outputs are preserved.

## Verification

Run `python3 -B scripts/verify-sphere-intersection.py` under WSL after building US. The test requires an empty guard list and identical raw and fitted bytes and relocations. It checks the linked function, wrapper and dot product against retail.

The guest tests passed 3,724 cases and 1,404 connected wrapper comparisons. The 32-bit native tests passed 6,318 finite cases per profile at O0, O2 and O3 and rejected three mutations. These tests cover aliases and tangent cases. They do not establish hardware NaN behavior or gameplay.

The math pool check and all five companion builds passed. The 89-function object and independent ELF matched the baseline. Production preserved all 1,475 object hashes, ELF, map, binary and progress. All 5,919 converted functions match without drift. Assembly retention, native names and the Debugger float regression passed. The US ROM matched all 67,108,864 bytes with SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a. Existing duplicate Make recipes and the pointer assignment warning involving func_15144B34 remain.
