# Paired animation timer - 2027-01-02

[updatePairedAnimationTimer](../../conker/src/game/generated_AB760.c#L20)
(func_1507E2B0) reads the remaining byte into ticks and the signed frame
delta into delta before comparing them. Negative deltas still use signed
comparison and unsigned subtraction. The caller in this file updates the
paired actor states.

Following [Note 5468](5468-game-init-comparison-screen-20270102.md),
the 13-difference experiment held in the full file but moved a constant
into a different instruction slot. Instead, the explicit timer locals
produce the retail gate register at offsets 0x20 and 0x24. The branch
at 0xAC now reads that register too. Its displacement still needs a guard
because the fitter moves one state constant. Eight of ten rows remain.
The other 14 raw functions and complete fitted object are unchanged.

The [timer check](../../scripts/verify-paired-animation-timer.py) compares
4,096 seeded linked MIPS cases with native C at O0, O2 and O3. It checks
actor bytes and random call counts with a stubbed draw, including early
returns, byte wrap and signed delta extremes. The pointer field is
normalized for native width. This does not test live animation playback.

The private link reproduced the ELF and binary. Targeted production Make
preserved all 1,475 object hashes, ELF, map, binary and progress CSV.
All 5,919 converted functions matched. The 67,108,864-byte US ROM retained
SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a.
