# Multiplayer round standings replay

## Scope

The call at 0x1509ACC8 in `func_15099C14` enters `func_151E565C` without setting up arguments. The routine ranks players or teams, writes placements, and latches the end of a round. It also returns the completion flag. The US slot spans ROM [0x212B0C, 0x213414) and has SHA-256 `b0637338fb8f6a8e79c42b964e8e1b4e244988304f53e8249da459a82c7da495`.

Tools commit `77cfe5f6` keeps the draft in `tests/fixtures/round_151e565c_candidate.inc`. The production owner `conker/src/game/generated_20AE20.c` still contains its placeholder. The totals from [Note 3575](3575-game-mp3-side-information-match-20261220.md) stand.

## Replay

Run `python3 -B -m unittest tools.tests.test_game_round_151e565c` from the parent checkout on Linux with Unicorn, the private US image and 32-bit GCC support. To also test a compiled draft, run `python3 -B -m tools.tests.test_game_round_151e565c SOURCE BINARY TABLE` with the draft source, bound big-endian function bytes and its own 44-byte dispatch table rebased to the function entry.

For 512 seeded states, two consecutive calls per state agreed across US MIPS, the private IDO build and native C at -O0 and -O2 with undefined-behavior traps. The comparison covers the return, completion latch, eligibility byte, placement counter, winner, both 16-byte placement arrays and ordered helper arguments. Statistic queries and the coordinate setter use test doubles. This does not exercise the complete caller or gameplay.

## Initial layout

The private `y12` build has the right 578 words and 192-byte frame, with the score array at sp+0x5C. Only 111 words agree at their retail positions under the private binding. The three statistic calls land at words 289, 293 and 308 instead of 288, 292 and 306. Expressing six times the stat as (4x − x) × 2 aligned those calls but shortened the function to 574 words.

The US table at 0x800ABA38 selects words 339, 341, 343 and 350. The draft selects 341, 343, 345 and 351. Its compact .rodata addend is 0x80, whereas the owner base 0x800AB994 requires 0xA4. The private replay binds the table explicitly and uses the draft destinations. Resolve both the owner relocation and the destinations before testing the linked production image. Check the earlier switches in the same object as well.

## Isolated owner check

Tools commit `7a237432` supersedes the initial draft. From the checkout root run `python3 -B -m tools.experiments.game_round_151e565c` under Linux with the existing US build, IDO, MIPS binutils and the replay dependencies. It takes the compiler command from a Make dry run and builds a temporary copy of the owner. The patch list stays in the temporary directory.

Caching the rival count and remaining player count, expressing the weighted score as (4x − x) × 2, and selecting the mode 9 metric with a conditional expression aligned all four calls. A byte mask tracks the four teams. The 578-word draft has a 192-byte frame. Its 11 rebased dispatch entries match all 44 retail bytes. The isolated padder checks the compact relocations at words 334 and 336, binds them to `jtbl_800ABA38`, and removes the load's compact addend. All 59 neighbors retain their positions, bytes and relocations. The padded replay passed all 1,024 frames including native -O0 and -O2.

This version matched 133 of 578 bound words. IDO kept the player-count address in s5 and spilled the finish flag early.

## Player count and finish flag

Tools commit `183432d5` raises the isolated match to 237 of 578 words. The alternate placement loop uses the rival index. Expanding the four team checks with an explicit index lets IDO use s5 for −1 and s2 for the player count at words 34–35 and 443–444. The finish flag starts in a3 and spills to sp+0x9C at word 267 on the team path. The score calculation again uses a direct sixfold multiplier with the field 4 call sequenced before field 3.

The same owner check passed with all 59 neighbors unchanged, all four call positions aligned, the original 11 table entries and 1,024 matching replay frames. The updated check verifies those register assignments and the two additional player-count relocations at words 265 and 316.

There are 341 remaining word differences. Start with the end condition and race placement paths around words 79–151. At words 265 and 316 the count loads now address the right global directly but use t7 where retail uses t8. The team tie comparison at words 410–427 still reuses different score pointers. No production source or full image was changed.
