# Radial effect guard reduction

[Note 2467](2467-game-radial-effect-guarded-match-and-frame-provenance-20261115.md) recorded 11 guards for func_150C29F0. The native alias is emitRadialEffectAndResetTimer. An explicit low-byte mask recovers the initial angle store, compound assignment restores the multiply operand order, and a separate sender pointer preserves the late owner read. After computing the position, the routine reuses the radius local for the delta scale.

IDO now emits 128 of 132 words directly, with all 25 relocation sites intact. Two guards exchange the independent halfword stores at offsets 0x6C and 0x70. Two others move the private position pointer spill and reload from SP+0x84 to SP+0x20. The 136-byte frame and linked slot are unchanged. The function remains guarded.

## Verification

Run python3 -B scripts/verify-game-radial-effect-guards.py with the pinned tools. Fresh IDO, fitted and US streams passed 512 finite cases and 114 exceptional cases each. Both modeled NaN propagation rules now give the same observed packet for the raw and retail multiplies, including the two cases that differed in Note 2467. The fitted and retail streams agreed at 195 access boundaries. Raw private stack identity is outside that comparison.

The dispatcher passed 32 cases through D_8008A4C0[5]. Native SDK32 passed 512 finite cases and rejected eight incorrect variants at each of -O0, -O2 and -O3. The checks cover the 69 defined packet bytes and exclude three padding bytes. No live gameplay or physical hardware test.

All 17 neighboring functions retained their instructions and relative relocations. Independent padding and assembly reproduced the full fitted object. Focused Make preserved all 1,475 object hashes, ELF, map, binary and progress CSV. Existing duplicate recipe warnings remain. All 5,919 linked C functions match without drift. The retention audit passed for 132 assembly slots. The complete 67,108,864-byte US ROM matched SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a.

91,234 guard rows remain across 1,191 functions, including 1,132 Game, 58 Init and one Debugger function.
