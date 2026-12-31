# Game floor impact returns

[func_1518AD20](../../conker/src/game/generated_1B81D0.c#L55) uses the
native alias `scatterFragmentsOnFloorImpact`. It spawns four to seven
fragments below the floor and submits an effect. The separate no-impact
exit preserves the original negated less-than test, including unordered
inputs. The palette index now has its own name.

[Note 3391](3391-game-floor-impact-match-20261219.md) recorded the
original 13 guards. IDO now emits words 22, 23 and 274 through 276
directly. The branch-likely delay slot supplies one on the no-impact path.
The impact path returns zero. Eight guards still schedule descriptor
initialization at words 24 through 26 and 32 through 36, including the
relocated high address of D_800A73D0. This leaves 283 direct words out
of 291 and does not change the number of guarded functions.

## Verification

Run `PYTHONPATH=. python3 -B scripts/verify-floor-impact.py` under WSL with
Unicorn available. The verifier supplies freshly compiled and relocated
instructions to the existing fragment test in place of its historical
second image. The raw and linked versions each pass 144 cases, including
the equality boundary and alternating successful and failed spawns.
The test also checks the callback pointer at ROM offset 0x22E3DC and
the complete retail slot at 0x1B81D0. SDK32 tests cover 192 cases at each
of -O0, -O2 and -O3, including a quiet NaN height.

All 1,475 production objects, ELF, map, binary and progress CSV retained
their previous hashes. The linked recount is 5,919/5,919 with zero drift.
US ROM SHA-1 is `4cbadd3c4e0729dec46af64ad018050eada4f47a`.
