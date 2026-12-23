# Surface animation update - 2026-12-23

Recovered func_151DA368 in game_2062D0.c. The Game text contains no direct JAL. The only address literal in the decompressed US image is at 0x22E7B0, entry 14 of D_80089CB8. The dispatcher func_1513CFE4 calls this entry through 0x1513D058. The constructor from Note 3840 sets that callback and supplies the payload at offset 0x128.

The callback advances two wrapping phases using signed rates, looks up the resulting dimensions and accumulates a randomized emission time. The loop emits only while the accumulated value is strictly greater than one. Each iteration consumes one unit even if func_151DB5D0 fails. The callback returns 1. Its dependency now has the same typed prototype as the other C callers.

## Compiler comparison

The raw body contains 207 words, a 216-byte frame and 27 relocations. The retail slot contains 208 words. Eight guards bind the four compact float literals to the verified 16 bytes at D_800AB488 through D_800AB494. Two guards move the height store ahead of the random draw and restore its empty delay slot. Two exchange the operands of a floating-point addition. Five reschedule the last position calculation and independent velocity clears. The padded object matches the entire original owner. A future compiler-only pass should target the two call delay slots and the order of the horizontal sum.

## Checks

Retail, raw and padded MIPS code passed 3,840 cases each at the real indirect call, using the linked direction lookup. The harness covered 256 phases, three tick counts and five accumulator conditions including exact equality and repeated emission. It checked the entire record, arguments, random order, return value and stack with mocked random generators and particle factory. Native 32-bit tests passed 4,096 cases each at -O0 and -O2 with undefined-behavior traps. Both builds rejected changes to the loop threshold, scale, vertical offset and phase. No gameplay test was run.

Production Make rebuilt the owner. All 1,475 objects, the map, ELF and decompressed image retained their baseline hashes. All 189,088 protected bytes passed. Only the target's language changed in the progress data. There are 93,750 existing word guards. All 5,790 converted functions match with zero address drift. Independent US ROM verification passed for 67,108,864 bytes with SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a.

The inventory verified all 541 original slots. The remaining 261 assembly functions occupy 216,340 bytes, including 123 frames for further caller and ABI review.
