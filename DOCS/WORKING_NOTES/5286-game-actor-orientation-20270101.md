# Game actor orientation scheduling - 2027-01-01

[updateActorYawAndPitch](../../conker/src/game/generated_64120.c#L1582)
(`func_1503A830`) explicitly compares the unsigned mode byte at actor
offset 0x276 with zero. IDO now holds the mode in v0 and schedules
an address load before the branch.

Compared with [Note 4861](4861-game-actor-orientation-20261229.md),
words 150, 153, 244 and 245 match directly. No new guard sites were
added. Direct matches rose from 480 to 484 of 950 words. The 248-byte
frame, 31 jump targets, four constants and 17 neighboring functions
are unchanged.

The [orientation test](../../tools/tests/test_game_actor_orientation.py)
pins the new raw hash and 466 guards alongside the two prior schedules.
It compared 768 unpatched MIPS cases against retail and exercised 512
native cases each at -O0 and -O2. A separate comparison of the previous
and current raw objects found identical final memory and modeled calls
across 1,536 cases. These checks do not exercise live gameplay.

All 1,475 production objects, ELF, map, binary and progress CSV stayed
byte-identical to 782d5042f. All 5,919 linked functions match.
The 67,108,864-byte US ROM passed SHA-1
`4cbadd3c4e0729dec46af64ad018050eada4f47a`.
