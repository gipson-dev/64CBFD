# 3090. Player overlay renderer

December 15, 2026 · `func_1507DB6C` · `conker/src/game_A9D90.c`

The former zero-return placeholder now matches all **184 words** directly from C, with no word guards. The 736-byte slot begins at ROM offset `0xAB01C` and covers guest addresses `[0x1507DB6C, 0x1507DE4C)`. It previously differed in 182 words.

## Cursor and transition behavior

`func_15019BB8` calls the renderer at `0x15019C84` when the player's bit is set in either `D_800D18A0` or `D_800D18A2`. [Note 3089](3089-game-player-status-resolution-match-20261215.md) covers the status update. The declaration and call in `game_45B80.c` now pass a `Gfx *` cursor and a signed player index. The returned cursor goes back to the caller's existing integer local. All 16 caller-unit functions stayed fixed before and after padding.

The renderer submits `D_80086B80`, resolves `D_D0F` at priority 3, loads a clamped 32×32 RGBA32 texture and sets the other mode. That takes nine commands.

- When the player's bit in `D_800D18A2` is set, sizes of four or more shrink by four. A smaller value clears the bit, calls `func_15181DC8(player)` followed by `func_1517EE40(0, 0, 0, 120, 0, player)` and returns after 72 bytes. A size of exactly four still draws this frame.
- Otherwise the size byte increases by four, wrapping before the cap at 60. For example, 255 becomes 3.
- The drawing path truncates each sum of opposite view bounds before doubling it. The view stride is `0x180`. The radius is the updated size plus four, and both texture steps use `0x20000 / (right - left)`. The rectangle takes three more commands, advancing the cursor by 96 bytes overall.

Computing the radius before loading the view and reusing the center locals for the far edges removed two extra moves. The compiled frame is 40 bytes. All 15 relocation sites passed five placements across 15 GNU links. The owner's 15 other functions stayed fixed through assembly processing and layout padding.

## Verification

- The guest fixture exercised 288 cases covering 180 instruction positions. Division trap and overflow checks account for the four unvisited positions. The complete slot was compared separately.
- The 32-bit native fixture initially crashed until its stack was realigned with `-mstackrealign`. It exercises all 2,048 combinations of four players, two directions and 256 size values. The isolated and installed runs each passed 88 tests and caught 14 deliberate mutations. The shared tooling check fingerprinted 11,359 unchanged helpers and fixtures.
- Ordinary production Make compiled each affected unit once. A second dry run scheduled zero compiler calls. The caller object and all other objects outside the renderer unit were unchanged, 1,454 in total.
- The complete ELF matched the independent prediction with zero exclusions. Of 560 changed bytes, 558 were renderer code and 2 were its symbol size. All 5,947 other named functions and 189,088 protected data bytes across 720 owners stayed fixed. Seven prediction controls detected incorrect changes.
- The five sampled host-port routines are still empty stubs. This check gives no host gameplay or hardware acceptance. No host build or save changes were needed.

Production ELF SHA-256 `2f8ee29286ecc358ba49afdf51e770b29ca66025ccb3fb4c81251aecec7ab6b2`

Private archive SHA-256 `ee1350124dd3181f753c68f32d147e5534cb4ad0ce1eea4f93f9758b6e5922d4`

## Recount and next step

Total **5,052 / 5,527 (91.41%)**, Game **4,379 / 4,854 (90.21%)**, Init **492 / 492**, Debugger **181 / 181**. Address drift is zero. Of the 475 remaining differences, 199 more matches reach 95%.

Next, inspect the three retail calls to `func_1509BBA0` in `game_C8950.c`. The call from `func_15019130` already matches. The other two come from `func_15007B3C`. The target differs in 165 of 168 words and has no new credit.
