# 3101. Tiled image renderer

2026-12-15 · N463 · `func_151ED430` · `conker/src/game/generated_215960.c`

All **311 instructions** compile directly from C and match the US ROM from `0x21A8E0` to `0x21ADBC` (exclusive). The 1,244-byte function replaces the zero-return stub and retires its four argument-store omissions. No new patches were added.

## What the renderer does

The function accepts a display-list cursor, an image descriptor, center coordinates, column and row counts, scale and a signed resource offset. It calls [the existing tile setup helper](2393-game-texture-tile-display-list-builder-match-20261113.md) before reading the resource ID. The tile setup writes the load length through a pointer. The grid is centered using the truncated scaled dimensions. A negative resource offset selects the base image and disables the caller's horizontal scale. Both global axis factors still apply.

Tiles advance vertically within each column. Each successful tile emits a pipe sync, texture address, load block and clipped texture rectangle. The original skips drawing only for address `0x80000000`. A zero address still emits commands and remains zero when the renderer advances within the resource. The function always finishes with a pipe sync and returns the advanced cursor.

The current byte count determines whether the **next** tile uses the same resource. At 4,096 bytes the renderer advances the resource ID. At 4,097 it keeps the current resource for another tile, even when subtracting the stride brings the count below the threshold. Reuse can cross a column boundary. The independent test model counts tiles left in the block, including the final partial tile.

## Calls and compiler evidence

All 23 direct calls in the retail image were inspected. The call and its surrounding 11-word window already match at 14 sites in five functions.

| Caller | Matching sites | Retail-only sites |
| --- | ---: | ---: |
| `func_151EC1F0` | 3 | 0 |
| `func_151EC3E8` | 1 | 0 |
| `func_151EC648` | 7 | 0 |
| `func_151ED09C` | 2 | 0 |
| `func_151EEBE8` | 1 | 0 |
| `func_15043384` | 0 | 2 |
| `func_151EB06C` | 0 | 3 |
| `func_151EBB50` | 0 | 4 |

The first compile produced 314 words. Clearing the reuse flag on resource advance recovered the loop structure. Scaling X and Y separately before centering recovered the instruction order. The existing IDO profile emitted the original 200-byte frame. A local descriptor pointer increased it to 208 bytes, so the source retains explicit casts.

All eight relocations were checked. Fifteen GNU links cover five placements, accounting for the compact object's local `func_151ED29C` offset before padding. Both outgoing helpers match. The raw, post-processed and padded object comparisons found no changes outside this function and no shared constant-pool changes.

## Verification

- `tools/tests/test_game_image_grid.py` executes the renderer and tile helper together against an independent command model. The original MIPS and native SDK32 C each passed 360 cases. The fixture supplies controlled responses for `func_1510D0EC`. Cases include nonpositive counts, negative positions, clipping, nonuniform scaling, packed loads, a missing texture, a zero pointer and the 4 KiB boundary. These tests cover finite inputs and the four supported texture sizes.
- Isolated and installed runs each passed 130 focused tests and detected 12 deliberate mutations. Both tools checks passed. 11,370 prior helper and test fingerprints were verified. The standalone tools checkout retained its edits.
- Ordinary production Make recompiled one source. The subsequent dry run required no compilations. The complete production ELF matched the private build and independent prediction. All 918 changed bytes were accounted for, including 916 code bytes and 2 symbol-size bytes. The ELF size and symbol order stayed fixed. All 1,454 other objects, 5,947 other named functions, 189,088 protected bytes in 720 owners, conversion rows and 57,542 other patch rows stayed fixed.
- The scoped graph refresh retains 110,500 previous node IDs and all 33 interior annotations. It distinguishes live calls from retail-only sites. The sampled PC recompilation source contains empty bodies for this routine, its eight callers and both helpers. Active PC build provenance remains unverified. Host source, Release output and saves were untouched. No gameplay or hardware validation was performed.

## Progress and next target

The production recount gives **5,063 / 5,527 (91.60%)** overall and **4,390 / 4,854 (90.44%)** in Game. Init remains 492 / 492 and Debugger 181 / 181. With zero address drift and 464 differences, **188** more matches reach 5,251.

Next recover `func_151EBB50` in the same file. Its placeholder differs in 388 of 394 words. The exact dispatcher `func_151E8620` calls it indirectly through `D_8008FFC0[11]` at `0x151E8654`. The pointer at `0x8008FFEC` matches ROM offset `0x234AAC`. The callback accepts and returns a display-list pointer. All 25 outgoing retail sites lead to five exact helpers, including four calls to this renderer. No credit was taken for the callback.

| Local artifact | SHA-256 |
| --- | --- |
| Production ELF | `a7569c8d002c7c053ae7e300c5d8842948e2bf0668ee35a67c6ebdee6c8ea294` |
| Private evidence archive | `1dd0082278927732eae2a953b4a2a84819239ff59d3e4cd5e38663661faf530f` |
