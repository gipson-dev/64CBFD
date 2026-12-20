# Note 3430 - Particle burst

## Behavior and reachability

func_150E9E34 passes position and velocity vectors, a scale, a mode byte and the owner identity. The recovered provider submits a flare with two independently randomized flag bits. It then emits five through twelve sparks with independently sampled directions, dimensions, gravity and spin. The last effect receives integer coordinates truncated toward zero. The C function forwards its result, which the known caller ignores.

The native path evaluates yaw and pitch before sampling speed. IDO already emits that order for the original argument expressions. Tests compare only the initialized descriptor fields. They use simulated random, direction and submission helpers. No runtime visual or hardware claim is made.

## Byte comparison

The 361-word provider matches ROM 0x116D40 through 0x1172E3 after relocation with a 424-byte frame. No instruction patches were added. Seven literal pairs bind to D_800A13F0 through D_800A1408. The following 105-word emitter retains its independent 0.01f binding at D_800A140C. Its padded text and relocations remain unchanged.

Tools commit 749a67fc verifies the complete 32-byte pool, both compact function extents, text and relocation records. Mutation checks rejected 468 text changes, 256 pool bit changes and 47 relocation changes. The linked MIPS and native GCC -O0 and -O2 runs each passed all 128 generated cases. All 44 linked regression tests passed.

The predicted, isolated Make and production ELF SHA-256 is `2293c7ae34d7704f222f7e0458cb4364d4686e263c8596d4f20c01c159c75137`. Three symbol pairs swapped positions. Checks preserved 5,925 other named functions and 189,088 protected bytes.

Total 5,382 / 5,513 (97.62%). Game 4,709 / 4,840 (97.29%). All 131 remaining differences are in Game with zero address drift.
