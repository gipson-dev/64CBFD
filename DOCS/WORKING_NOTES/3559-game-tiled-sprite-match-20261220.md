# Tiled sprite renderer

The [column-index draft](3520-game-tiled-sprite-last-column-20261220.md) now replaces the stub in `generated_C1D70.c`. It scales tiled sprites around a center point, handles borders and reversed texture steps, and emits clipped rectangles after loading each tile. The first row and last column handle partial tiles. The single direct call at 0x15169C48 uses the existing typed interface.

## Compiler and schedule

IDO emits 421 words with a 344-byte frame. After binding the single texture-loader call at word 270, 202 words match directly. The ledger checks 199 compiler words and emits one additional instruction. At the loop edge the incremented column moves to v0 before the branch. The final 20 words then match without changes. The model in `tools/tests/game_tiled_sprite_1509629c_schedule.py` derives the entire 422-word result independently of the ledger and ROM, including texture and flag lifetimes, division scheduling, descriptor stores and loop spills.

## Verification

Run `python3 -B -m unittest tools.tests.test_game_tiled_sprite_1509629c_owner tools.tests.test_game_tiled_sprite_1509629c_integration tools.tests.test_game_tiled_sprite_1509629c_link` with the US inputs, IDO, Unicorn and 32-bit compiler available. Both raw drafts passed 4,096 guest cases each, native -O0 and -O2, mutation checks and the [callback tests](3518-game-tiled-sprite-caller-and-link-20261220.md). The link tests cover both raw variants and the production schedule. Visual gameplay remains untested.

The predicted image, isolated Make and production agree at ELF SHA-256 `3a087f276152a35ee6798cf8640fbf83fcf56280bab4afc15c2781a9723cdc3a`. No symbol moves were needed. All 18 owner neighbors, 5,925 other linked functions, 1,454 other objects and 189,088 protected bytes were preserved.
