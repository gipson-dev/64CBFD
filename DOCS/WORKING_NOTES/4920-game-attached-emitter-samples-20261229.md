# Game attached emitter samples

[updateAttachedActorEmitter](../../conker/src/game/generated_E7970.c#L43) (func_150BA55C) emits 160 of 229 words directly, up from 154 in [Note 4907](4907-game-attached-actor-emitter-20261229.md).

Reverse the two operands of the scale sum to restore the retail loads at words 54 and 55. Capture the X rotation in the local that later holds the speed sample. IDO now saves the size and speed draws to F22 and F20 and uses them in the corresponding products at words 162, 164, 169 and 184. The order of random calls is unchanged. All six removed guard sites match directly, with no new guards, no changes to the 39 raw relocation positions and no changes to the five other functions in the object.

The [regression](../../scripts/verify-attached-actor-emitter.py) checks the callback table, 24 recovered words, all 69 remaining guards and the linked US slot. The private Note 2552 oracle passed 1,584 cases per stream, including 80 bounded prefixes with no termination claim. Each stream also passed 192 dispatcher cases covering all 45 caller words. The native harness passed 752 cases per profile at -O0, -O2 and -O3 and rejected all 11 mutations.

The raw frame remains 280 bytes against 264 in retail. A 264-byte trial combined several draw variables and placed the second integer draw inside a call argument. That version passed guest and dispatcher checks but introduced four new register differences in the velocity calculation at 139, 142, 145 and 150. Keep the explicit draw order and revisit the spread register separately.

The private object and linked ELF matched the baseline. Production Make preserved all 1,475 object hashes, the ELF, map, linked binary and progress CSV. The US ROM matched all 67,108,864 bytes with SHA-1 `4cbadd3c4e0729dec46af64ad018050eada4f47a`. Assembly retention, alias and Debugger float checks passed. The host port uses the same retail entry and needs no ABI change. Gameplay was not tested.
