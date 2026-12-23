# Wide impact scatter

Recovered func_151B03B8 in generated_1DD500.c. The single direct US call at 0x150700CC in func_150700B4 passes D_800D154C, slot 255 and context 1. The caller now declares this interface. The aligned scan found no entry pointer.

A null actor returns immediately. After the initial trail the burst samples 12 to 17 points at a radius of 110 plus a random fraction of 100. Each func_15046C80 probe starts 100 units above the actor and tests down to 500 below. Failure or state 3 ends the entire burst. A successful hit selects one of two effects 10 units above the surface. Unlike func_151AECA0, this routine starts a fresh result for the center and calls func_1504697C. The final effect retains the caller's slot and context.

## Matching and tests

Only this function uses IDO -Wo,-rege,6. The raw 388-word body has a 408-byte frame and saves two extra floating-point registers. The 190 guards account for the frame, hoisted constants and register scheduling, including nine omissions and six insertions. Both bodies have 43 relocations. The 385-word slot with a 376-byte frame matches after padding. Total guard count is 95,059.

Private tests in conker/build/asm-3911-private exercised 480 cases each on retail, raw and padded MIPS. Half entered through the real caller. Cases included null actors, both effects, every loop length, failed queries and state 3. The harness checked initial ground descriptors and recorded draw order, positions and effect arguments with modeled helpers. The 32-bit native tests reproduced the 489,632-byte trace at -O0 and -O2 and detected two deliberate mutations each. Gameplay visuals remain untested.

The rebuild preserved all 1,475 objects, the map, ELF and 189,088 Game data bytes. All 5,856 converted functions match. The independent 67,108,864-byte US ROM check passed with SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a. Of 541 original slots, 195 remain in assembly totaling 154,024 bytes. The inventory lists 58 frames for caller and ABI review.
