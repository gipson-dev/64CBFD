# Particle ground contact - 2026-12-23

Recovered func_151D9534 in game_2062D0.c. The only direct Game call is at 0x151D941C in func_151D93F4. The single aligned address literal at US image offset 0x22E2AC is D_80089760[35], dispatched by func_151303EC. Both paths pass the particle and previous position by pointer.

Only descending particles run the position check and ground query. A failed position check retires the particle. Missing ground keeps it alive. A hit moves the sample two units above the ground. Variant flag 2 enables a damped bounce. Below the strict vertical speed threshold the particle clears motion and flag bits 1 and 2. Otherwise, for particles without the bounce flag, state 3 selects func_151D9FC0 directly and a random bit selects between func_151D9B8C and func_151DAB58 for other states. All three emission paths retire the original particle.

The shared horizontal drag local recovers the original constant load. IDO emits all 157 instructions, 18 relocation bindings and the 96-byte frame without guards. The padded object matches the entire baseline owner.

Guest tests ran both real call instructions and delay slots with synthetic inputs and mocked dependencies. Each of the retail, raw and padded versions passed 864 cases checking return values, the complete 200-byte owner, call order and effect arguments. Native 32-bit tests passed 1,008 cases per optimization level at -O0 and -O2 with undefined-behavior traps. Both builds rejected changes to the strict threshold, flag mask, ground offset and state test. No gameplay or PC-port run was performed.

Production Make compiled the owner. All 1,475 objects, the map, ELF and decompressed image retained their baseline hashes. All 189,088 protected bytes passed. Only the target's language changed in the progress data. There are 93,716 existing word guards. All 5,787 converted functions match with zero address drift. Independent US ROM verification passed for 67,108,864 bytes with SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a.

The inventory verified all 541 original slots. The remaining 264 assembly functions occupy 218,708 bytes, including 126 frames for further caller and ABI review.
