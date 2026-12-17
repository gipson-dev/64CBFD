# 3160. Per-view endpoint quad in `func_15197C10`

2026-12-16 · Game · [generated_1C2C60.c](../../conker/src/game/generated_1C2C60.c)

## Recovery

The old three-word zero return left 249 words different in the 273-word slot at `0x15197C10..0x15198054` (ROM `0x1C50C0..0x1C5504`, exclusive ends). All 273 words now match directly from C with a 184-byte frame, five ordinary relocations and no new word guards. The other 68 slots are unchanged. This brings the file to **64 of 69** byte-exact functions.

The verified dispatcher `func_1513DB00` selects `D_80089E1C[actor[0x73]]` at `0x1513DC24`. Entry 9 at `0x80089E40` (ROM `0x22E900`) points to the recovered `Vtx *func_15197C10(u8 *actor, s16 view)`.

- Ask `func_151D5D60` for the current vertex buffer. Return null on failure. For a fresh allocation, copy the 64-byte template at actor offset `0xC0` into both halves, reloading the per-view base between copies.
- Read the selected camera position at `D_800DBFF0[view].unk2F8` before interpolating the endpoint. Compute a perpendicular at each end using the local camera ray and the segment direction. Reverse the direction for the second pair. A zero cross product gives a zero offset.
- Keep separate scale variables for the two ends. This preserves the compiler's register allocation. Truncate the coordinates, clear each vertex flag and retain the other vertex fields. Return the first vertex.

## Verification

- Five layouts and 15 GNU links passed. The object checks rejected 373 mutations, including a change to each of the 273 words.
- The guest checks covered all 273 instructions across 640 cases with direct and dispatched calls, ten geometries and two stack alignments. They checked allocation failure, cache reuse, both template copies and the independent coordinate calculation. All five instruction mutations were caught across the geometry set. Native checks passed 40 cases each at `-O0` and `-O2`.
- The isolated and installed suites each passed 364 tests. The shared-tool check fingerprinted 11,424 unchanged helpers and fixtures.
- Ordinary Make compiled one source. The linked image matched the independent prediction and the map matched the isolated build. The 798 changed bytes comprise 796 code bytes and 2 symbol-size bytes. The other 1,454 objects, 5,947 neighboring functions and 189,088 protected data bytes stayed unchanged. The next build check required zero compiler invocations.
- The sampled PC port source still contains an empty stub. Its use by a running build remains unverified. No port files changed and no gameplay or visual checks were performed.

Production ELF SHA-256 `2971ab6829c220fcb0ffc7b6b12bdd2b14f3d9c5bba01d746aca38011434e3aa`

Private evidence archive SHA-256 `45acf75ccc4b448b26401be4c140f2481729f855b0300a4d4defc5a03d7eeaee`

## Recount and next function

Total **5,124 / 5,527 (92.71%)**. Game **4,451 / 4,854 (91.70%)**. Init and Debugger remain exact at 492/492 and 181/181. All 403 differences are in Game. Address drift is zero. At the current denominator, 127 additional matches reach 95%.

Next examine `func_15197148`. The exact dispatcher `func_15147C4C` calls it through `D_8008A2A4[2]` at `0x15147CF8`. The 556-word slot has 524 different words. All seven direct callees match. This screen earns no additional credit.
