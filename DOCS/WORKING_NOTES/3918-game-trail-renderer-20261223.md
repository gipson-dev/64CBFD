# Camera-facing trail renderer

Recovered func_150D4300, the final GLOBAL_ASM in generated_100810.c. The aligned US image contains a single pointer at offset 0x22ED98 and no direct Game JAL. This is D_8008A2A4[13] at 0x8008A2D8. The dispatcher func_15147C4C reads selector byte 0x31 and calls through the table at 0x15147CF8 with the actor, command cursor and signed view index.

## Behavior

The cursor stays unchanged for fewer than two samples, a missing actor field at 0x1D4 or a low nibble of 15 at 0x74. The renderer requests three vertices per sample plus five spare sections for the selected view. On creation it initializes both buffer halves. It walks backward from the newest sample to the clipped head, using the scale supplied by the taper pass in [Note 3917](3917-game-trail-clipping-20261223.md).

The cross product of the segment tangent and camera ray gives the direction across the strip. A zero cross product collapses both edges onto the center. Retail truncates coordinates and offsets separately. Each segment uses six vertices and four triangles, sharing the previous section with its neighbor.

## Evidence and limits

The 430-word raw IDO body has the retail 320-byte frame and 13 relocation sites. The 135 guarded rows reconcile temporary registers, branch delay slots and command scheduling, including three insertions and one omission for the 432-word slot. Total guards rose to 95,482. This remains a candidate for compiler-only improvement.

Private tests in conker/build/asm-3918-private compared 512 cases on retail, raw and guarded MIPS, half through the retail dispatcher. They exercised early exits, wrapped rings, coincident samples, four view indices, new and reused buffers and both halves. Helper calls were modeled. The 798,136-byte trace includes helper arguments, returned cursor, vertex storage and display-list words. Native 32-bit SDK builds at -O0 and -O2 reproduced the trace and caught mutations to an edge coordinate and a texture coordinate. No gameplay or visual test was performed.

Production rebuilt one source. All 1,475 objects, ELF, map, decompressed image and 189,088 protected Game bytes stayed identical. All 5,863 converted functions match. Independent US ROM verification passed for 67,108,864 bytes with SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a. Of the original 541 assembly slots, 188 remain totaling 144,744 bytes with 51 frames for review.
