# Body and facing turns

Both leaf routines in game_83300.c compile directly to their retail words with two relocations each for D_800CC264. The existing guard table is unchanged.

## Body turn

func_15059B54 takes the actor and a 16-bit limit. The assembly caller at 0x15053EB4 supplies 0x300. The scripted movement caller at 0x15057D5C loads its computed limit. The 76-word routine returns the high byte of the original error, even when the turn is locked or acceleration changes the step. It updates the movement heading at 0x76 and signed step stored at 0x1EC when flag bit zero is clear. Reading the heading directly in the update expressions recovered the retail register allocation.

## Facing turn

func_150599C8 takes the actor, a byte rate and a 16-bit target. The 99-word routine uses the fractional rate at 0x1E8 and returns the high byte of the error after acceleration limiting but before rate limiting. It only writes the facing angle at 0x7A when the lock is clear and the counter at 0x80 is nonzero. Both routines use a 16-bit one's complement for negative deltas. A delta of -1 therefore has magnitude zero.

The retail calls are at 0x1504ED60, 0x1504F25C, 0x15056658, 0x1505805C, 0x150582FC, 0x1505887C, 0x150C37F8, 0x150E0CD4 and 0x150F3B1C. The caller in game_EF410.c now has a byte return and byte rate declaration. Its object and protected literal pool remain unchanged. Aligned ROM scans found no pointers to either routine.

## Verification

The MIPS harness entered all 11 call sites with prepared registers and stack arguments and executed their actual delay slots. Across 2,304 cases per routine it compared the entire 512-byte actor fixture and return value against an independent integer model. Retail, raw and padded code matched. Cases covered wraparound, signed bounds, the lock, disabled facing, zero acceleration and extreme tick values. Native 32-bit -O0 and -O2 runs matched all 4,608 retail cases and detected mutations to negative magnitude, the returned body error and the facing gate. Full gameplay remains untested.

All 1,475 production objects, ELF, map, decompressed image and 189,088 protected data bytes remained identical. Only these two functions changed language in the progress data. All 5,842 converted functions match without drift. Independent US ROM verification matched 67,108,864 bytes with SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a.

All 541 original slots are accounted for. The remaining 209 assembly functions occupy 169,620 bytes with 72 frames for review.
