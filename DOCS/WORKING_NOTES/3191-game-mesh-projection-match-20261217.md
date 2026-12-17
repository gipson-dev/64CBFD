# 3191. View-dependent mesh texture coordinates

2026-12-17 · N557 · `func_151BA084` · `conker/src/game/generated_1E73B0.c`

## Dispatch and behavior

The signed byte at resource offset `0x12` selects a callback in `func_1513B83C`. Entry 3 of `D_80089C28` at VA `0x80089C34` (ROM `0x22E6F4`) points to this routine. The indirect call at `0x1513B8BC` passes the resource and signed view index. All 75 words of the dispatcher match. A zero result skips the display-list submission.

The function checks the variable tail's owner reference and identity tag. It calls the removal routine for a stale reference, then continues with the owner checks as retail does. It suppresses drawing for a missing matrix, state 15, or a matching player view with the camera flag set. The player and camera come from the owner or the global pair depending on `D_800BE616`.

The second owner matrix can contain fixed-point or floating-point values. The routine converts or copies it, restores the affine last column, and writes the current buffer's model matrix. It projects the local anchor (0, 67, 159) through the model and view matrices. For each axis, truncation toward zero selects a 1024-unit texture tile. All twenty vertices receive signed texture coordinates relative to that tile.

## Matching evidence

- The former zero-return body differed in 227 of 249 words. IDO now emits 249 words with a 336-byte frame. 171 words match directly. The other 78 have expected-word guards for register allocation, independent scheduling and one commutative unsigned address addition. There are no inserted or omitted instructions. All branch displacements and nine direct call sites are preserved.
- The low relocation for `D_800AA7B8` moves from zero-based word 145 to 144. The padded bytes and all 25 relocation records agree with independent assembly. Five pairs of GNU links agree across address placements. All 56 neighboring slots and the constant pool stayed fixed.
- Keeping the player pointer local to the global branch restored the retail order of the two matrix calls. Scoping two converted vertex components inside the loop restored its delay slots.
- The connected check used the original dispatcher window and MIPS transform routine. Matrix conversion, copying and removal were modeled. Across 224 cases, the raw C object and retail code agreed on helper calls, public memory access traces, final public bytes and return paths. Both skipped only the duplicate load at word 38. The branch-likely jumps to word 39, and the other path branches out after its delay slot.
- Native 32-bit C matched the expected vertices, matrices, call counts and result in 224 cases at each of three optimization levels. Seven guest mutations and five C mutations were detected. These are finite tests. Gameplay and hardware were not evaluated.

## Production verification

Both isolated and installed suites passed 450 tests each. The tools checks passed in both namespaces with 11,472 previous files verified by hash. The regression fixture is `tools/tests/test_game_mesh_projection.py`.

The independent retail assembly link, image prediction, isolated Make build and installed Make build all produced SHA-256 `0d542ad8798c320133f7ba29570638f73e57e21e4189672008f1fb5d0f368812`. There were 748 changed bytes including 738 code bytes and 10 metadata bytes. The symbol order of `D_800AA7B8` and `D_800AAC18` changed without moving their addresses. The image size, other 1,454 objects, 5,947 other named functions and 189,088 protected data bytes were unchanged.

Total **5,155 / 5,527 (93.27%)**. Game **4,482 / 4,854 (92.34%)**. Init and Debugger remain complete in the converted-function count. Address drift is zero. 372 converted functions still differ, and 96 more matches reach 95%.

The sampled host output contains empty stubs. Its active build provenance was not established. No host files, saves or Release artifacts were changed.

The next candidate is `func_151BB0E0`, registered by `func_151BB044`. Its 335-word slot has 315 differences. All eight direct calls go to matching routines. It receives no credit yet.
