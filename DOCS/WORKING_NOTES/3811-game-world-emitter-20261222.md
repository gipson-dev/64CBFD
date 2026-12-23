# Randomized world emitter - 2026-12-22

The Game image has seven direct calls to func_1514FCE8 at 0x150D7274, 0x150E8348, 0x150FCEDC, 0x151BA6E8, 0x151BBCE8, 0x151C0218 and 0x151D5630. There is no aligned pointer in the decompressed image. Five C callers and two assembly callers supply a descriptor, byte slot and context word.

The emitter samples the repetition count once. For each burst it draws yaw and pitch, three floating samples for length, base and slope, then an integer count. The integer ranges include both endpoints. The position at offset 0x10 is passed by address. The last signed byte at 0x58 is sign-extended for func_151A2A14.

IDO emits 133 words with the 144-byte frame and all eight call bindings. Three guards exchange the source registers of mul.s at byte offsets 0xC4, 0xD8 and 0x114. The destination registers and every other instruction match directly. The ledger now contains 93,541 entries across 1,734 functions.

The two assembly call fragments exercised 432 cases per version of retail, raw and padded MIPS. Each version made 900 submissions. Checks covered all 20 arguments, draw order, zero repetitions, signed modes, unchanged input and stack restoration. SDK32 tests passed 8,192 cases each at -O0 and -O2. Both caught mutations of the repetition range, pitch range and slope multiplier. The submission helper was intercepted. Floating samples were finite.

The frozen 541-slot inventory has 290 assembly entries covering 242,092 bytes with 155 frame candidates. Scoped Make ignored Makefile and CSV timestamps. The changed source forced the affected object to rebuild. The production build preserved all 1,475 object hashes, the ELF, map and 189,088 protected bytes. All 5,761 converted functions matched with zero address drift. Of these, 4,027 have no guard CSV entry. The complete 67,108,864-byte US ROM matched retail SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a. No gameplay or host-port test was run.
