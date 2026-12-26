# Group record activation directly from C

[Note 691](691-game-group-record-activator-match-20261002.md) recorded the guarded match for `func_150227BC` (`activateGroupRecords`). Starting the index and entry pointer together inside the nonempty group check schedules the row-offset subtraction before the branch and initializes the index in its delay slot. This removes the guards at 0x2C and 0x34. The code still reads the next entry and live count after each lookup.

Run `python3 -B scripts/verify-game-group-activation.py` with Unicorn available. All 35 words, five relocation sites and the 40-byte frame agree with the production slot. The other 56 raw functions retained their bytes and relative relocations. The linked bytes and caller instructions agree with the US image.

The guest test starts at the JAL and argument load at 0x1501EB7C in func_1501EA18. It runs 186 cases with two groups, counts 0 through 30, and a modeled lookup that can shrink or grow the group and replace the second entry. It checks call order, return, stack restoration and the full record buffer. Native SDK32 passed the same matrix at -O0, -O2 and -O3 and rejected two negative controls. The caller test covers the call and delay slot only. No live gameplay was tested.

Focused Make preserved all 1,475 object hashes, ELF, map, binary and progress CSV. Existing duplicate recipe warnings remain. All 5,919 linked C functions match without drift and 132 assembly slots remain. Independent verification matched the complete 67,108,864-byte US ROM with SHA-1 `4cbadd3c4e0729dec46af64ad018050eada4f47a`.

91,665 guard rows remain across 1,221 functions, including 1,160 Game, 59 Init and two Debugger routines.
