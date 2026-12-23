# Radial burst emitter - 2026-12-23

func_1514F8F8 scales the input direction by 1,000 before drawing an inclusive burst count. This mutation also occurs when the count is zero. The point emitter passes its own direction at 0x1514FBE4. The surface emitter passes its oriented local normal at 0x1514FCD0. These are the only direct Game calls and no aligned pointer to the function was found in the decompressed image.

Both callers now use the same 0x54-byte settings type. Its origin at +8 is passed to func_151A2AD4. Each iteration draws a speed sample, an angle, a radius sample, two scalar samples and an integer amount draw. The first two basis vectors weight the radial offsets from func_15143874. The scaled direction is added before the speed multiplier. The emitter forwards six signed halfwords, a signed mode, the unsigned slot and the context.

## Compiler and test evidence

The original IDO profile emits all 168 words and nine relocations directly, including the 0xC0 frame. Keeping the angle draw in the call expression recovers the stack slot for the origin pointer. Native builds use explicit temporaries to preserve the observed draw order across compilers. Both paths assume valid settings with nonzero range divisors.

Each of the retail, relocated raw and padded bodies passed 3,072 MIPS cases through the two call windows with the original radial helper, controlled random values and intercepted submission. Checks included complete velocity, signed parameters, slot, context, direction scaling and input settings. Another 64 cases per version exercised both complete callers, including zero direction and degenerate surface gates.

Native 32-bit tests at -O0 and -O2 each passed 1,024 cases. Both detected swapped scalar draws and the wrong direction scale. These checks do not cover visual rendering.

The production build recompiled generated_17CAF0. All 1,475 objects, the map, ELF and decompressed image retained their baseline hashes. All 189,088 protected bytes passed. Only the target's language changed in the progress data. There are 93,782 word guards, unchanged. All 5,810 converted functions match with zero address drift. Independent US ROM verification passed for 67,108,864 bytes with SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a.

The inventory verified all 541 original slots. The remaining 241 assembly functions occupy 204,920 bytes, including 101 frames for further caller and ABI review.
