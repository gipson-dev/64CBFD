# 3168. Kind-one particle emitter at func_150B1F90

2026-12-16

`func_150B1F90` now matches all 236 retail words. The previous zero-return stub differed in 221 words. All five function slots in `generated_DF260.c` now match, including the existing assembly routine. This adds one exact C function and leaves the conversion count unchanged.

| Section | Exact / converted | Address drift | Different |
| --- | ---: | ---: | ---: |
| Total | 5,132 / 5,527 (92.85%) | 0 | 395 |
| Game | 4,459 / 4,854 (91.86%) | 0 | 395 |
| Init | 492 / 492 | 0 | 0 |
| Debugger | 181 / 181 | 0 | 0 |

The 95% threshold is 5,251 exact functions. Another 119 matches are needed.

## Callback and packet behavior

`func_15149264` dispatches through `D_8008A4E8[73]` at `0x8008A60C`. The call at `0x151492B0` passes a `struct260 *` and ignores the result. The 45-word dispatcher and all 98 table entries match the US image.

The emitter starts at record offset `0x28`. Each update adds `(0.0786f + draw * 0.0346f) * D_800BE9A4` to its accumulator. Only values strictly above one emit particles. The function snapshots the position once, then varies the dimensions, offsets, flags, opacity, lifetime and extent for each emission. The lifetime is 126 through 203. Both extents use the same draw scaled by 503 and offset by 405.

The assembly of `func_150E8470` has the same ordered calls to the two random number generators, particle factory and copy routine. For slot 73, `func_15130280` receives kind 1, a 112-byte definition and a request for 16 extra bytes. A successful allocation receives the extra packet at offset `0xA8`. Either outcome consumes one unit from the accumulator.

## Byte match and verification

- The US code occupies `0xDF440` through `0xDF7EF`. IDO emitted 235 words with a 272-byte frame and 31 relocations. The Makefile binds the eight original floats at `D_8009F8E0`.
- Of the 235 words, 225 pass through unchanged. Ten guarded changes move independent address and floating-zero setup, adjust the branch and exchange two temporary registers before a flag merge. One hazard `nop` is inserted. No instruction is omitted. Both padding tools and the assembly reference agreed across 12 links at four placements.
- Raw and retail streams each passed 979 guest cases, 192 dispatcher cases and 1,728 cases using the original random number generators, kind-one factory path and copy routine. The allocation leaf was simulated. Another 430 paired fault checks agreed on public memory, calls and floating-point status up to the fault.
- Native SDK32 tests with strict aliasing and UBSan passed 133 cases each at `-O0`, `-O2` and `-O3`. Ten source and ten instruction mutations were detected. Slot 90 passed its original guest and native checks. The models cover bounded finite inputs.
- The isolated and installed suites each passed 396 tests. Both tool environments passed the shared checks with 11,429 unchanged dependencies fingerprinted.
- The isolated build, assembly reference with base-relative literals, independent prediction and production ELF agree byte for byte. All 716 changed bytes are accounted for, including 698 code bytes, eight symbol table bytes and ten string table bytes. The other 1,454 objects, 5,947 named functions and 189,088 protected data bytes stayed fixed.

Production ELF SHA-256 is `b6cfb4f1d7dbc7ba886b888455d5b597fe1dfb3e02aa54b9d048eeb372db2469`. Private evidence archive SHA-256 is `8554d20822bc01209c0fc649d0e322f42a404092b6c175e7b22c29922d46334a`.

## Host applicability and next step

The sampled host source contains an empty callback. Its use in the active build remains unverified. No host files, Release artifacts or saves changed. Gameplay and hardware behavior remain unverified.

The next candidate is `func_150AF7C4` in `generated_DC6B0.c`. Table slot 75 points to this 268-word routine. Its 20 outgoing calls all resolve to byte-exact providers. Recover the two signed countdowns at offsets `0x28` and `0x2A`, then check the separate calls to `func_1515548C`. The current stub differs in 260 words.
