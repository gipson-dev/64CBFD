# HUD dispatcher · 2026-12-16

[`func_1508FD38`](../../conker/src/game_BC510.c) now matches all 238 words at US ROM offsets `0xBD1E8` through `0xBD59F`. The old zero-return placeholder differed in 229 words. The new C uses the original SDK graphics macros and needs no word patches. The unscaled coordinate loop uses a `do … while` so IDO schedules the first halfword store ahead of the next three additions.

## Cursor flow

- The [frame driver](../../conker/src/game_45B80.c) passes a `Gfx *` at `0x15019B68`. Its declaration and call now use that type directly. The rebuilt caller object remains byte-identical.
- Mode `0x1D` returns immediately. Otherwise the dispatcher emits perspective normalization and the projection matrix. Its local declarations agree with [the perspective setup](../../conker/src/game_44A90.c) and the ROM's unsigned halfword load. The shared header still has a byte declaration for `D_800D2454`.
- The alternate route calls `func_150918EC` and checks the buffer limit. The normal route optionally calls the [timer](3120-game-timer-display-match-20261216.md) at `0x1508FE20` before checking the early return. When enabled, the next pass builds 33 horizontal coordinates and the reciprocal texture step. The frame reserves space for 36 halfwords in this reconstruction. Only the first 33 are established by the loop.
- The dispatcher draws the motion pass or releases resource `0xB8` when appropriate. It passes the cursor through four final helpers. Both capacity checks accept an exactly full buffer. An overflow returns the incoming cursor and leaves previously written commands in memory.

## Verification

Both IDO recipes ran in the isolated build and ordinary production build. The 144-byte frame, 45 relocation sites, 17 neighboring slots and all 1,454 other objects verified. Independent assembly and C links agreed at five placements. The full production ELF matched the predicted image without exclusions. Of 745 changed bytes, 743 are instructions and 2 encode symbol size. All 189,088 protected data bytes across 720 owners matched. A subsequent dry run scheduled no compiles.

The [dispatcher test](../../tools/tests/test_game_hud_dispatch.py) covers 672 cases in the retail instruction interpreter and native 32-bit C at `-O0` and `-O2` with undefined-behavior traps. Both buffers, exact capacity, overflow, early exits, scaling, release and call order are covered. The first mutation run missed a strict-comparison change. Explicit equal-capacity cases now detect it. All 18 source mutations and seven image mutations were detected.

The interpreter visited 235 instructions. Index 110 is a likely delay slot whose initial comparison cannot succeed. At 163 and 232 the compiler duplicated instructions into taken delay slots and bypassed the original copies. The binary comparison covers all 238 words. Each final suite passed 210 tests. Both tool checks passed and 11,391 unchanged files were fingerprinted.

The helper calls use controlled returns in these tests. Four of nine providers match the linked ROM slots. Five remain placeholders, including the next target, `func_150911F4` at the call site `0x15090068`. The sampled host output still has empty stubs for the dispatcher, its caller and three sampled helpers. Its active build provenance remains unverified. No host code, Release artifacts or saves changed. In-game HUD behavior remains unverified.

## Checkpoint

Total **5,085 / 5,527 (92.00%)**, Game **4,412 / 4,854 (90.89%)**. Init and Debugger remain exact at 492 and 181. Zero address drift and 442 differences remain. Reaching 5,251 requires 166 additional matches.

- Production ELF SHA-256 `06709856e10dba3adcb1673f446fc8d8a50630c3b948b20f4ad22d990629d8df`
- Private verification archive SHA-256 `29a3c223afc87ba78208898e051bab37a6d3e900123df5bb10639f1bd2907a98`
