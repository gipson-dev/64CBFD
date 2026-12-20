# Trail update and child emission study

2026-12-20 ? Production base `ca9bd1c7` ? Tools `56aa07f3`

The action table at 0x8008A284 points to `func_1519A9A4` at index zero (ROM 0x22ED44). The actor timer `func_15147740` selects it with flag 0x10 and action byte zero. This is the update side of the 40-byte ring drawn by [selector 12](3498-game-view-strip-guarded-match-20261220.md).

## Recovered behavior

The callback measures segments from the newest end, optionally lowers the distance limit after a trace, clips the final segment and advances the oldest index. Segment length at +0x1C drives both the fade at +0x20 and the wrapped floating texture coordinate at +0x24. When the emission accumulator exceeds one, the callback samples the strip, builds a child request, and copies 44 bytes of motion data only after successful allocation. The accumulator decreases even on failure. A profile callback can change the final midpoint notification gate.

## Evidence

Run `python3 -B -m unittest tools.tests.test_game_trail_update_1519a9a4_study.TrailUpdateStudy.test_owner` from the repository root under WSL. Run the same class's `test_z_dispatch` with Unicorn installed after compilation.

- IDO produced 709 words with a 528-byte frame. All 68 other functions retained their bytes and relative relocations. One earlier variant changed the neighboring `func_1519C56C` from 928 bytes to 912 and was rejected.
- The bound body matches 179 words at their retail offsets. The 19 direct calls have the original target order. Eight align at the original indices. The indirect callback aligns at word 644.
- 320 paired runs through the retail actor timer compared helper arguments, actor state, profile, ring points, child requests and motion copies. The tests use separate stack patterns, clobber volatile registers and verify saved registers. Cases include adjacent identical samples, both history sources, wrapped indices, clipped and unclipped trails, callback flag changes, repeated emissions and allocation failure.

## Remaining work

Inspect the zero comparison around retail words 138?144, opacity conversion around 219?255, and texture wrap calls at 273 and 296. The candidate calls the wrapper at 269 and 292. Check the interpolation fallback when accumulated floating distances fall short of the requested fraction. Prove the reachable input bounds before adopting the C. The request field at +0x40 retains its opaque 0x40CC05E1 value.

Helpers were simulated. Independent native, path, full-image and production checks remain open. No guards or production credit were added. The count remains 5,420 / 5,512 with 92 Game differences.
