# Game scene pickup growth

[updateScenePickup](../../conker/src/game/generated_142560.c#L3561) (func_1511DF6C) emits 455 of 517 words directly, up from 445 in [Note 4896](4896-game-scene-pickup-cosine-20261229.md).

Once the actor scan ends, the squared horizontal distance is dead. Reuse its float temporary for the growth step before adding it to the pickup scale. Giving the step its own function-level variable changed the frame. Reusing the existing temporary keeps the retail 120-byte frame, all 60 relocation sites and the 80 neighboring raw functions intact.

The [regression](../../scripts/verify-1511df6c-pickup.py) checks the 62 remaining guard offsets and direct words 404, 406, 409, 432, 444, 447, 460, 490, 502 and 505. No new guard sites were added. The raw callback passed 2,112 retail comparisons, including 143 direct collections and 139 through the scene dispatcher. These fixtures run retail cosine and model other services. The Note 3978 native fixture uses a fixed cosine of 0.5 and passed 1,024 cases each at -O0 and -O2. Both profiles detected the phase and filter mutations.

A separate triangle renderer trial reduced the difference count from 37 to 33 but reversed the camera vector loads. The ordered access requirement in [Note 4566](4566-game-tapered-triangle-20261227.md) rules out that change.

The private object and linked ELF matched the baseline. Production Make preserved all 1,475 object hashes, the ELF, map, linked binary and progress CSV. The US ROM matched all 67,108,864 bytes with SHA-1 `4cbadd3c4e0729dec46af64ad018050eada4f47a`. Assembly retention, alias and Debugger float checks passed. The host port uses the same retail entry and needs no ABI change. Gameplay was not tested.
