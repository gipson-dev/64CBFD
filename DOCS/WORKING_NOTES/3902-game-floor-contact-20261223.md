# Actor floor contact

func_1505B5F8 now takes an actor pointer and the floor height from actor offset 0x180. All five direct Game calls load that float into a1 in the delay slot. The decompressed image contains no aligned literal pointer to the routine.

| Caller | Address |
| --- | --- |
| func_1504CB98 | 0x15050624 |
| func_150538CC | 0x150541B0 |
| func_1505528C | 0x1505561C |
| func_15059140 | 0x150592B4 |
| func_150C3230 | 0x150C32D4 |

## Behavior

The previous floor separation controls landing effects and rebound. A configured fall event can change the actor's state and restore the prior Y position before the floor test. Contact clamps Y and clears separation. Interaction state 1 limits downward speed to six units. Other states can lose one health point after falling more than 450 units, subject to the protection flag. The bounce sound requires a nonzero sound ID and an upward speed strictly greater than five.

## Matching and verification

The shared header declares D_800D1550 as an array. All eleven pre-existing uses in this file read its first float. The owner now reads the scalar directly, following the existing generated_11FF10.c declaration. This recovered retail scheduling without changing the order of the floating-point multiplications. The shared header and other owners are unchanged.

- IDO emitted all 243 words, 24 relocation bindings and a 64-byte frame. The entire padded owner matched the previous object. No new guards were added. The project total remains 94,458.
- Retail, raw and padded MIPS agreed in 2,200 cases entered at the five call sites with prepared arguments. The tests intercepted four helpers and checked the actor memory, sound ID and call sequence. They observed 152 animation lookups, 152 state updates, 754 landing effects and 52 bounce sound requests.
- Native 32-bit -O0 and -O2 tests matched the retail traces. Mutations of the damage, sound, contact and gravity thresholds were detected. The helper internals and live gameplay were not tested.
- All 1,475 production objects, ELF, map, decompressed image and 189,088 protected data bytes remained identical. Only the floor contact slot changed language. All 5,848 converted functions match. Independent US ROM verification reproduced 67,108,864 bytes with SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a.
- The 541-slot inventory leaves 203 routines in assembly totaling 165,072 bytes and 67 frames for review.
