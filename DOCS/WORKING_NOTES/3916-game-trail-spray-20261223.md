# Trail spray on entry to state zero

Recovered func_150D4D58 in generated_100810.c. The aligned US scan found one direct call at 0x150D3F34 from func_150D3A68 and no literal entry pointer. The caller supplies the lower attachment, a motion vector or D_800A5480, actor field 0x40 as a floating heading, the byte slot and the context.

The initial draw selects 10 to 20 particles. Heading is converted to a signed 16-bit turn before the high byte is taken. Each iteration consumes 11 further draws, including two independent flip bits. Only the horizontal components of the direction are adjusted by motion. The factory receives the same 0x70-byte packet each time, including the nine untouched bytes at offsets 0x67 through 0x6F.

## Matching and verification

Both bodies contain 243 words, a 264-byte frame and 28 relocations. IDO emits 176 words directly. The 67 guards reconcile initialization order and temporary register selection. No words were inserted or omitted. Total guards now number 95,296.

Private tests in conker/build/asm-3916-private exercised retail, raw and padded MIPS in 264 cases. Half entered through the actual trail callback. The tests varied heading, burst length, stack fill, motion fallback and modeled factory results. The 3,960 packets matched across all 443,520 bytes including retained fields. Native 32-bit tests reproduced the 983,136-byte trace of initialized fields and helper calls at -O0 and -O2. They detected changes to the horizontal motion component and yaw range. These isolated tests do not establish visual gameplay behavior.

All 1,475 objects, ELF, map, decompressed image and 189,088 protected Game bytes stayed identical. All 5,861 converted functions match and the independent 67,108,864-byte US ROM check passed with SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a. Of the original 541 slots, 190 remain in assembly totaling 147,284 bytes with 53 frames for further review.
