# Actor matrix query matches without guards - 2026-12-24

The actor matrix query in `generated_1D0840.c` now matches all 26 words after relocation. Indexing a matrix byte array with the unsigned selector times 64 gives IDO the retail addition order at +0x50, removing the guard from [Note 392](392-game-actor-target-transform-match-20260928.md). The null matrix test, low-nibble exclusion and 24-byte frame are unchanged.

The local declaration of `func_15143134` now matches its definition in `game_16EE20.c`. Both the query and `func_151A4A38` pass the matrix pointer directly. The emitter's compiler output and existing guards are unchanged. The complete compact text differs at one instruction in the query, with unchanged symbols and relocations.

## Verification

Run `python3 -B scripts/verify-actor-matrix-query.py` using the US inputs and SDK32 compiler.

- The three direct calls are at 0x151A3570, 0x151A3850 and 0x151A389C. The owner request passed 192 connected cases per stream and the ring emitter passed 103 connected cases spanning both calls.
- The native harness passed 1,024 inputs per function at -O0, -O2 and -O3 with LTO. It checked all 256 indices, null and excluded paths, and both outputs using a controlled transform provider. Both wrong-stride variants failed as expected. This does not establish gameplay behavior.
- Make rebuilt generated_1D0840.c once. All 1,475 object hashes, the linked ELF, map, extracted binary, progress files and 189,088 protected Game data bytes remained unchanged. A follow-up dry run was current.
- All 541 original slots were verified with 136 retained assembly slots. The 5,915 linked C functions remain exact. The 67,108,864-byte US ROM passed direct comparison and SHA-1 `4cbadd3c4e0729dec46af64ad018050eada4f47a`. There are 97,227 word guards across 1,701 functions and 4,214 guard-free functions (71.24% of 5,915).
