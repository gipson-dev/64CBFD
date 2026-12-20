# Selector 12 view-facing strip study

2026-12-20 ? Production base `65929c19` ? Tools `3268d25a`

The retail dispatcher `func_15147C4C` selects `func_1519B4B8` through the word at `0x8008A2D4`. The C candidate lives in `tools/tests/test_game_view_strip_1519b4b8_study.py`. Production still has the stub in `generated_1C2C60.c`. The count remains 5,419 / 5,512 with 93 Game differences.

## Evidence

Run `python3 -B -m unittest tools.tests.test_game_view_strip_1519b4b8_study.ViewStripStudy.test_owner` from the repository root under WSL. Then run the same module's `test_z_dispatch` with Unicorn installed.

- IDO compiled the complete owner with the 40-byte ring record fields at +0x18 (width), +0x20 (opacity) and +0x24 (floating U). All 68 neighboring functions passed the control comparison.
- Both frames use 312 bytes. The candidate emits 597 of the required 601 words in length, with 152 equal at the same offsets after binding. The first seven calls align at word indices 100, 114, 121, 140, 147, 151 and 164. The copy call lands at 526 instead of 530.
- 288 paired MIPS runs entered through the retail dispatcher with simulated helpers. They compared arguments, display lists, vertex buffers, sample memory and return cursors across four views, flag suppression, visibility results, allocation failure, both history sources and degenerate geometry. A fractional drop from 10.75 to 10.25 duplicates a pair despite equal truncated coordinates. The original U becomes 0x800A and the copy keeps 10.

## Next comparison

Inspect the two normalizations before changing the seam. The first floating branch is at 270 versus retail 271 and the second at 407 versus 410. Retail stores the first squared magnitude at stack offsets 136 and 228 and feeds the square root directly from the register. IDO stores and reloads at 220. Compare lifetime and zero-vector scheduling in both blocks. Require the complete slot, path equivalence, independent validation and whole-image checks before adoption. No production guards were added.
