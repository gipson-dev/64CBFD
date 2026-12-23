# Linked particle burst

Recovered func_150D6730 in generated_1028F0.c. The sole direct US call found at 0x151D699C is in func_151D6970, gated by D_800BE9F0 values 0x32 and 0x33. It supplies the actor, slot 255 and context 1. The aligned pointer scan found no entry reference. The caller now has an explicit prototype.

## Behavior

The burst draws a count from 15 through 25. Each attempt uses nine additional random draws, including the zero-scaled acceleration term. A successful allocation receives the 12-byte target link used by func_150D6CC4. The final expanding particle rereads the target identity and receives the 28-byte motion payload used by func_150D6F0C. Its alpha decays quadratically with elapsed time. Allocation failure skips the payload copy. The non-IDO path sequences random calls explicitly to preserve the retail draws.

## Compiler and validation

Only this routine uses the paired IDO profile with -Wo,-strictIEEE and -Wo,-no_const_in_reg. The compact body has 348 words and 31 relocations. Retail uses a saved zero-vector base across two random calls. The 58 guards normalize scheduling and register allocation and omit a redundant address load pair. The padded body has 346 words, 29 relocations and a 344-byte frame. Total guard count is 94,731.

Private tests under conker/build/asm-3909-private compared retail, raw and padded MIPS across 132 cases. The longer raw routine ran at a separate address to preserve the following position helper. Half the cases used the real parent and half entered the burst directly. Fixtures modeled random draws, direction generation, allocation and copy calls. They covered disabled parent paths, failed and alternating allocations, and target identity changes. Native 32-bit runs at -O0 and -O2 reproduced the 398,560-byte trace of initialized fields and rejected mutations of the render flags and identity reload. Padding bytes and visible gameplay were outside these tests.

The production build preserved all 1,475 objects, linker map, ELF and 189,088 Game data bytes. All 5,854 converted functions match. Independent US ROM verification reproduced 67,108,864 bytes with SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a. Of 541 original slots, 197 remain in assembly totaling 157,052 bytes. The inventory lists 60 frames for further caller and ABI review.
