# Textured quad batch loop

[drawTexturedQuadBatches](../../conker/src/game/generated_1A89B0.c#L648)
(func_1517D7B0) processes up to four quads per batch. Moving the base
increment to the end of a while loop lets IDO reload the pass at word 397
and store the next base in the branch delay slot at word 400. The two
instructions access distinct stack slots. No other raw words changed.
The unsigned casts here and in buildPositionBillboards make the existing
comparison conversions explicit for the native compiler.

The compiler now matches 416 of 427 words directly. Eleven guards map
temporary registers in the final geometry mode and pipe sync commands.
The SDK macros remain in place. One lower-scoring expanded variant wrote
the first command word before advancing the display list pointer.

## Verification

- [The batch verifier](../../scripts/verify-quad-batches.py) compiles the
  owner using its Make settings and checks the loop tail, all 18 relocation
  bindings, the remaining register substitutions and the linked ROM slot.
- Private MIPS replay compared retail, previous raw, new raw and fitted
  code. Each ran 2,048 cases with stubbed helpers and the same inputs with
  original helpers. Both passes, both pages and zero to twelve quads were
  covered. The suite compared emitted commands and vertex flags.
- SDK32 tests checked 2,048 cases each at -O0 and -O2 with modeled helpers.
  Four mutations changed the expected output. These tests do not establish
  live visual behavior.
- The private fitted object, ELF and code image matched production.
- Targeted Make preserved all 1,475 object hashes, ELF, map, binary and
  progress CSV. All 5,919 linked routines match. The complete US ROM
  retained SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a.

Private evidence is in conker/build/asm-5421-private.
