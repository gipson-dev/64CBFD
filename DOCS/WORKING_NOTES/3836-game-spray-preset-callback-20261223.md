# Spray preset callback - 2026-12-23

Recovered func_151AC61C in generated_1D92F0.c. The decompressed US image contains no direct Game JAL and one aligned address literal at 0x22F4F0. This is D_8008AA00[12]. Four dispatchers can reach the slot through the 15-argument o32 callback interface. The callback reads the signed low halfword of the yaw argument and treats the context word as a pointer to surface, context and selector fields.

The signed byte at D_800A9023[kind * 5] selects a 44-byte preset. The callback builds a velocity with func_15143794, requests a wide particle through func_151D9014 and always returns 1. Host code sequences the seven random draws explicitly. The two IDO-only frame slots restore vector and spill offsets. IDO emits all 125 words and 13 relocation bindings with a 144-byte frame and no guards. The entire padded object matches its baseline.

Guest tests started at the four real indirect calls with synthetic arguments and mocked external functions. The 320 ordinary cases per image covered all five nonnegative presets, signed angle boundaries, unsigned remainder, the strict probability threshold and both factory outcomes. Another 64 per image checked kind 4, whose signed index -1 reads the preceding bytes on MIPS. Retail, raw and padded results agreed. This does not establish that gameplay selects kind 4 or that such indexing is valid for a standalone host array.

The 32-bit native harness passed four cases at each of -O0 and -O2 with undefined-behavior traps. Both builds rejected mutations to the threshold, position, return value and table stride. This checks the callback in isolation.

Production Make compiled one owner. All 1,475 objects, the map, ELF and decompressed image retained their baseline hashes. All 189,088 protected bytes passed. Only the target's language changed in the progress data. There are 93,716 existing word guards. All 5,785 converted functions match with zero address drift. Independent US ROM verification passed for 67,108,864 bytes with SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a.

The inventory verified all 541 original slots. The remaining 266 assembly functions occupy 219,920 bytes, including 128 frames for further caller and ABI review.
