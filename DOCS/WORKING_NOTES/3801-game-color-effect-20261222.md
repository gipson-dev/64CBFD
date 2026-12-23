# Color effect dispatch - 2026-12-22

The retail Game code calls func_151DBCBC from nine functions. The calls at 0x1515968C, 0x1515A900, 0x15189F9C, 0x1518C830, 0x15191778, 0x15193638, 0x151AACA4, 0x151AC5F0 and 0x151DA014 use the seven-argument interface in functions.h. No aligned pointer to this routine appears in the image.

The request takes an RGB triplet from D_800AB414 and the low byte of the signed intensity. The standalone path calls func_1513C5B0 without drawing random values. A nonzero link selects func_1513C73C. The first random draw supplies a byte. The low bits of the third and second draws form the high and low bits of the two-bit variant. Both paths forward the same three coordinates and use the supplied scale for both dimensions.

IDO emits 113 words with a 120-byte frame and seven relocation bindings. Declaring the draw results in reverse order recovers the original stack slots while preserving the order of calls. No matching guards changed.

Raw and padded MIPS each passed 512 cases at the function and at each of the nine JAL instructions with their delay slots. Tests seeded the arguments, intercepted random draws and both emitters, and checked initialized descriptor fields and all fourteen emitter arguments. Native SDK32 tests at -O0 and -O2 each covered 65,536 intensity patterns. Both caught changes to the byte mask, variant bit and field at offset 0x17. The tests cover the call boundaries, not full caller execution or rendering.

The frozen 541-slot inventory has 300 assembly entries covering 247,128 bytes with 165 frame candidates. Scoped Make ignored Makefile and CSV timestamps. The changed source forced the affected object to rebuild. The production build preserved all 1,475 object hashes, the ELF, map and 189,088 protected bytes. All 5,751 converted functions matched with zero address drift. Of these, 4,020 have no guard CSV entry. The complete 67,108,864-byte US ROM matched retail SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a. No gameplay or host-port test was run.
