# Region particle update - 2026-12-23

func_151A6600 completes the C conversion of generated_1D2B10.c. All 15 functions are C definitions. The region actor now has a typed view mask at +0x60. Its update wraps the scrolling texture coordinate, advances a byte phase and pulses the lower edge alpha even when the region is hidden. Only visible regions accumulate particles. Each iteration removes one unit and the loop stops at or below one.

## Dispatch and compiler evidence

No direct Game calls were found. The aligned pointer at decompressed offset 0x22E8C0 maps to 0x80089E00, index 40 of D_80089D60. The dispatcher func_1513CFE4 reads actor byte +0x71 and calls through the table at 0x1513D090. [Note 3871](3871-game-region-effect-spawn-20261223.md) covers the selector and payload initialization. [Note 3872](3872-game-region-quad-vertices-20261223.md) covers the vertex consumer.

The 302-word function has a 0x100-byte frame and 29 relocations. The two float literals -0.91f and 0.284f produce the original read-only data bytes BF68F5C3 and 3E916873. The Makefile maps the IDO constant pool to D_800A8DA8. Its second float uses a +4 addend for D_800A8DAC. All raw and padded words match after relocation. No guard was added.

## Verification

Each of retail, relocated raw and padded code passed 864 MIPS cases through the dispatcher window at 0x1513D070 to 0x1513D0A8. Tests ran the retail wrap, angle, mask, radial and direction helpers, with controlled random draws and intercepted proximity and particle calls. They checked mode dispatch, visibility, phase wrap, the strict threshold, multiple emissions, all 112 particle bytes, actor state and the return value. Native 32-bit tests at -O0 and -O2 passed 4,096 cases each and rejected mutations to the threshold and phase direction. Rendering was outside these tests.

The private link reproduced the baseline ELF and decompressed image. Production recompiled only generated_1D2B10. The owner object matched the independent prediction. Its only text byte change was the +4 addend. Two relocation records now use the pool base, removing one undefined symbol. The function table and other section contents were preserved. The other 1,474 objects, map, ELF and decompressed image retained their baseline hashes. All 189,088 protected bytes passed. Only the target's language changed in the progress data. The 93,782 existing guard rows are unchanged. All 5,817 converted functions match with zero address drift. Independent US ROM verification passed for 67,108,864 bytes with SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a.

The inventory verified all 541 original slots. The remaining 234 assembly functions occupy 199,096 bytes, including 95 frames for further caller and ABI review.
