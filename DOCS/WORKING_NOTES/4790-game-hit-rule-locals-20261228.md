# Game hit rule locals

[resolveActorHitRules](../../conker/src/game_83300.c#L2369) (func_1505C1E4) selects a response or handles the hit directly. See [the original rule analysis](3905-game-hit-rules-20261223.md) and [the response it calls](4789-game-hit-response-stack-20261228.md).

Reordering the local declarations puts the action byte at sp+0x5B. Limiting the sound variable to action 13 puts its address and both word accesses at sp+0x4C. These seven instructions now match directly. The scratch byte passed to the callback still needs a guard from sp+0x53 to sp+0x54. The function now emits 277 of 381 words directly with a 112-byte frame and 27 relocation sites. The 104 remaining guards include temporary register allocation, stack offsets and instruction scheduling.

## Verification

Run `python3 -B scripts/verify-game-hit-response.py` with the repository on PYTHONPATH. It checks the seven direct instructions, each remaining guard and the complete function against the linked ELF and US image. The same run checks the 479-word response.

Private tests entered through 0x1505CF24 and 0x1505D164. Retail, raw IDO and padded MIPS agreed on two 2,800-case sets (seeds 3905 and 4790). The original seed also reproduced the archived input and output files. Native 32-bit builds at -O0, -O2 and -O3 matched both sets and rejected four mutations per profile covering height, lethal damage, angle and slot numbering. Helpers were intercepted. Live gameplay was not tested.

Dispatch tests covered 29 call sites and 7,424 cases per profile. Coordinate tests passed 144 synthetic and 216 retail probes on each image. The padded object including 88 neighbors and the independently linked ELF stayed identical. Production verified 1,475 objects, 20,292 symbol entries, 132 retained assembly functions and 5,919 exact linked functions. The 67,108,864-byte US ROM retained SHA-1 `4cbadd3c4e0729dec46af64ad018050eada4f47a`.
