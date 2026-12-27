# Actor category flags

updateActorCategoryFlags (func_15039CC8) now emits 128 of 130 words directly after relocation. Initializing the index before the channel cursor restores the index and cursor registers. Looking up the type list before its count restores the registers used by the unrolled scan and both upper address loads. All eight relocation entries agree with the production object. The only remaining difference exchanges the independent level (40) and index (0) initializations at offsets 0x3C and 0x40.

The [original recovery](2755-game-actor-category-flags-guarded-byte-match-20261129.md) describes the descriptor fields and the actor flag conditions. The category snapshot precedes descriptor writes, while the type comparison still reloads the actor field afterward. This distinction matters when descriptor storage overlaps the actor.

## Verification

Run `python3 -B scripts/verify-actor-category-flags.py` from the repository root after building. The [verifier](../../scripts/verify-actor-category-flags.py) compiles the owner with the Make command, checks the two remaining offsets and reads the caller and 24 type lists from the US image. It compares the raw, padded and retail routines with the existing actor oracle.

- The 2,408 guest cases included 134 through the caller. All 11 caller words and 126 reachable routine words ran. Indices 66, 73, 80 and 122 remained unreachable. Final registers, memory, helper calls, ordered accesses and floating-point state agreed across the three streams.
- The SDK32 native harness passed 2,288 cases at each of three optimization levels with four rounding modes, LTO and trapping UBSan. It detected 12 behavior mutations and two ABI controls. The native corpus excludes nonfinite velocities and the pointer-byte alias case. No gameplay or hardware tests ran.
- The private object including 18 neighbors and independently linked ELF were byte-identical to the baseline. Production Make preserved all 1,475 object hashes, ELF, map, binary and progress CSV. Existing duplicate recipe warnings remain.
- All 5,919 linked functions matched without drift. The inventory retained 132 assembly slots. The full 67,108,864-byte US ROM matched SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a.

Removing 24 guards leaves 90,142 rows across 1,077 Game, 57 Init and one Debugger function. The routine remains guarded.
