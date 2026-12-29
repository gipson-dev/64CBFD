# Game script ground effect

[emitScriptGroundEffect](../../conker/src/game/translation_units/111670_ground_scatter.c#L75) (func_150E4928) emits 187 of 229 words directly, up from 176 in [Note 3126](3126-game-record-ground-effect-match-20261216.md). The dispatcher invokes this routine for command 9.

Declaring x and z immediately after selectedZ leaves the slot, point array, previous triangle and both coordinate spills at their original incoming stack offsets. The compiler loads the previous pointer at word 39 using 0x108 in a 296-byte frame. Retail loads it at word 40 using 0x100 in a 288-byte frame. Both read incoming SP minus 32. Moving the coordinates to the start of the function would instead read incoming SP minus 40 and was rejected in [Note 4907](4907-game-attached-actor-emitter-20261229.md).

The matrix, transform outputs, transformed vertices and surface are eight bytes lower in the raw frame. Eleven displacements now match directly and two more still need register changes. The 21 relocations and five other scatter functions are unchanged. The complete fitted owner matches the baseline.

The [tools regression](../../tools/tests/test_game_record_ground_effect.py) at b4ff2443 checks both loads, the exact 42 ledger entries, all bindings and the 11 recovered words. Compiler and retail MIPS each ran 480 cases including minimum-height lists with both zero and nonzero prior pointers, plus two changing-width traps. The guest checks transformed XYZ and untouched attribute bytes. Native tests cover one invalid slot and 96 combinations per profile at -O0 and -O2. GNU C retains its null fallback for an unavailable previous triangle. All eight ground and script update tests passed on the private candidate and in production.

The private object and linked ELF matched the baseline. Production Make preserved all 1,475 object hashes, the ELF, map, linked binary and progress CSV. The US ROM matched all 67,108,864 bytes with SHA-1 `4cbadd3c4e0729dec46af64ad018050eada4f47a`. Assembly retention, alias and Debugger float checks passed. The host port uses the same retail entry and needs no ABI change. Gameplay was not tested.
