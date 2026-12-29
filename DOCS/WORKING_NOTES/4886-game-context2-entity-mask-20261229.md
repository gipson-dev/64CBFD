# Game context-2 entity flag scheduling

[findLowestContext2EntityTriangle](../../conker/src/game/generated_71820.c#L669) (func_15045880) drops from 39 guards to five. [findHighestContext2EntityTriangle](../../conker/src/game/generated_71820.c#L732) (func_15045AE4) drops from 41 to five. Each emits 148 of 153 words directly. Together with the [state-3 pair](4885-game-entity-height-direct-20261229.md), 586 of 596 words match directly.

The state-2 queries use the published 32-bit N64 entity address for metadata. After writing the flags they reload the candidate index and entity table base, then conditionally set the low flag bit before publishing state 2. This order matters when the result overlaps an input. The native port must keep 32-bit guest addresses separate from host pointers.

The [regression](../../scripts/verify-highest-triangle.py) checks that the only remaining difference is the position of the 0x80 mask load. IDO emits it at word 114, retail at 118. The other four instructions retain their order. Both functions have identical raw and fitted relocation records. All 41 neighboring functions stayed unchanged.

The harness used prior raw, new raw and fitted objects in place of archived fixtures. It passed 5,424 guest executions, 48 rebases and 1,296 caller runs covering all instructions of both callers. The raw and fitted streams both leave only word 111 unvisited. Native checks used the current candidate index name in the signedness mutation. Each of -O0, -O2 and -O3 passed 1,728 cases and 24 mutation controls. All 30 additional context-2 query tests passed. Spatial helpers remain modeled.

The private object and linked ELF matched the baseline. Production Make preserved all 1,475 object hashes, the ELF, map, linked binary and progress CSV. The US ROM matched all 67,108,864 bytes with SHA-1 `4cbadd3c4e0729dec46af64ad018050eada4f47a`. Assembly retention, alias and Debugger float checks passed. The host port uses the same retail entry and needs no ABI change. Gameplay was not tested.
