# Game transition particle stores

[emitTransitionEffects](../../conker/src/game/generated_DFBF0.c#L131) (func_150B2740) emits 419 of 477 instructions directly, up from 416.

Clear the particle packet byte at 0x38 before assigning the halfword at 0x26. IDO now emits the retail stores for offsets 0x30, 0x31 and 0x10 at words 370 through 372. Only word 369 needs an updated guard. The 504-byte frame, all 65 raw relocation sites and the other five functions in the source file are unchanged. A separate heading trial read an uninitialized local and was discarded.

The [regression](../../scripts/verify-transition-effects.py) checks the caller at 0x1511CA70, the literal pool, all 58 remaining guard entries and the linked bytes. The production transition test passed. Private raw and fitted MIPS runs each checked the four packet bytes for all three presets and two random outcomes. The native harness passed 1,024 cases each at -O0, -O2 and -O3. Changes to either byte 0x38 or 0x30 failed at every level. Engine calls were simulated.

The private object and linked ELF matched the baseline. Production Make preserved all 1,475 object hashes, the ELF, map, linked binary and progress CSV. The US ROM matched all 67,108,864 bytes with SHA-1 `4cbadd3c4e0729dec46af64ad018050eada4f47a`. Assembly retention, alias and Debugger float checks passed. The host port uses the same retail entry and needs no ABI change. Gameplay was not tested.
