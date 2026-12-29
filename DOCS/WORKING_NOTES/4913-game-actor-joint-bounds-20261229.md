# Game actor joint bounds

[updateActorJointBounds](../../conker/src/game/generated_64120.c#L1395) (func_1503A08C) emits 288 of 352 words directly, up from 282 in [Note 3359](3359-game-actor-joint-bounds-guarded-match-20261219.md).

In the fallback without a joint transform, assign both endpoints in X, Y, Z order and clear the status byte last. IDO now loads the Z coordinate into a0 and the top height into v1. Only the register fields of six instructions changed. The memory operations remain in the same order. Words 335, 336, 338, 344, 345 and 346 now match directly. The 112-byte frame, all eight relocation sites and the other 17 compact functions are unchanged.

The [regression](../../scripts/verify-actor-joint-bounds.py) recompiles the owner using the Make command, checks the six instructions and 64 remaining rows, and compares the linked slot and caller at 0x1502BE14 against retail. Private Note 3359 guest tests entered through the caller and compared actor memory and helper calls over 4,096 cases. There were 3,122 model checks, 886 fallback calls and 88 early returns. The helpers were modeled. Native 32-bit replay matched all 102,400 output bytes at both -O0 and -O2 and detected four mutations.

The private object and linked ELF matched the baseline. Production Make preserved all 1,475 object hashes, the ELF, map, linked binary and progress CSV. The US ROM matched all 67,108,864 bytes with SHA-1 `4cbadd3c4e0729dec46af64ad018050eada4f47a`. Assembly retention, alias and Debugger float checks passed. The host port uses the same retail entry and needs no ABI change. Gameplay was not tested.
