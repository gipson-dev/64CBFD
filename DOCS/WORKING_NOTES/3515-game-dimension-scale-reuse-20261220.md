# Actor dimension scale reuse - 2026-12-20

Tools `424dabe2` recovers the shared horizontal scale in the private `func_1507C3E0` draft. Three local floats replace three scratch slots. The 160-byte frame still holds the clear, base radius and height at offsets 0x64, 0x98 and 0x9C.

Words 279 through 281 now load the vertical scale, horizontal scale and base radius. The multiplies at 282, 284 and 286 consume those values with the same operand roles as retail. Both radii use one horizontal scale register. The earlier draft loaded it again after the base store. This brings the direct comparison to 131 of 317 words and preserves all 122 table entries. The height store remains at 287 instead of 285 and retail branches to the next block at 287.

## Verification

The [private link and caller tests](3514-game-dimension-link-and-aliases-20261220.md) passed. Across all 64 pointer combinations in the scaled attachment case, the four reads of actor scale fields were 0x14C, 0x150, 0x150 and 0x14C. Replaying the old bound body against this assertion failed on a fifth read of 0x14C. This catches the difference even when output values agree.

The IDO layout test, 8,192 paired guest cases, native 32-bit comparisons at -O0 and -O2 and four native negative controls passed. The 186 different words still include the saved-register lifetime and output branches. No production code, guard rows or match counts changed.
