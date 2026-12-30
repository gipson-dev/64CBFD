# Game edge emitter direct match

[emitOwnerEdgeParticles](../../conker/src/game/generated_DDB60.c#L238)
is `func_150B0D20`, the type 88 callback in [Note 3182](3182-game-edge-particle-emitter-match-20261217.md).

The first emission test now reads `state->value` through the existing
payload pointer. With that change alone IDO assigned the payload to s2,
moving both vector pointers. IDO folds a jump after the random draw and
keeps the payload in s4. Word 87 now loads the accumulator at 8(s4)
directly. This removes the final guard at +0x15C.

## Verification

- The [regression](../../tools/tests/test_game_edge_particle_emitter.py)
  uses the current Make recipe to compile the source before padding.
  It checks the nine float literals, 41 relocation sites, all 242 raw
  words and the linked 976-byte slot including two alignment words.
  It also checks the type 88 table entry, dispatcher and constructor.
- All 889 guest cases passed. They cover 241 of 242 instruction addresses.
  The native SDK32 harness checks 126 cases at each of -O0, -O2 and -O3
  with simulated helpers. These tests do not establish live gameplay.
- All five neighboring functions, the padded owner and the private ELF
  matched the baseline. Focused Make preserved all 1,475 object hashes,
  ELF, binary, map and progress CSV. The complete 67,108,864-byte US ROM
  retained SHA-1 `4cbadd3c4e0729dec46af64ad018050eada4f47a`.
- The sibling PC port uses separate generated code. No port or Release
  files changed.
