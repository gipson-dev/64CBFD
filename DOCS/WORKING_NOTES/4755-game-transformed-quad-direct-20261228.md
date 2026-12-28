# Game transformed quad - 2026-12-28

[buildTransformedQuadVertices](../../conker/src/game/generated_FA360.c#L175)
(func_150CD59C, ROM 0xFAA4C to 0xFACA8 exclusive) now uses one pointer
per corner. The transform writes back into that corner before the routine
converts its three coordinates to vertex components and clears the flag.

The loop-local pointer lets IDO reuse s0 for the byte index after the
motion adjustment and keep the current corner in s1. The branch delay
slot now updates the index directly. All 151 words and five bindings
match with the original 216-byte frame. This retires the 48 guards from
[Note 4582](4582-game-transformed-quad-20261227.md). No guards remain
for any of the five functions in generated_FA360.c.

## Verification

Run python3 -B scripts/verify-transformed-quad.py in WSL after building.
With the frozen n385 inputs, add --symbolic to replay all eight paths.

- The verifier requires an empty guard list, raw and fitted object code
  equality, and the complete linked slot from the US image. All eight
  combinations of buffer availability, freshness and motion passed.
- Local replay of the transformed quad fixtures passed 1,884 guest cases
  across the original, raw and fitted streams. All 151 words ran. The
  26-word caller window at callback slot 17 passed 512 cases.
- SDK32 passed 998 vectors per profile at -O0, -O2 with LTO and -O3 with
  LTO. All 21 negative controls failed as expected. Trigonometric helpers
  were modeled. No live rendering test was run.
- The other four functions retained their raw code and bindings.
  Independent and production links reproduced the previous ELF. All
  1,475 fitted object hashes, 20,292 symbols, map, binary, progress CSV
  and full Make plan stayed identical.
- All 5,919 linked functions match without drift. The assembly inventory
  retained 132 entries. The complete 67,108,864-byte US ROM verified
  against SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a.
