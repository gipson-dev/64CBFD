# Midpoint impact - 2026-12-23

func_1506A760 calls func_151BBA9C at 0x1506A784 with the actor, D_800D1560 and D_800D1570 endpoints, slot 255 and context 1. This is the sole Game JAL. The decompressed image contains no aligned literal of the function address. A null actor skips all effects.

The function emits at the midpoint, reducing the repetition range when D_80082FA0 reaches two. Either that threshold or a signed D_8008FD8C of at least eight reduces the count range and sets the mode to -1. The ground query starts 100 units above the midpoint with a lower limit 1,000 units below it. A hit adds the contact effect. A valid basis with a strictly negative normal Y adds a second effect. The three model IDs and scales are copied for the final burst even on a miss.

## Compiler and behavior checks

The emitter layouts follow func_1514FCE8 and func_15152190. The 36-byte ground result includes the trailing value used by the collision code. A 32-byte trial displaced 20 stack references. IDO now emits all 274 words with 38 relocations, a 336-byte frame and zero guards. The padded object is identical.

The retail caller ran 576 MIPS cases each against retail, resolved raw C and padded code. Instrumented callees checked control flow, coordinates, resource tables, arguments and emitter payloads. Native tests passed 2,048 cases each at -O0 and -O2 and rejected mutations to the normal threshold and burst count at both levels. These tests isolate the routine and do not assess rendered effects.

## Production

Make compiled the owner once. All 1,475 object hashes, the ELF, map, decompressed binary and 189,088 protected bytes stayed identical. Only the target language changed in the progress data. Existing guard rows remain at 93,782. All 5,819 converted functions match with zero drift. Independent US ROM verification matched 67,108,864 bytes with SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a.

The inventory accounts for all 541 original slots. The 232 remaining assembly functions occupy 197,320 bytes with 93 frames for further review.
