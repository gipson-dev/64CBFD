# Queued text and icon renderer

`func_15043384` in `game_70200.c` now consumes the producer's TextLine queue and returns the updated display-list cursor. The renderer handles actor projection, alignment, shadows and animated icons. It releases entries after saving each next pointer and resets the queue and style defaults. The null cursor path resets state without drawing. The caller declarations in `game_45B80.c` now use Gfx pointers. The three call sites at 0x15018C58, 0x15019F08 and 0x15042D60 match the US image.

IDO emits a 232-byte frame and 415 words. Of those, 314 match directly after binding. The remaining 101 use expected-word guards. The independent schedule model reproduces the complete 1,660-byte US slot at file offset 0x70834 from the bound compiler output. The icon at index 25 uses the existing table. The tick address is materialized twice in the retail schedule.

Run `python3 -B -m unittest tools.tests.test_game_text_queue_15043384` from the repo root with the US inputs, IDO, Unicorn and 32-bit host compiler available. The tests compare raw guest execution with retail in 179 cases, check native execution at -O0 and -O2 and detect seven native mutations. Helper stand-ins isolate the queue. Live text rendering and gameplay remain unverified. The separate host recompilation is unchanged.

The predicted image, isolated Make and production agree at ELF SHA-256 `bfeca56aae54b27044afad473dd38bf4d96940380ab141b01421dafaca9fd9ad`. The other 15 owner functions, all 5,925 other linked functions, 1,454 other objects including the caller and 189,088 protected bytes across 720 owners are preserved.
