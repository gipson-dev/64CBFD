# Resource slot initialization matches directly

[initializeResourceSlots](../../conker/src/game_36680.c#L608)
(`func_1500AC14`) now uses one index across the 15 slots, presets,
enable flags and output dimension pairs. IDO derives the three pointer
increments. All 92 words and 11 relocations match before padding.
The 104-byte frame puts the loader's size output 12 bytes below the
incoming stack pointer. No guard entries remain for the function.

Preset 255 skips loading. Preset 59 forces a load even if the slot is
disabled. Using the indexed field in that comparison keeps the ID
available after the call. Substituting the cached ID there shortened
the routine by a word. The loader receives the ID as an unsigned word.
Reading the descriptor after the call preserves provider updates.

Run `python3 -B scripts/verify-resource-slot-initializer.py` with a US build.
The [verifier](../../scripts/verify-resource-slot-initializer.py) checks
the ledger, raw bytes and relocations, linked ELF, US image and startup
call at 0x1500E574. Private replay passed 384 normal cases and 150 forced
zero-divisor cases with matching ordered memory accesses. The 32-bit
native harness passed 384 cases per profile at -O0, -O2 and -O3. It
uses a synthetic provider and excludes zero divisors. Tools commit
`9fcbc4c5` adapts all ten mutation checks to the indexed source while
preserving the earlier pointer-based tests. All ten mutations were caught.

The other 81 functions in the compilation unit retained their raw bytes
and references. The adjacent channel preset verifier also passed.
The fitted object, all 1,475 object hashes, ELF, map, binary and progress
matched the baseline. All 5,919 linked functions matched with zero drift.
The 67,108,864-byte US ROM retained SHA-1
`4cbadd3c4e0729dec46af64ad018050eada4f47a`.
