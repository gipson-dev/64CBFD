# Semicircle spray - 2027-01-02

[emitSemicircleSpray](../../conker/src/game/semicircle_spray.c#L34)
(func_1518CD20) now matches all 296 words with 23 relocations and no
guard rows. Moving flip into the emission loop restored the taken delay
slot, the halfword update order and the three exit displacements.
Building the routine separately gives its four floats offsets 0, 4, 8
and 12 at D_800A7450. Make checks the pool and all four relocation pairs
before combining the object with generated_1BA1D0. The ledger had 17
rows including the row that inserted the delay slot.

The [regression tests](../../tools/tests/test_game_semicircle_spray.py)
check both retail calls, the linked slot, literal bindings, branches and
zero guards. Replaying the fixtures from [Note 3223](3223-game-semicircle-spray-match-20261217.md)
covered 294 instructions across 96 guest cases. Only the two division
traps were skipped. All counts from 25 to 35 and allocation failures
were exercised. The same cases passed at O0, O2 and O3 on 32-bit native
builds, and six mutations were detected. Helpers were simulated.

The private link reproduced the ELF and binary. Targeted production Make
preserved all 1,475 object hashes, ELF, map, binary and progress CSV.
All 5,919 converted functions matched. The 67,108,864-byte US ROM retained
SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a.
