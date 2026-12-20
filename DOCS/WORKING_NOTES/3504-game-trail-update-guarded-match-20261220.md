# Trail timer action 0 - 2026-12-20

`func_1519A9A4` in generated_1C2C60.c now measures and clips trail segments, updates opacity and texture coordinates, emits child effects and dispatches a profile callback. Ring point +0x1C holds segment length. The 40-byte layout is unchanged.

## Build

IDO produces the 709-word routine with a 528-byte frame. 313 bound words match directly. The remaining 396 have explicit expected-word guards covering registers, stack layout, delay slots and scheduling, including the hoisted allocator address. The guards retain all 33 relocation records and the order of all 19 direct calls. All 68 neighboring raw functions retain their bytes and relative relocations. See [3501](3501-game-trail-clipping-and-opacity-20261220.md) and [3502](3502-game-trail-child-stack-20261220.md).

The predicted, isolated Make and production images agree at SHA-256 `0d59c4ed7e7ef8561a56ceea937b79fa20614ea37b5e50c1d42f546cb70584b1`. The audit preserved 5,925 other named functions, 1,454 other objects and 189,088 protected bytes. Production now has 5,421 / 5,512 matching C functions, including 4,748 / 4,839 in Game.

## Behavior and limits

The production owner and dispatcher checks passed for timer action 0 and strip selectors 2 and 12. The timer passed 512 paired guest cases, 512 native fixtures at each of -O0, -O2 and -O3 and six native mutation checks. Services are simulated. The earlier notes describe [construction and fixtures](3500-game-trail-constructor-and-native-validation-20261220.md) and [the collision experiment](3503-game-trail-trace-rounding-20261220.md).

In four extra MIPS pairs, the scan missed with an out-of-range fraction or a tiny retained length. Two different sets of six initial stack words were supplied for each input. Both bodies preserved those words at sp+220 and sp+236, used them for direction and position and produced the same requests and final state. The positive trace control emitted a child with matching results.

This reproduces an N64 edge case. Reading unwritten locals in C is undefined. The native fixtures exclude these misses. A host implementation needs a deliberate policy for a failed scan before using the vectors. No host code was changed. Gameplay reachability and hardware behavior remain unverified.
