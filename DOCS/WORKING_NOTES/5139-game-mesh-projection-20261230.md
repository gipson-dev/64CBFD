# Mesh projection matrix setup

[projectMeshTextureCoordinates](../../conker/src/game/generated_1E73B0.c#L126)
(`func_151BA084`) projects an anchor and 20 mesh vertices. The projection
starts after four stores set the last column of the view transform to
(0, 0, 0, 1). A jump to the immediately following label marks that boundary
for IDO. The compiler removes the jump and emits the stores before preparing
the first projection call. No runtime branch was added.

The only raw change is a swap of two adjacent four-word groups at indices
113?120. The first five words now match directly. Words 118?120 still need
register adjustments for the world coordinate pointers. All 25 relocations
are unchanged. Keep the scale load on the second projection call's source
line. Splitting it moved the low relocation for D_800AA7B8 from word 144
to 145. The retained candidate removes five sites without introducing any,
leaving 44 guards, 249 words and a 336-byte frame.

Private replay compared 224 guest cases with retail, covering 248 words
and rejecting seven mutations. Word 38 is the unreachable duplicate.
Native 32-bit replay passed all 224 cases at each of -O0, -O2 and -O3
and rejected five mutations. The harness included stddef.h for size_t.
Run `python3 -B -m unittest tools.tests.test_game_mesh_projection` to
verify the linked slot, dispatch table, indirect caller and guard constraints.

The other 54 compiled functions retained their raw bytes and references.
The private build passed the math pool check with both companion objects.
The fitted object, all 1,475 object hashes, ELF, map, binary and progress
matched the baseline. All 5,919 converted functions matched with zero drift.
The 67,108,864-byte US ROM retained SHA-1
`4cbadd3c4e0729dec46af64ad018050eada4f47a`.
