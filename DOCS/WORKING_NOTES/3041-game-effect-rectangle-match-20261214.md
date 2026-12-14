# 3041. Clipped texture rectangles for effect kinds 87 and 93

14 December 2026 | Game | N401 | `func_15154D80`

[generated_17CAF0.c](../../conker/src/game/generated_17CAF0.c) now draws the effect in the 1,804-byte slot from `0x15154D80` up to `0x1515548C` (ROM offsets `0x182230` through `0x18293B`). The three-word placeholder differed at 435 words. The C body matches all 451 words directly with a 240-byte frame. This closes the outstanding draw callback from [Note 1996](1996-effect-actor-update-direct-match-20261102.md) and [Note 3040](3040-game-point-selector-match-20261214.md).

## How the renderer is called

The original image has two aligned pointers to this function and no aligned direct calls. Both pointers are draw fields in the 52-byte descriptor table at `D_8008B4A8`. Each complete entry matches the original image. Both pair the draw function with the 60-word update callback `func_15154C90`.

| Kind | Draw field | ROM offset | Mode |
| --- | --- | --- | --- |
| 87 | `0x8008C65C` | `0x23111C` | 1 |
| 93 | `0x8008C794` | `0x231254` | 1 |

The [list renderer](../../conker/src/game_1944C0.c) `func_151674F8` matches all 348 words. Its mode-one call at `0x151677F8` passes the display-list cursor, node and signed 16-bit view. The delay slot saves the next node. The callback returns the updated cursor. The other indirect call at `0x151678B0` serves a different mode.

## Draw behavior

The callback saves the current 384-byte viewport address before the visibility checks. It returns the original cursor if the requested view does not match, the global hide mode applies, or the view-specific channel fails its state or progress check. [The channel helpers](../../conker/src/game/generated_1AC2F0.c) test for floating-point zero and compare progress with 200. The first failure short-circuits the second query. The caller supplies a view from 0 through 3.

Texture index `0xFF` skips binding. The draw still reads the dimensions from that row. The [graphics helpers](../../conker/src/game_16EE20.c) share a sync byte. The callback passes the two signed color modes in full o32 argument words and each provider consumes the low byte. The first color result feeds primitive color and the second feeds environment color.

The viewport transforms the center and half extents into quarter-pixel bounds. The span includes both endpoints. An optional multiplier can zero either axis, in which case the corresponding texture step is zero. Each flip starts at the last texel and reverses that step. The optional offsets precede clipping. The SDK macro `gSPScisTextureRectangle` writes the rectangle and two half commands, advancing the cursor by three Gfx records.

Loading the texture height after the bounds recovered the floating-point schedule. Keeping `G_TF_BILERP` and `G_TC_FILT` explicit and reading both words from the same render-mode row resolved the final six register differences. The existing compiler flags, padding rules and all 450 earlier guard rows for the file remain unchanged.

## Verification

- The actual five-stage recipe and both padders agree with the object built by substituting the original assembly. All 40 neighbors are unchanged. The ten calls and seven address pairs match all 24 relocations. Fifteen independent GNU links covered five layouts. Negative checks detected ten wrong calls, fourteen split references and seven wrong pairs. Each texture-table pair is checked separately because a later low half could otherwise consume two pending high halves.
- The original, raw compiled and padded programs each ran 305 profiles directly and through the mode-one dispatcher window, totaling 1,830 executions. The two original visibility helpers ran as guest code. Eight graphics services used controlled replies and checked arguments, including signed color channels, changing sync state and a late change to the texture index. The oracle checked all six output words, adjacent bytes and the returned cursor.
- The runs reached 443 of 451 instructions. The eight remaining instructions correct negative inputs to unsigned float conversions. Both inputs come from unsigned halfword loads. The checks also covered 831 interrupted executions and detected 15 changed instructions. These prefixes test guest memory access order.
- The SDK32 harness replayed 305 vectors against the C callback at each of `-O0`, `-O2` and `-O3`. All 915 entries passed with strict aliasing and trapping undefined-behavior checks. Twelve C mutations were rejected in each profile. The native harness calls the callback directly.
- Seven focused tests passed in both the embedded tools and a private overlay. The separate tools checkout retained its 358 file states. Both shared checks passed and 11,151 prior helpers and fixtures were fingerprinted. The unchanged broad suites reuse existing evidence.
- The independent original-substitution link, full predicted image, private Make build and ordinary production build agree with no excluded bytes. All 1,455 linked inputs were audited. The other 1,454 objects and 5,947 other named functions stayed fixed. The ELF changed by 1338 bytes, with 1337 in the function and 1 in the symbol size. There was no growth or symbol reordering. All 189,088 protected bytes across 720 owners and all conversion rows stayed fixed.

The sampled host scene source still contains an empty callback. Its active build provenance is unknown. The host, Release and saves were untouched. These checks cover the callback and dispatch window. Full game, hardware and visual behavior remain untested.

## Checkpoint

The production recount is **5,001 / 5,527 (90.48%)** overall and **4,328 / 4,854 (89.16%)** in Game. Init is 492 / 492 and Debugger is 181 / 181. Address drift is zero. Of the 526 remaining differences, **250** more exact functions reach 5,251 with the current denominator.

The focused test is `tools.tests.test_game_effect_rectangle_15154d80_match`. Its frozen inputs are under `conker/build/game-next-function-15154d80-n401-private`.

- Production ELF SHA-256 `64a482f3d4e9e8847e82cea8e366d619156901de022f3f5f6661d0a3cfee7ad4`
- Private evidence archive SHA-256 `6f13f813c8f876b1db1088d4973ec49f1a1a7b1e1d16be7e71bd7fa6d3483e7b`

## Next target

[generated_EB340.c](../../conker/src/game/generated_EB340.c) still has a zero-return placeholder for `func_150BE494`. Both images show 238 differences in 239 words. The original frame is 352 bytes. Start with the direct caller at ROM offset `0xAAD54`. The original function calls `func_1515080C` at `0x150BE608`. Recheck that setup against Note 3040. The candidate and outstanding private holds have no new credit.
