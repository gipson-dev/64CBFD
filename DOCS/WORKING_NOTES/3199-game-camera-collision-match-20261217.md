# Camera collision probe — func_1512BB10

The probe replaces a stub in `generated_157840.c`. Fourteen of its fifteen functions now match. The remaining function is `func_1512A390` with 503 differences in 538 words.

## Next function

Two of seven retail calls to `func_1512A390` are present at the same addresses in production, in `func_15122980` and `func_15127FEC`. The original has a 128-byte frame. At entry it loads a float from the tracked actor at offset 0x28. The optional state provides an unsigned byte at 0x4E and a signed halfword at 0x114. The fallback passes three adjacent halfword outputs to `func_1507C3E0` at stack offsets 0x76, 0x74 and 0x72. Read the first as signed before converting to float.

Preserve the expression at 0x1512A40C. It masks a Boolean with 0x40, so the branch at 0x1512A414 always takes the path to 0x1512A434. Testing bit 6 on the original flags would change behavior. This screen adds no matching credit.

## Calling convention

The two retail calls at `0x15122FEC` and `0x15123018` pass the actor in s0 through the delay slot. Their caller `func_15122C5C` is still a stub. Both sites were checked against the ROM. All five outbound calls resolve to four exact providers. Arguments 12 and 13 of `func_1510E8BC` are floats on the stack. The helper ignores both and recompiling its corrected definition in `generated_13BB20.c` left the object identical.

## Verification

- IDO emitted 341 words with a 936-byte frame. Eleven expected-word guards adjust nine branches and reorder a store and branch. One delay-slot nop completes the 342-word slot. All 35 relocations were checked across five placements.
- Guest comparisons covered 2,048 cases with modeled callees in both caller contexts. Calls and writes agreed across retail, raw and padded code. Coverage reached 338 positions. Four unreachable duplicate instructions at indices 175, 214, 228 and 285 were checked separately.
- Native GCC at -O0, -O2 and -O3 passed the same cases. Seven mutations were detected. The isolated and installed suites passed 474 tests each. Shared checks fingerprinted 11,480 files.
- The independent prediction and production ELF agree. Of 1189 changed bytes, 1095 are code and 94 are symbol or string table changes. All 1,454 other objects and 189,088 protected data bytes stayed identical.
- The sampled PC port still has an empty stub. Release and saves were left untouched.

Production ELF SHA-256 `66c019aaca161cf83c4fd11b0b65685775b352c7a9272f97897c392419b060eb`

Private evidence archive SHA-256 `27fce23fee0ddc0737bf1b076e58800d93e99ab85d5388060913b5f2e4aec961`
