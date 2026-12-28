# Game owner position effect direct match

[createOwnerPositionEffect](../../conker/src/game/owner_position_effect.c#L6) (func_150F802C) now matches all 100 instructions directly. The remaining 23 guards from [Note 4485](4485-game-owner-position-schedule-20261227.md) are gone.

Retail uses the single-precision value 0x3CA3D70B for both extents. Initializing a local with that value lets IDO load it during the prologue. The function snapshots all three coordinates before clearing the tail and writes the two unit scales before the extents. The 200-byte frame is unchanged.

Adding this constant to the shared source shifted literal offsets in three neighboring routines. A separate translation unit gives the constant its own pool at D_800A1BDC using the existing Makefile literal-object rule. The descriptor layout remains shared through game/owner_position_effect.h. All 16 other functions retained their raw bytes and relocations.

## Verification

- Run `python3 -B scripts/verify-150c01dc-impact.py` after building. This checks the literal against the US image, six relocations, all words and zero guard rows. Both verify-moving-trail.py and verify-trail-samples.py also passed. The latter reported word 188 unvisited in the neighboring trail routine.
- The Note 2701 guest oracle covered all 100 instructions across 496 cases. The bounded caller replay passed 532 cases with 512 child calls. The SDK32 fixture from Note 4485 passed 2,048 cases per profile at -O0, -O2 and -O3 with LTO using the new function body. No live gameplay claim is made.
- The fitted object matched the previous build byte for byte. All 1,475 production object hashes, ELF bytes and 20,292 symbols, map, binary and progress CSV stayed identical. Existing pointer and duplicate recipe warnings remain. All 5,919 linked C functions match without drift, 132 assembly entries remain, and the 67,108,864-byte US ROM matched SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a.

84,152 guard rows remain across 939 Game, 56 Init and one Debugger function.
