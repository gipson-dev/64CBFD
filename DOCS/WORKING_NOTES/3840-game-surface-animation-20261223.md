# Surface animation - 2026-12-23

Recovered func_151DA08C in game_2062D0.c. The sole Game JAL is at 0x151DA074 in func_151D9FC0. No aligned address literals were found. The caller ignores the result, but retail preserves the factory pointer across memcpy and returns it. The declaration in functions.h now returns u8 *. The trailing channel and context are unused. The factory receives 255 and 0.

The routine shares the 88-byte ImpactRequest with func_151DAB58. The new 28-byte payload at offset 0x128 contains two phase bytes, signed rates, independent amplitudes, accumulated state, size, multiplier and selector. D_80089CB8[14] points to func_151DA368 at US image offset 0x22E7B0. That update routine reads the payload and advances both phases.

Lifetime -1 selects 300 ticks and a fixed multiplier. The timed path clamps the fade count to 255 and computes the step with integer division for shorter durations. Retail traps on division by zero. The sole caller supplies 100 and the tests exclude zero. The native path explicitly sequences the three random draws.

IDO emits all 183 instructions and 19 relocation bindings in a 208-byte frame without guards. The complete padded object matches the frozen owner. MIPS tests at the original JAL and delay slot covered all 13 selectors, eight random and allocation combinations and ten nonzero lifetimes. Retail, raw and padded versions each passed 1,040 cases with mocked random generators, factory and copy. Native 32-bit tests passed 2,072 cases each at -O0 and -O2 with undefined-behavior traps. Both builds rejected mutations to the sentinel duration, flags, payload destination and fade calculation. No gameplay test was run.

Production Make compiled the owner with the corrected prototype. The shared header was excluded from timestamp invalidation after confirming that this unit alone references the function in the source tree. All 1,475 objects, the map, ELF and decompressed image retained their baseline hashes. All 189,088 protected bytes passed. Only the target's language changed in the progress data. There are 93,733 existing word guards. All 5,789 converted functions match with zero address drift. Independent US ROM verification passed for 67,108,864 bytes with SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a.

The inventory verified all 541 original slots. The remaining 262 assembly functions occupy 217,172 bytes, including 124 frames for further caller and ABI review.
