# Game player Z flag callback

[updatePlayerZFlag](../../conker/src/game/generated_11FF10.c#L337) (`func_150F33B0`) now emits all 18 words and two relocation sites directly. This retires both guard rows from [Note 4439](4439-game-player-z-flag-20261227.md).

The callback clears bit zero of the byte at offset 0x4F below Z = -2000 and sets it otherwise. Equality and unordered comparisons take the set path. An explicit clear mask and a low-byte mask on the set path let IDO assign the clear result to t8 while keeping the branch delay load in t0.

## Verification

Run `python3 -B scripts/verify-player-z-flag.py` after building. The verifier requires zero rows, compares both unbound relocations with production, binds D_800DBFF0 and checks all 72 bytes against the ELF and US reference. It also checks the callback pointer at 0x22DB40. The dispatcher was not executed.

- Private and installed tests each passed 1,792 cases per MIPS stream, covering every flag byte at seven Z values including both adjacent floats, infinities and NaN. Neighboring bytes remained unchanged.
- SDK32 native tests passed 1,280 cases per optimization level at -O0, -O2 and -O3. Three deliberate changes to the threshold and masks were detected. No gameplay or hardware tests ran.

Focused Make preserved the complete 12-function object, all 1,475 object hashes, ELF, map, binary and progress CSV. Existing duplicate recipe warnings remain. All 5,919 linked C functions match without drift. The assembly audit retained 132 entries. The reconstructed 67,108,864-byte US ROM matched SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a.

86,687 guard rows remain across 997 Game, 57 Init and one Debugger function.
