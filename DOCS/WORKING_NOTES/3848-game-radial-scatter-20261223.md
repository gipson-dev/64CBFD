# Radial scatter callback - 2026-12-23

func_151B86F4 is entry 3 in D_80089AFC. The only aligned pointer in the decompressed US image is at 0x22E5C8. There are no direct Game calls. The indirect call at 0x15134BEC in func_151349D0 passes the sampled coordinates, displacement and emitter pointer. The dispatcher ignores the result.

The first two random words select a direction and pitch. The next two float draws scale the radial vector and the bias against emitter motion. The routine passes the sampled position, a zero vector and the resulting direction to func_151A26EC along with two more randomized floats, two bounded integers and the emitter channel and context. The factory declaration follows the full-word call interface used by func_151BC370. Its assembly clears v0 on return. Other translation units use different prototypes for that provider, which remains in assembly.

## Compiler comparison

Reusing the scale local for the initial radial draw recovered the original f2 and f12 allocation. IDO produced all 133 instructions and 20 relocation bindings with a 144-byte frame. The generated slice still uses the assembly processor for func_151B8908. The complete private padded object matched its original with no guard changes.

## Checks

Retail, raw relocated and padded MIPS each passed 480 cases through the linked func_151349D0. The harness intercepted the two random generators, direction helper and factory. It checked call order, signed pitch, direction scale, all three vectors, stack arguments, emission count and stack restoration. Native 32-bit tests passed 700 cases at each of -O0 and -O2 with undefined-behavior traps. Both builds rejected mutations to pitch modulus, scale bias, X displacement sign and channel offset. No gameplay test was run.

Production Make rebuilt the owner. All 1,475 objects, the map, ELF and decompressed image retained their baseline hashes. All 189,088 protected bytes passed. Only the target's language changed in the progress data. There are 93,769 existing word guards. All 5,797 converted functions match with zero address drift. Independent US ROM verification passed for 67,108,864 bytes with SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a.

The inventory verified all 541 original slots. The remaining 254 assembly functions occupy 212,236 bytes, including 117 frames for further caller and ABI review.
