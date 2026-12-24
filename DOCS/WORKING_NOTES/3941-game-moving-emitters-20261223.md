# Moving particle emitters - 2026-12-23

func_151342BC calls D_80089A70 with the sampled position, three motion components and the emitter pointer. Each callback has one pointer in the US image and no direct Game JAL. The last assembly inclusions in generated_117490.c and generated_1D6E80.c are now gone.

| Slot | Callback | Horizontal scale binding | Result |
| --- | --- | --- | --- |
| 3 | func_151AB3A4 | D_800A8FF4 | Converted |
| 4 | func_150C60D8 | D_800A041C | 62 guards removed |
| 5 | func_150C6A08 | D_800A045C | 62 guards removed |
| 7 | func_150EA5CC | D_800A143C | Converted |

All four use game/moving_particle.inc. Each emits the current position, negates and scales horizontal motion by 0.2 and ignores vertical motion. Slots 3 through 5 read the height at emitter +0x60. Slot 7 uses 1000. The descriptor is 112 bytes as copied by func_15130280. The 40-byte payload is copied to +0xA8 only after allocation succeeds. The shared layout in game/emitter.h also covers the two previously recovered trail callbacks, which leave the final payload word untouched.

## Compiler behavior

The literal 0.2f gives IDO the retail opening load. Each owner binds it to its original word. The neighboring height sentinel in func_150EAB10 now explicitly references D_800A1460, verified as -10000.0f. The first expanded-source test passed but Make exposed a scheduling difference when the include began inside the function. Keeping the signature and body together in the include recovered all 197 instructions and 32 bindings per callback. Verify the actual include layout after edits.

## Verification

For each callback, retail, raw IDO and padded MIPS passed 1,024 direct and 1,024 dispatcher cases. Random draws, allocation and copying were modeled. Cases covered both allocation outcomes, varying height, horizontal direction and the fixed-height path. Native 32-bit -O0 and -O2 builds matched initialized fields and successful payload copies and rejected changes to scale, flags and destination.

Production Make rebuilt the four owners and the dispatcher including its separate actor effect unit. All 1,475 objects, ELF, map, decompressed images and 189,088 protected Game bytes remained identical. Guard rows fell from 96,140 to 96,016. All 5,886 converted functions match. The independent 67,108,864-byte US ROM check passed with SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a. The inventory now has 165 assembly slots totaling 125,172 bytes and 30 frames awaiting further review. No live gameplay test was performed.
