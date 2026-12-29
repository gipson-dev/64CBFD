# Game hit response stack offsets

[applyActorHitResponse](../../conker/src/game_83300.c#L2201) (func_1505B9C4) now matches 463 of 479 words directly, counting relocation differences. The previous [hit response recovery](4389-game-hit-response-guards-20261226.md) needed 30 guards. The function retains its seven arguments and 104-byte frame.

Expanding the base rule address at each use lets IDO put the override pointer at sp+0x38 and the saved notification pointer at sp+0x3C. That removes 19 stack corrections. The participant record moves from sp+0x40 to sp+0x44 in raw code. Five guards move its address, both actor stores and both ID stores together. Seven scheduling guards, two actor-state relocation guards and two target slot adjustments remain.

## Evidence

Run `python3 -B scripts/verify-game-hit-response.py` with the repository on PYTHONPATH. It checks the stack instructions, call schedule, relocation pair, 54 relocation sites and the complete linked function against retail.

Private MIPS tests through 0x1505C7B0 and 0x1505D1A0 compared raw and padded code to retail across 1,600 cases with 3,200 participant notifications and 977 callbacks. Native 32-bit builds at -O0, -O2 and -O3 reproduced the same traces. Each rejected changes to the velocity threshold, stun protection, callback bypass and immunity mask. Helpers were intercepted. Live gameplay was not tested.

The padded object including 88 neighbors and the independently linked ELF were byte-identical to baseline. Production verified 1,475 objects, 20,292 symbol entries, 132 retained assembly functions and 5,919 exact linked functions. The 67,108,864-byte US ROM retained SHA-1 `4cbadd3c4e0729dec46af64ad018050eada4f47a`.
