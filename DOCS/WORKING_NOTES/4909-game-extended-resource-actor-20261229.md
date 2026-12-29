# Game extended resource actor

[createExtendedResourceActor](../../conker/src/game/generated_15F680.c#L224) (func_1513264C) emits 204 of 256 words directly, up from 202 in [Note 3340](3340-game-shared-resource-acquisition-guarded-match-20261219.md).

Move the byte clear at actor offset 0x150 below the resource and value assignments. Only three compiler words change. Words 211 and 212 now store the resource at 0x14C and load the incoming value from SP+0x50 directly. Word 213 still needs a guard. The byte store is disjoint from the resource, the incoming argument and the destination at 0x168. The shared counter stays ahead of all three assignments. The frame remains 72 bytes. All 37 relocations and the other 30 raw functions in the object stayed fixed.

The [constructor tests](../../tools/tests/test_game_extended_child_constructor.py) at 157992d2 check the new compiler digest, both direct words, the byte clear and the complete mismatch set. All 15 tests passed before and after adoption, including native 32-bit allocation, list reuse, cleanup and wrapper checks. The private Note 3340 guest harness compared 4,096 cases against retail using modeled helpers. It checked actor and list memory, reference counts, return status and calls.

The current linked ELF matches all 26 direct calls and delay slots across 21 Game callers. This closes the four historical call-site gaps in Note 3340. The check compares bytes at the original addresses and does not imply runtime coverage of every caller.

A separate frame timing trial reduced the apparent count from 137 to 122 by loading the history index earlier. It changed the order of shared memory accesses in the first fixture, so retain the existing code and ordered comparison.

The private object and linked ELF matched the baseline. Production Make preserved all 1,475 object hashes, the ELF, map, linked binary and progress CSV. The US ROM matched all 67,108,864 bytes with SHA-1 `4cbadd3c4e0729dec46af64ad018050eada4f47a`. Assembly retention, alias and Debugger float checks passed. The host port uses the same retail entry and needs no ABI change. Gameplay was not tested.
