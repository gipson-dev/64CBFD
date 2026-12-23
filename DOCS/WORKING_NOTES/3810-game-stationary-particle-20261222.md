# Stationary particle submission - 2026-12-22

The Game image has four direct calls to func_15103254 at 0x150E3FA8, 0x15102D34, 0x151C10E0 and 0x151DC738. There is no aligned pointer in the decompressed image. The two existing C prototypes agree with the assembly callers on a signed halfword duration, byte alpha, float size, vertex pointer, two bytes and a context word.

The routine selects one of four sprite entries from D_80088BD0 and adds one to the lifetime. It copies the position, clears velocity and acceleration, and uses two more random draws for bits 0x40 and 0x80. The byte at offset 0x66 remains named by its position because its downstream meaning is uncertain.

IDO emits the 160-byte frame, 118 instructions and all six bindings. The 119th word is zero alignment padding. Nineteen expected-word guards adjust temporary registers in the final flags and submission sequence. A register mapping check followed each definition and use through the final call and delay slot. The instruction order, immediates and relocations are unchanged. There are 93,538 rows across 1,733 guarded functions.

Retail, raw and padded MIPS passed 576 cases each. Checks covered the entire 116-byte stack region including untouched bytes, the three RNG calls, helper arguments, preserved point and restored stack. SDK32 tests at -O0 and -O2 each passed 65,536 cases. Both detected mutations to lifetime, flag selection and alpha. The submission helper was intercepted, so no renderer behavior was verified.

The frozen 541-slot inventory has 291 assembly entries covering 242,624 bytes with 156 frame candidates. Scoped Make ignored Makefile and CSV timestamps. The changed source forced the affected object to rebuild. The production build preserved all 1,475 object hashes, the ELF, map and 189,088 protected bytes. All 5,760 converted functions matched with zero address drift. Of these, 4,027 have no guard CSV entry. The complete 67,108,864-byte US ROM matched retail SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a. No gameplay or host-port test was run.
