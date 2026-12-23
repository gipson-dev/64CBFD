# Impact effect - 2026-12-23

Recovered func_151DAB58 in game_2062D0.c. The US Game text has eight direct JAL sites, five from C and three from assembly. There are no aligned address literals. The fourth argument points to three floats in either a struct17 or an array. The final argument is read as a complete stack word and passed to func_1513D2F0. The five declarations now agree on a void pointer and s32 context. Host code copies the coordinates without aliasing the source array.

The selector obtains a style from D_8008FCD0 and a flag from D_800AB330. The variant selects the descriptor mode and factory parameters. On successful allocation the 12-byte animation payload goes at offset 0x110. The 88-byte descriptor, 176-byte frame, 146 instructions and 20 relocation bindings match the retail layout. No word guards were added. The complete padded owner matched its frozen object.

MIPS tests ran the real JAL and delay slot from each caller with synthetic inputs, including a full-width context. For all 13 style selectors and eight input combinations, the harness checked the defined fields, random draw order, factory arguments, allocation success and failure, copy destination and stack restoration. All 832 cases passed separately for retail, raw and padded code. The external factory, random generators and copy were mocked. Native 32-bit tests passed 16 cases at each of -O0 and -O2 with undefined-behavior traps. Both builds rejected mutations to lifetime, flags, copy offset and animation count. These tests do not establish gameplay acceptance.

Production Make compiled the owner and four dependent units. All 1,475 objects, the map, ELF and decompressed image retained their baseline hashes. All 189,088 protected bytes passed. Only the target's language changed in the progress data. There are 93,716 existing word guards. All 5,786 converted functions match with zero address drift. Independent US ROM verification passed for 67,108,864 bytes with SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a.

The inventory verified all 541 original slots. The remaining 265 assembly functions occupy 219,336 bytes, including 127 frames for further caller and ABI review.
