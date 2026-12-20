# Note 3464 - Tiled sprite investigation

The production body of `func_1509629C` in `generated_C1D70.c` still returns zero. No new match credit. Retail occupies 422 words at 0x1509629C through 0x15096934 exclusive, ROM 0xC374C through 0xC3DE4 exclusive. The stack frame is 344 bytes.

## Tile geometry

The caller in `generated_196DB0.c` passes the animation phase shifted right eight bits. The texture index advances by frame times column count times row count. Tiles are submitted column first. Bit 0 removes one pixel from each side of the usable tile and restores those borders in the submitted descriptor. Bits 1 and 2 reverse the horizontal and vertical texture steps independently.

Each column starts with the short row. The last column uses the remaining width. For a 45 by 21 sprite with 32 by 16 tiles and borders enabled, the horizontal split is 30 and the vertical split is 7. The two arguments currently called texture offsets have different roles here. The first adjusts S and the second extends the right screen edge before quarter-pixel conversion.

## Evidence and next step

Tools commit 6a3366bb exercises all eight flag combinations in retail MIPS with a controlled texture helper. It checks descriptor fields, argument order, cursor advancement and all six rectangle words. All 78 selected tests passed. The fixture requires the local retail image and Unicorn.

In the private build directory `game-query-1509629C-n1371-private`, the first draft failed case 27 because it carried the full row height into the next column. Resetting it per column fixed the comparison. The three revised candidates each passed 4,096 MIPS comparisons against retail, including fractional coordinates and negative origins. Texture lookup was controlled. No gameplay test was performed.

`search1380884.c` emits 424 words, 147 matching at the same offsets. `size13840.c` emits 422 words but only 32 match at their offsets. Both recover the frame. Continue with the 424-word variant and inspect the two extra instructions at the outer loop back edge. Preserve the explicit scale divisors that recover the retail floating divides. The isolated candidates still need full owner, native, image and production verification before adoption.
