# Game entity height direct matches

[findLowestEntityTriangle](../../conker/src/game/generated_71820.c#L805) (func_15045D48) and [findHighestEntityTriangle](../../conker/src/game/generated_71820.c#L866) (func_15045F8C) now emit all 145 words each without guards. Both retain the original 40-byte frame and the selected index at sp+0x20.

Naming the entity index alone corrected words 84 through 90 but shifted the temporary registers used for metadata. Storing the selected address in the state-3 result payload and using that value for the entity pointer preserves both sequences. IDO keeps the pointer in v0 after the store. The cast relies on the N64 32-bit pointer layout. A 64-bit host must keep guest addresses distinct from native pointers.

The [regression](../../scripts/verify-highest-triangle.py) requires identical raw and fitted code and relocation records, no guard rows and matching linked retail bytes. The private build preserved all 41 neighboring functions. The two context-2 queries from [Note 4884](4884-game-entity-vertex-copy-20261229.md) retain 39 and 41 guards.

The harness used prior raw, new raw and fitted objects in place of archived fixtures. It passed 5,424 guest executions, 48 rebases and 1,350 caller runs including the retained assembly wrapper. Native checks used the current candidate index name in the signedness mutation. Each of -O0, -O2 and -O3 passed 1,728 cases and 24 mutation controls. All 27 additional entity query tests passed. Spatial helpers remain modeled.

The private object and linked ELF matched the baseline. Production Make preserved all 1,475 object hashes, the ELF, map, linked binary and progress CSV. The US ROM matched all 67,108,864 bytes with SHA-1 `4cbadd3c4e0729dec46af64ad018050eada4f47a`. Assembly retention, alias and Debugger float checks passed. The host port uses the same retail entry and needs no ABI change. Gameplay was not tested.
