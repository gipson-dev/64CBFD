# Actor impact scatter

Recovered func_151AECA0 in generated_1D92F0.c. The direct US call at 0x1507009C comes from func_15070084, passing D_800D154C, slot 255 and context 1. The caller now declares this interface. No aligned entry pointer was found.

A null actor returns immediately. Otherwise the initial angular trail uses fixed slot 255 and context 1. The scatter loop draws 7 to 12 positions at radius 90 plus a random fraction of 59. The probe starts 100 units above the actor and tests down to 500 below. Failure or state 3 ends the entire burst. A valid hit selects one of two effects 10 units above the surface. After the loop the center probe uses func_15046C80 again and the final effect receives the caller's slot and context.

## Matching and tests

Only the scatter routine uses IDO -Wo,-no_const_in_reg. The compact body contains 367 words with a 352-byte frame. It uses immediate divisors where retail shares 101 between two unsigned remainders. The 138 guards include seven insertions and two omissions for register spills, scheduling, address reuse and the retail division checks. Both bodies have 39 relocations. The complete 372-word slot matches after padding. Total guard count is 94,869.

Private PSBBN tests in conker/build/asm-3910-private exercised 384 cases each on retail, compact and padded MIPS. Half entered through the real caller. They covered null actors, both impact variants, every loop count, failed probes and state 3 through the center query. Modeled helpers recorded initialized descriptor fields, positions, draw sequence and effect arguments. The 32-bit native harness reproduced the same 298,592-byte trace at -O0 and -O2 and caught changes to the random radius and surface test. These isolated tests do not establish visual gameplay behavior.

The rebuild preserved all 1,475 objects, the map, ELF and 189,088 Game data bytes. All 5,855 converted functions match and the independent 67,108,864-byte US ROM check passed with SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a. Of 541 original slots, 196 remain in assembly totaling 155,564 bytes. The inventory lists 59 frames for caller and ABI review.

## Related routine

The private func_151B03B8 candidate has a separate center surface, uses func_1504697C there and scatters 12 to 17 impacts. Its initial raw MIPS trace passed 480 cases. It remains uncredited pending further checks.
