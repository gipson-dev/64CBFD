# Paired attachment particle emitter

2026-12-17 · Game · N552 · `func_151B1B34`

## What changed

Replaced the zero-return stub in `conker/src/game/generated_1DD500.c` with a void callback taking the record pointer. The constructor `func_151B1AB0` copies a 12-byte payload to record offset 0x28. The dispatcher `func_15149264` calls slot 21 of `D_8008A4E8` through the pointer at 0x8008A53C. Its next instruction after the delay slot reads the lifetime and ignores the return value.

The callback adds a randomized time increment to the accumulator at record offset 0x30. A value of exactly one remains pending. Above one, a missing transform consumes each whole pending unit without submitting particles. Otherwise the callback transforms two local points once, using matrix offsets 0x800 and 0x640. Each emission picks one point, offsets it using the owner's heading and a random angle, then computes horizontal acceleration. A successful allocation receives a four-byte payload at offset 0xA8. Failed allocations still consume a unit.

## Byte comparison

The entire 286-word slot matches retail at ROM 0x1DEFE4 through 0x1DF45B. IDO emitted a 312-byte frame and 35 relocation sites. Of the 286 words, 283 already occupied their retail positions. Three checked entries move the vertical acceleration store before an independent flags load and mask setup at word indices 217–219. No words were added or omitted. Both padders agreed across 15 links at five placements. The build binds seven floats at `D_800AA300` and preserves all 58,720 prior guard rows.

All 15 neighboring slots stayed unchanged. Fourteen of the 16 slots now match. The two remaining differences are `func_151B0B88` and `func_151B118C`. All 15 direct calls in this callback resolve to six exact providers.

## Verification

- The raw and retail instruction streams each passed 856 cases. Each executed 282 words. Two divide-by-zero traps and two instructions on the unreachable second threshold-failure path were unvisited.
- The original dispatcher passed 384 cases per stream. Another 768 cases per stream executed both RNG routines and memcpy. Transform, vector and allocation behavior used controlled test doubles.
- The access-fault checks compared 810 pairs of prefixes. The negative controls caught 24 instruction changes and 10 C mutations. Native tests read only initialized descriptor fields and passed 121 cases each at `-O0`, `-O2` and `-O3`.
- The isolated and installed regression suites passed 435 tests each. The shared audit fingerprinted 11,465 unchanged helpers and fixtures.
- The independent link, predicted ELF, isolated Make and ordinary production build agree across the entire file. The 884 changed bytes comprise 882 code bytes and 2 symbol table bytes. All 1,454 other objects remained identical. No address drift or image growth occurred.
- The sampled host output contains a stub. The active host build's provenance remains unverified. No port files, Release build or saves changed. This check provides no gameplay or hardware validation.

Production ELF SHA-256 `ec88d91539ed4600f88c6b472ebea3935eb30d184b94a8896aa5f7684d138157`

Private verification archive SHA-256 `2c73b6466195136ba17f73c419499d1e271a73540d144b9ec239eca5d0be4f25`

## Progress

Total **5,150 / 5,527 (93.18%)** and Game **4,477 / 4,854 (92.23%)**. Init and Debugger remain complete. The 377 remaining differences are all in Game. Another 101 matches reach the 5,251 threshold for 95%.

Next investigate slot 19, `func_151B0B88`, in the same file. Preserve the slot 21 constant pool and all matched neighbors.
