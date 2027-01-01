# Actor texture rotation loop

[rotateActorTextureSection](../../conker/src/game_83300.c#L4599)
(func_15062E24) initializes both the actor pointer and index in the for
header. The coordinate-table check still gates the loop. Unlike moving
the index alone in [Note 4791](4791-game-texture-rotation-index-20261228.md),
this moves both table address calculations into their retail order.

Raw words 27 and 28 exchange independent additions to s5 and s0 together
with their low relocations. Word 28 now matches directly. Word 27 still
requires a register change. IDO matches 90 of 103 words. All 11 relocation
sites, the 96-byte frame and the rest of the raw text were checked.

## Verification

- [The regression check](../../scripts/verify-game-actor-texture-rotation.py)
  checks the raw register substitutions, relocation order and linked slot.
- The private replay adapted the earlier eight-byte frame comparison to
  equal frames. Retail, raw and fitted streams passed 1,008 isolated cases,
  224 with the original helper and 32 through the caller window. Memory,
  ordered accesses, helper calls, modeled FP state and saved registers
  agreed. Caller-saved v0, a0 and a1 can differ on raw return. A separate
  20-case comparison of old and new raw code included those registers.
- All 103 dispatcher words and 240 of 250 helper words ran. The tests
  used controlled sine and cosine results. They do not prove live gameplay
  or hardware FP behavior. SDK32 passed 576 cases per profile at -O0,
  -O2 and -O3 and rejected all seven behavioral mutations.
- The private fitted object, ELF and code image matched production.
- Targeted Make preserved all 1,475 object hashes, ELF, map, binary and
  progress CSV. All 5,919 linked routines match. The complete US ROM
  retained SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a.

Private evidence is in conker/build/asm-5419-private.
