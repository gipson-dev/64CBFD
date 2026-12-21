# Multiplayer round rankings

## Recovered behavior

The call at 0x1509ACC8 enters `func_151E565C` without arguments. The function returns the round completion flag and retains it for subsequent frames. It records eliminations, copies alternate race positions or ranks individual scores, and aggregates four sets of team statistics. Team ties use points and then the accumulated signed tie value. The two statistic calls for a player query field 4 before field 3.

## Match and limitations

[Note 3576](3576-game-round-rank-replay-20261220.md) covers the initial reconstruction and the direct IDO output. The 192-byte frame, four call positions and 11 switch targets agree before scheduling. With the switch bound, 237 of 578 words match directly. The result depends on 342 checked ledger rows, including the table binding. Tools commit `2ff8a432` derives them from the compact object's words and relocations. It shares the zero index across placement paths, schedules the winner store into the end test, rotates temporary registers, moves three spills, and changes when team score pointers are recomputed. The first mask test moves the following bit check into a likely branch delay slot.

Run `python3 -B -m tools.experiments.game_round_151e565c` with the built US checkout on Linux, IDO, MIPS binutils, Unicorn and 32-bit GCC. The check derives the guard list independently of the ledger, compares raw and scheduled MIPS and native -O0 and -O2 over 1,024 frames, and detects a changed completion return. Helper calls use test doubles. Live gameplay has not been tested.

## Production

All 2,312 bytes at ROM 0x212B0C match SHA-256 `b0637338fb8f6a8e79c42b964e8e1b4e244988304f53e8249da459a82c7da495`. The predicted, isolated Make and production ELF images agree at `ff9ef6116e2b57d8d9d4f5999c32dad10ce3fcbca51c965251537bb7a754ae4c`. All 59 neighboring functions, 5,922 other functions across the image, 1,454 other objects and 189,088 protected bytes were preserved. Two symbol metadata positions moved. The recount reports 5,465 / 5,511 with zero address drift and 46 remaining Game differences.
