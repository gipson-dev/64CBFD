# Trail length clipping and taper

Recovered func_150D3FD4 in generated_100810.c. The aligned US scan found no direct JAL and one pointer at ROM 0x22ED48. The word at 0x8008A288 is D_8008A284[1]. When flag 0x10 is set, func_15147740 selects the action with signed byte 0x24 and calls through the table at 0x15147898. This callback returns one.

## Behavior

Normally the motion vector length determines how much trail to retain. Missing motion gives zero speed. When D_800C35EA equals one, camera flag 4 selects zero speed and its absence selects 128. Below 10 the length limit is zero. Above 70 it is 600. Between the thresholds the callback uses the retail factor D_800A0A10.

Starting at the newest sample, the first pass accumulates distance. When it exceeds the limit the callback interpolates the older endpoint, shortens the newer segment and discards samples before the clipped head. The second pass tapers width by remaining distance. A zero length gives zero scale. Rings with fewer than two samples skip both passes. Host builds initialize both intermediate floats explicitly because GCC cannot prove the second pass is skipped after the first one is bypassed.

## Verification

The raw 203-word body has the retail 144-byte frame and eight relocation bindings. IDO emits 152 words directly. The 51 guards normalize floating-point and address registers, reciprocal scheduling and loop branches. No insertions or omissions. Total guards now number 95,347.

Private tests in conker/build/asm-3917-private compared 1,200 cases on retail, raw and padded MIPS. Half ran through the actual retail dispatcher. The cases exercised both camera overrides, missing and modeled motion, threshold speeds, empty and single-sample rings, zero distances, wraparound and clipping. Native 32-bit tests matched the 213,440-byte trace at -O0 and -O2 and detected mutations to the length limit and strict crossing condition. Visual gameplay remains untested.

All 1,475 objects, ELF, map, decompressed image and 189,088 protected Game bytes stayed identical. All 5,862 converted functions match and the independent 67,108,864-byte US ROM check passed with SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a. Of the original 541 slots, 189 remain in assembly totaling 146,472 bytes with 52 frames for further review.

## Remaining renderer

The remaining assembly function in this file is func_150D4300. Its pointer at 0x8008A2D8 is D_8008A2A4[13]. The dispatcher func_15147C4C selects it via byte 0x31 at 0x15147CF8 and passes the actor, command cursor and signed view index. The callback returns the updated cursor.
