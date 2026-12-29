# Game scene pickup cosine schedule

[updateScenePickup](../../conker/src/game/generated_142560.c#L3561) (func_1511DF6C) now emits 445 of 517 words directly, up from 443 in [Note 3978](3978-game-scene-pickup-20261224.md). The remaining 72 guards cover floating-point register allocation in the overlap and scale calculations.

Store each cosf result in a float before multiplying it by 8.0f or 12.0f. IDO now emits the original operand order at words 82 and 100. The 120-byte frame, 60 relocation sites and 80 neighboring raw functions are unchanged. A separate candidate changed the vertical overlap inequality and was rejected.

The [regression](../../scripts/verify-1511df6c-pickup.py) checks the remaining guard offsets against the raw differences and compares the linked callback to US bytes. The 2,112 comparisons against retail included 143 direct collections and 139 through the scene dispatcher. The last 64 fixtures exercise filter modes and exact distance boundaries. These tests run the retail cosine routine and model other helpers. The private Note 3978 native fixture passed 1,024 cases at each of -O0 and -O2 with cosine fixed at 0.5. A changed phase step and an incorrect filter mode failed at both levels. Existing Make recipe warnings remain.

The private object and linked ELF matched the baseline. Production Make preserved all 1,475 object hashes, the ELF, map, linked binary and progress CSV. The US ROM matched all 67,108,864 bytes with SHA-1 `4cbadd3c4e0729dec46af64ad018050eada4f47a`. Assembly retention, alias and Debugger float checks passed. The host port uses the same retail entry and needs no ABI change. Gameplay was not tested.
