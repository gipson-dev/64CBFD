# Sky tile batching

The sky renderer calls `func_15110CFC` at 0x151122E8. This completes the batcher left open in [Note 3362](3362-game-sky-face-renderer-guarded-match-20261219.md). Visibility comes from [the shared assembly routine](3363-game-sky-tile-visibility-restoration-20261219.md). For face 2 the alternate six tiles use the absolute asset symbol `D_1673` (5747) plus the column and row adjustment. The linker preserves the high and low relocations. A literal base ID had allowed IDO to fold the offset.

## Schedule and limits

IDO now emits 291 of 652 words directly, up from 181. The 368-byte frame and both helper call positions match. The other 361 words require checked adjustments. The independent schedule in `tools/tests/game_sky_batch_15110cfc_schedule.py` maps stack slots and registers, reorders coordinate stores and tile arithmetic, updates branch distances and coalesces a fourth-vertex pointer copy. The free slot repeats the pixel position load in a delay slot. The model derives the result without reading the retail image or the patch ledger. A future unguarded match still requires compiler work.

## Verification

Run `python3 -B -m unittest tools.tests.test_game_sky_batch_15110cfc` with the US image, production ELF, IDO, Unicorn and 32-bit GCC. The test drives the renderer with controlled helpers for 128 cases. Both native optimization levels reproduced the 1,518,192-byte reference trace after normalizing pointers and byte order. Changes to seam width and the alternate texture ID were detected.

An additional 512 dispatcher runs with the linked visibility routine and controlled matrices agreed on calls, vertices, display lists and cursor. They included 80,496 visibility calls and 17,601 texture requests. The caller supplies lowercase axes and positive tile sizes. Live visuals and the separate PC port remain untested.

The independent prediction, isolated build and production ELF agree at SHA-256 `d58b5e32e7a6612e7117fb144217f80820b5d50f8d86e3c2d2be638c58aa79a4`. All 33 other functions in the object, 5,922 other linked function bodies, 1,454 other objects and 189,088 protected bytes stayed unchanged. The image audit accounted for three symbol metadata moves.
