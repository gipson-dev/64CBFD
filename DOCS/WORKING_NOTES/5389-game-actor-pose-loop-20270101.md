# Actor pose matrix loop

[func_1502DF38](../../conker/src/game/generated_58F80.c#L1160)
now tests the axis index after copying each translation component.
All three axes still run. IDO emits 301 of 335 words directly, removing
seven guards between 0x380 and 0x39C. All 27 relocation sites and the
200-byte frame stayed fixed. Both compiler profiles preserved the other
37 functions. The alternate profile supplies only func_1502EEF4.

Run python3 scripts/verify-actor-pose-loop.py to check the object,
remaining guards and both caller sites. The private comparison covered
2,048 guest cases with modeled helpers and 2,048 native cases per
32-bit GCC profile (-O0, -O2, -O3). Four mutations were detected at
-O2. Caller checks covered instruction windows only. Gameplay and
hardware remain untested.

The private object, ELF and code image matched production. Targeted Make
preserved all 1,475 object hashes, ELF, map, binary and progress CSV.
All 5,919 linked routines match. The 67,108,864-byte US ROM retained
SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a.

Private evidence is in conker/build/asm-5394-private.
