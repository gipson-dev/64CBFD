# Game owner record - 2026-12-28

[createOwnerTrailRecord](../../conker/src/game/generated_1DD500.c#L240)
(func_151B09BC) now matches 107 of 115 words directly with all six
relocation sites intact. This reduces the 33 guards from
[Note 2530](2530-game-owner-effect-record-constructor-guarded-byte-match-20261117.md)
to eight. The remaining guards reorder the setup instructions at word
indices 60 through 65, 75 and 76. Four of these offsets are newly guarded.
The 224-byte frame and all 15 neighboring functions are unchanged.

Declaring the binding after the countdown restores its address at sp+0x34.
Reusing the later loop variable for the category puts the lookup in v1.
The loop runs from 3 through 10 and indexes rows 0 through 7. This keeps
the unrolled cursor at sp+0x68 and removes all clear-loop address fixes.

## Verification

The [installed verifier](../../scripts/verify-owner-record.py) checks
each guard and the complete instruction permutation against the fitted
object, linked ELF and US image. The 38-path comparison checks 244 stack
bytes without exchanging the binding and scratch locations. All three
streams passed 928 guest cases covering 114 reachable words and all 11
copy instructions. Each of three caller connections passed 104 cases
per stream. The first caller uses a window, with its preceding emitter
modeled. Native SDK32 passed 928 cases each at O0, O2 and O3 and rejected
nine mutations. Six unwritten payload bytes remain outside native credit.

Independent fitting and linking reproduced the previous object and ELF.
Production verified 1,475 objects, 20,292 symbols, 845 native names, 132
retained assembly entries and 5,919 linked matches. The complete
67,108,864-byte US ROM matches SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a.
