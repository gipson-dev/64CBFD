# Game palette state rows

[initializePaletteStateRows](../../conker/src/game_2DDF0.c#L16) (func_15000940) emits 30 of 95 words directly, up from 22 in [Note 2252](2252-game-palette-state-initializer-guarded-match-20261110.md).

Reordering the independent preset and destination pointer assignments lets IDO match words 15, 16, 67 through 69, 80, 81 and 84. No new guard sites were introduced. The remaining 65 guards account for the changed register choices and relocation positions. All 26 bindings are preserved as a multiset. The 40-byte frame and the unused argument are unchanged.

The [regression](../../scripts/verify-palette-state-rows.py) recompiles the Make recipe, compares the ordered symbolic traces of all 130 memory operations and 16 branch decisions, checks each guard and relocation, and verifies the linked slot and caller instruction pair against retail. Both traces visit all 95 words. Guest checks covered 304 fixtures and 48 original caller windows in func_150006E0. The native 32-bit harness passed 2,168 cases per profile under -O0, -O2 and -O3 with UBSan and strict aliasing, including ten negative controls.

A separate func_1513F114 candidate removed two guards but wrote the third vertex flag before Y and Z. It failed the ordered-store proof and stays out of production.

The private object and linked ELF matched the baseline. Production Make preserved all 1,475 object hashes, the ELF, map, linked binary and progress CSV. The US ROM matched all 67,108,864 bytes with SHA-1 `4cbadd3c4e0729dec46af64ad018050eada4f47a`. Assembly retention, alias and Debugger float checks passed. The host port uses the same retail entry and needs no ABI change. Gameplay was not tested.
