# 3080. Vertex texture scaling in `func_1511BB04`

2026-12-15 · Game · `generated_142560.c` · N441

The recovered C routine fills the entire 752-byte slot at ROM `[0x148FB4, 0x1492A4)`. All 188 instructions match the original assembly directly, including the 32-byte frame and 11 relocations. The previous placeholder occupied 28 bytes because it saved four argument registers before returning zero.

## What the routine does

1. If the record has no coordinate cache at `+0x7C`, allocate four bytes per vertex. Save each source vertex’s signed S and T coordinates, copy the vertex into both destination buffers, and translate both copies by the signed XYZ offsets in the record.
2. Compute S and T offsets from the X and Z arguments and the record’s position. The S axis is reversed. The separate negation and scaling operations preserve the compiler’s register choices.
3. Apply each reciprocal scale around 1024, skipping division for unit scales. Write the resulting texture coordinates to the buffer selected by `D_800BE9C0`. Later calls reuse the saved source coordinates.

The caller `func_1511BDF4` reads two floats at offsets `0x14` and `0x1C`. With the record pointer first, the O32 call at `0x1511BE44` passes those float bit patterns in `a1` and `a2`. The caller’s two corrected C loads preserve all 26 compiled words and their bindings. The callee returns void. The allocation call at `0x1511BB40` retains its four arguments.

## Verification

- The complete owner went through preprocessing, IDO, assembly postprocessing, padding and assembly. All 83 neighboring functions kept their payloads and relocation bindings. No existing guard row or compiler option changed.
- The two padders agree on all text bytes and 313 normalized relocation records. The production padder retains 42 existing internal labels omitted by the layout-only padder. The resulting differences are confined to the symbol, string and text relocation tables. The reference link preserved the labels. All 15 GNU links passed at five placements.
- Both isolated and installed runs passed 54 focused tests. A 32-bit native fixture and a bounded retail interpreter agreed on 80 cases covering initialization, reuse, both buffers, zero through eight vertices at selected counts and signed scale factors. Together they exercised all 188 instructions. These cases use a controlled allocator and constants. They do not establish behavior under allocation failure or division by zero.
- A second call after a buffer switch reused the cache and updated only the selected coordinates. Four instruction mutations were detected and four missing-memory tests confirmed the store prefix before each fault. Both tools checks passed, with 11,350 unchanged helpers and earlier fixtures verified by hash. Unchanged broad suites were not rerun.
- Production Make compiled one source file. All 1,454 other linked objects, 5,947 other named functions and 189,088 protected data bytes across 720 owners stayed fixed.
- The private build, independent reference link, full-image prediction and production ELF agree byte for byte. Of 728 changed bytes, 589 are in the routine and 139 in metadata. Nine symbol entries changed order without changing their definitions. Only the target changed size. The audit accounted for 64 symbol-table bytes and 75 string-table bytes. There was no image growth or excluded range. All eight negative image controls were detected.

## Checkpoint

The production recount reached **5,042 / 5,527 (91.22%)** overall and **4,369 / 4,854 (90.01%)** in Game. Init remains at 492 / 492 and Debugger at 181 / 181. There are 485 differences, zero address drift and 209 matches left to reach 95%.

| Evidence | SHA-256 |
| --- | --- |
| Production ELF | `fcd170ce99382b359d381a513f91e59bc97f421400fa2a2a52b48de3933c13f5` |
| Private verification archive | `007d2234a9169958a2e99e0e056865e20103b989345d05655f5d0024145c7920` |

The sampled PC-port source contains empty bodies for the target and its caller. Active host build provenance remains unverified. No host files, Release artifacts or saves changed.

Next inspect the 174-word slot for `func_1511B51C` and its caller `func_150BF760`. That lead has no new matching credit.
