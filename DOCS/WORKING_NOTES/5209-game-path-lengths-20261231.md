# Cumulative path length scheduling - 2026-12-31

[initializeCumulativePathLengths](../../conker/src/game/generated_49D30.c#L1112)
(func_15020388) now computes the tangent before the quadratic term
and squares the Z delta before the Y delta. Those assignments are
independent. The expression dx + (dy + dz), sampling step and helper
calls retain their original order. An IDO-only label separates the Z
delta from the other two.

The parent commit a08e251fd had 158 guards. The new ledger has 136,
including 133 modifying rows and three relocation-only checks.
That leaves 180 of 316 words requiring no guard, up from 158.
[Note 3002](3002-game-cumulative-path-lengths-guarded-match-20261212.md)
documents the original recovery. The frame remains 352 bytes.

The main object retained its layout and 13 target relocations. All 55
other functions and the data sections compared equal across each
before/after compiler profile. The unused catchup copy of this function
shrank four bytes. Only func_1501E2F8 is selected from that profile.
The fitted owner matched the saved object byte for byte.

The private replay in conker/build/asm-5210-private used the path
lengths model and native harness with the linked coordinate helper.
All 480 guest cases passed with all 316 retail instructions reached.
Each native profile (-O0, -O2 and -O3) passed 160 cases with three
calls per case. Eight deliberately incorrect variants were rejected.
Run `python3 -B scripts/verify-path-lengths.py` in WSL with a built
US image to independently check the raw IDO output, guards, literals,
relocations and fitted slot.

All 1,475 production object hashes, ELF, map, linked binary and progress
CSV were preserved. The reproduced 67,108,864-byte US ROM passed SHA-1
4cbadd3c4e0729dec46af64ad018050eada4f47a.
