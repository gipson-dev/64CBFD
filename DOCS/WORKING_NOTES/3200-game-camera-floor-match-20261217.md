# Camera floor and vertical target — func_1512A390

The camera uses terrain height, actor clearance and vertical motion to update its target. The recovered function replaces the last zero-return placeholder in `generated_157840.c`. All 15 slots match the original 8,448 bytes.

## Interface and behavior

The entry point accepts a camera pointer. Two current callers, `func_15122980` and `func_15127FEC`, match retail. Four unfinished callers account for five more retail call sites. Two delay slots write the Z coordinate before entry. Of nine outbound calls, eight target exact providers. The actor dimension helper `func_1507C3E0` remains nonmatching. The terrain query `func_150A3FC4` uses the triangle and vertex pointer types declared in `generated_71820.c`.

Retail reads a mode byte at 0x4E and a signed halfword at 0x114. Without that state, the dimension helper supplies three adjacent halfwords. The Boolean mask at 0x1512A40C always yields zero. The relative-height arithmetic preserves single-precision rounding.

## Matching checks

- IDO emits 538 words with the original 128-byte frame. Of these, 520 match directly. Eighteen expected-word guards change only the actor spill location and register allocation. No instructions were inserted or omitted. All 35 relocation sites matched in five pairs of links.
- Guest comparisons used 4,096 cases and modeled helpers across all seven caller contexts. Raw, padded and retail calls and writes agreed. The cases visited 503 of 538 positions. The remaining 35 comprise 16 instructions skipped after unconditional transfers, five behind the Boolean mask, one behind a repeated global check and 13 behind a repeated mode check. These observations assume stable, disjoint inputs.
- Native GCC passed the same cases at -O0, -O2 and -O3. The harness detected seven deliberate errors. The isolated and installed suites passed 477 tests each. Shared checks fingerprinted 11,481 files.
- The production ELF matched the independent prediction. Of 1962 changed bytes, 1698 are code and 264 are symbol or string table changes. All 1,454 other objects and 189,088 protected data bytes remained identical.
- The sampled PC port still contains an empty stub. Release and saves were untouched.

## Next camera caller

`func_15122440` in `generated_14F8F0.c` has 317 differences in 336 words. Its ten retail calls now target exact providers, including the recovered camera floor routine. The incoming call is at 0x1512842C.

Production ELF SHA-256 `1dc734890a63189b8421b82d1beb3a5f94e86f7b5799ecd5d23df5c8de3ecbcc`

Private evidence archive SHA-256 `77f015cf698f3a63f88b4123c3d2f4debf563a0a12218392d96ad9455c2cdc2f`
