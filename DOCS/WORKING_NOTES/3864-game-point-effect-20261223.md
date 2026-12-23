# Matrix point effect - 2026-12-23

func_151D4408 decomposes the matrix, adds 180 degrees to X rotation, then takes four floating draws for speed, X and Z spin and angle. A final integer draw selects a lifetime from 28 through 35. The packet carries effect 37, the origin, scaled direction, owner and group byte at owner +0x3B. The descriptor leaves bytes 9 and 11 of its twelve-byte array untouched. The call to func_15132A4C passes resource 3, value 255 and zero extra payload bytes.

## Interface

The eight direct calls span generated_124920, generated_126F60, generated_12BD10, generated_12C1E0, generated_1F3780 and generated_200930. No aligned pointer to the function was found in the decompressed image. The 1F3780 caller uses its existing three-float vector type with the same layout. The recovered definition consumes the slot as an unsigned byte.

The earlier assembly declaration in this owner used a full word for the selector. Once the callee was typed, IDO changed the load in func_151D5714. Typing that wrapper's selector as u8 in both definition and functions.h restored the original byte load. Both direct callers in game_981E0 pass 255. The eight existing scheduling guards in [Note 1885](1885-actor-point-pair-transform-match-20261030.md) remain unchanged.

## Verification

The new body emits 152 words, 27 relocations and a 0xD0 frame directly under IDO. The padded owner is byte-identical. Each of the retail, relocated raw and padded bodies passed 1,024 MIPS cases through the eight call windows with seeded registers. Controlled decomposition and random draws allowed checking the complete 120-byte descriptor, including untouched bytes, at submission. An additional 2,048 retail wrapper cases verified selector truncation and dispatch gates with the transform and emitter intercepted.

Native 32-bit tests at -O0 and -O2 each passed 4,096 cases and rejected a changed rotation and group offset. These are interface and packet checks. No visual effect was tested in gameplay.

The scoped build recompiled generated_200930 and game_981E0. All 1,475 objects, the map, ELF and decompressed image retained their baseline hashes. All 189,088 protected bytes passed. Only the target's language changed in the progress data. There are 93,782 word guards, unchanged. All 5,808 converted functions match with zero address drift. Independent US ROM verification passed for 67,108,864 bytes with SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a.

The inventory verified all 541 original slots. The remaining 243 assembly functions occupy 206,092 bytes, including 103 frames for further caller and ABI review.
