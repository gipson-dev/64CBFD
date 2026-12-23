# Oscillating particle and game_2062D0 completion - 2026-12-23

Recovered func_151DB5D0, the final assembly routine in game_2062D0.c. All 62 functions in this unit now have C definitions. Of these, 54 have no word guards and eight use a combined 204 entries in retail_word_patches.us.csv. Make automatically selected the plain C rule and retail layout padder. The production log confirms one compile and no assembly processor. The reference assembly remains available for comparison.

The six direct US calls come from func_150C71C0, func_150D1204, func_150F892C, func_15135DD0, func_15136F50 and func_151DA368. No aligned address literals were found. The 14-argument interface returns the factory pointer. D_8008FD38 selects one of 12 color routines across 13 entries. The constructor shares the 112-byte particle request and stores a 28-byte oscillation payload at offset 0xA8 on success. Its three amplitudes now use the same vector type in the constructor and func_151DB97C. Signed phase increments wrap in byte storage. Lifetime -1 selects 300 ticks with the timed flag clear.

## Compiler comparison

IDO emits all 235 instructions with 22 relocation bindings and the 192-byte frame. Thirteen expected-word guards change register fields for the lifetime and two flag temporaries. Two move a paired word spill and reload from stack offset 0x28 to 0x20. No instructions were added or omitted. The padded object matches the entire frozen owner. A future compiler-only pass should target the flag temporary lifetimes.

## Checks

Each of the retail, raw and padded MIPS builds passed 4,992 cases covering six JAL sites and delay slots, 13 color selectors, 16 flag and allocation combinations and four lifetimes. The harness ran the linked color functions and checked the defined request and payload bytes, random order, stack and return value with mocked random generators, factory and copy. Native 32-bit tests passed 2,080 cases at each of -O0 and -O2 with undefined-behavior traps. Both builds rejected mutations to the lifetime, mode, payload offset and style. No gameplay test was run.

Production Make rebuilt the owner. All 1,475 objects, the map, ELF and decompressed image retained their baseline hashes. All 189,088 protected bytes passed. Only the target's language changed in the progress data. There are 93,765 existing word guards. All 5,791 converted functions match with zero address drift. Independent US ROM verification passed for 67,108,864 bytes with SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a.

The inventory verified all 541 original slots. The remaining 260 assembly functions occupy 215,400 bytes, including 122 frames for further caller and ABI review.
