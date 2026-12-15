# 3074. Mode 1 point initializer

December 15, 2026

[`func_15111858`](../../conker/src/game/generated_13D350.c) now fills the 64,000-byte buffer published through `D_800DBE80`. The old placeholder returned zero. The recovered function takes no arguments and returns void. Both exact callers ignore the result. The call at `0x1511178C` follows the mode flag write and optional release in `func_1511172C`. The other is at `0x15001414` in the assembly for `func_15000AD0`.

## Record layout and behavior

Each of the 8,000 records stores the upper 16 bits of three single-precision values at offsets 0, 2 and 4, then a kind at 6 and brightness at 7. The function writes Y first, derives a radius from the truncated height, then writes X, Z, brightness and kind. It converts each truncated coordinate back to float before taking the upper half. The halfword index accounts for little-endian hosts.

Each iteration consumes four unsigned random samples. The first selects the angle. The second selects the signed latitude through separate square-root paths. Subtraction on the negative path yields positive zero at its lower endpoint. The last two samples yield brightness from 64 through 254 and kind from 0 through 4. As in retail, the function assumes a successful allocation.

## Matching evidence

- IDO emitted 167 words with a 0x98-byte frame and 16 relocations. Of these words, 157 match directly. Three expected-word checks select a0 for the published address, including its HI16 and LO16 relocations. Seven restore retail scheduling of the kind store, nonzero divisor check, increment and loop bound. The divisor is always five. No instructions were inserted or omitted.
- The owner uses its existing constants at `D_800A2F24`. The first 12 bytes of the new constant pool match the three original floats. Only the alignment padding is unused. Both padding paths agree on the payload. The independent layout check also restored the 21 interior labels from the two gaps before comparing complete objects. Fifteen GNU linker runs at five placements checked the assembly and both padded objects across low-half carry boundaries.
- The [mode point tests](../../tools/tests/test_game_mode_points.py) compared every record to independent expected bytes in retail MIPS, unadjusted MIPS and 32-bit native C. They check 56,000 helper calls after allocation, MIPS write order, preserved registers, boundary inputs, the native mode transition and buffer canaries. The fixture supplies controlled random and trigonometric results. Runtime visuals and real helper precision remain untested.
- All 39 tests passed in each of the isolated and installed trees. Both shared checks passed and 11,344 prior helpers and fixtures were fingerprinted.
- Private and production Make, independent prediction and the substitution link agree on the complete ELF. Of 509 changed bytes, 467 belong to code and 42 to symbol and string tables, including a two-symbol permutation. Seven negative controls rejected changes. There was no growth or exclusion. All 33 owner neighbors, 1,454 other objects, 5,947 other named functions, prior guards, conversion rows and 189,088 protected data bytes stayed fixed.
- The sampled PC-port output has empty stubs for this routine, both callers and all four providers. Its connection to the active host build is unverified. No host, Release or save changes.

ELF SHA-256 `00f8e95ab3774f42fa5dd7418b7be741baddc90768181a2446c5225ead8c517b`. Private qualification archive SHA-256 `dace5017121742ed77d1c5888c35c16f0608b142699162ddc751007b4bcf9ca9` under `conker/build/game-next-function-15111858-n435-private`.

## Progress

Total 5,036 / 5,527 (91.12%). Game 4,363 / 4,854 (89.88%). Init 492 / 492 and Debugger 181 / 181. Zero address drift. Another 215 matches reach 5,251.

Next inspect the 151-word `func_151C5F44` in `generated_1F2730.c`. Both retail callers match. The slot has 150 differences.
