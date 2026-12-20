# Actor dimension linkage and output aliasing - 2026-12-20

Tools `3a2b6131` adds two checks for the [130-word direct match](3513-game-dimension-early-exits-20261220.md). Production stays at `11ebfd24` for the game code. No new match credit.

## Private link

Under WSL, run `python3 -B -m unittest tools.tests.test_game_dimension_link_1507c3e0` from the repo root with production objects available. The test builds only the disposable generated_A9260 owner with `RETAIL_RODATA_SYMBOL=jtbl_8009B4A0_game`. There are no guard rows for this function. The linker uses the existing three tables with byte offsets 0, 280 and 468. Their 488 bytes match retail. All four other owner functions match the production object.

The linked draft matches the separately bound SHA-256 from the IDO test, including the 12 relocation sites. The body occupies 1,268 bytes followed by 12 zero bytes. In the trial ELF the only differences outside the slot were the function size change from 1,240 to 1,268 and the exchange of two absolute symbol records and names, D_800DBE3C and D_800D213C. Both names retain their original values. The test reconstructs those metadata changes and checks every file byte. All 189,088 protected data bytes across 720 owners passed.

## Caller and stores

Run DimensionLayout.test_retail_switch_tables before DimensionLayout.test_z_guest_outputs in tools.tests.test_game_dimension_switch_1507c3e0_study. The latter needs Unicorn. With a scaled attachment the three results truncate to 191, 90 and 360. A short MIPS caller supplies every combination of NULL or three halfword destinations. All 64 combinations per implementation preserved the order, width and value of each write and the final shared output. The caller also verified sp, ra and both halves of the saved f20 pair. Two in-memory controls separately suppressed the retail restore at word 313 and redirected the base store at word 304 by two bytes. Each failed its intended assertion.

The draft preserves f20 by leaving it untouched. Retail saves, uses and restores it. The compiler register lifetime and the remaining 187 word differences are unresolved. The isolated link verifies the draft against its independently bound bytes. Retail code matching remains open.
