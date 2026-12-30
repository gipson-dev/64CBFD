# Game attached effect direct match

[updateAttachedEffect](../../conker/src/game/generated_182C30.c#L86)
(`func_1515589C`) advances the effect timer, manages the child object
and positions it relative to the actor. [Note 2820](2820-game-attached-effect-updater-match-20261202.md)
documents the guarded recovery.

Declaring the actor state pointer first places the saved actor pointer
at sp+0x48. A folded jump after the last position store in state 1 keeps
the store ahead of the case exit. Sequencing the wave call and height
update in state 3 recovers the instruction order after the call.
IDO now emits all 280 words with the original 80-byte frame and 15
relocation sites. All 16 guards and two insertions are gone.

Run `python3 -B scripts/verify-attached-effect-update.py`. The
[verifier](../../scripts/verify-attached-effect-update.py) compares
raw compiler output and bindings to the guard-free fitted object and
checks the linked slot against retail. The guest oracle passed 2,028
cases and five original dispatcher cases. The live C body passed 2,028
cases at each of -O0, -O2 and -O3 and rejected six mutations.

The eight neighboring routines retained their raw bytes and bindings.
The private and production links reproduced the baseline ELF. All
1,475 production object hashes, the map, binary and progress CSV
remained unchanged. All 5,919 linked functions match with zero drift.
The 67,108,864-byte US ROM matches SHA-1
`4cbadd3c4e0729dec46af64ad018050eada4f47a`.
