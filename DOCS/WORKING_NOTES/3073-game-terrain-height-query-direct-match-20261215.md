# 3073. Terrain height and optional surface

2026-12-15 · N434 · [generated_13BB20.c](../../conker/src/game/generated_13BB20.c) · `func_1510F8D8`

The former three-word zero stub now matches all 215 words directly from C. The US image starts at `0x13CD88` and the virtual range is `[0x1510F8D8, 0x1510FC34)`. The original slot had 185 differences.

## Selection rules

The query selects context zero with `func_1510F800` and calls `func_150A3A70(x, z)`. A zero count returns -10,000 without touching the optional surface output. Each hit in `D_800D3300` occupies 16 bytes. The signed first word represents height in units of 1/256. The second word is the surface address.

The loop subtracts each scaled height from y in single precision. It prefers the smallest nonnegative distance, falling back to the largest negative distance if every hit is above y. Equal rounded distances keep the first hit. The output store precedes the final reload of the selected height. The function truncates the scaled result toward zero.

The entry saves four full argument words. The C definition uses signed 32-bit coordinates and `u8 **` for the optional result, as used by the particle constructors in `generated_1A20A0.c`. Seven of eleven retail call sites have exact caller slots. Older declarations in other files still use signed halfword coordinates, a zero integer fourth argument or a pointer to a 32-bit address word. Those caller files are unchanged. The o32 call sites and tested cases give no portable cross-translation-unit type guarantee for those declarations.

## Evidence

- The normal five-stage owner build preserves the assembly neighbor `func_1510E950`. The preprocessed C, IDO output and postprocessed object were inspected separately. Both padders agree. No new guard rows, insertions or omissions.
- The compact object and original assembly have identical payloads and four relocations. The calls are at offsets 0x18 and 0x24. The data address uses HI16/LO16 at 0x3C and 0x40. Fifteen GNU linker runs check five placements including a low-half carry boundary.
- [Terrain height tests](../../tools/tests/test_game_terrain_height_query.py) cover 211 inputs with and without output in native32 and a bounded MIPS interpreter. All 215 words were visited. Tests exercise signed coordinates, ties, single-precision rounding, empty and multi-hit scans, callback order, preserved registers, truncation and a native output alias. These tests supply the hit records and do not validate the collector's geometry or hardware FCSR behavior.
- The overlay and installed checkout each passed 36 tests, including context forwarding and the preceding texture recovery. Both shared tool checks passed. 11,343 previously recorded helpers and fixtures were fingerprinted.
- Independent full-image prediction, the substitution link and both Make builds agree. The 580 changed bytes comprise 578 code bytes and 2 symbol-size bytes. No exclusions or growth. All 5,947 other named functions, 1,454 other objects, 13 owner neighbors, prior guards, conversion rows and 189,088 protected data bytes remained fixed. Seven negative image controls rejected changes.
- The sampled host output contains empty definitions for the query and both providers. It does not establish active host build provenance. No host, Release, save or gameplay changes.

ELF SHA-256 `fd34e8fcb947c6bedfcdff30c9e5c494051138030f09e559d44ca3ffa55349b4`. Private qualification archive SHA-256 `1c12d92b6e974d2ec2d262f2fe24f80fc9b9983e08d0f158463987c301b876e6` under `conker/build/game-next-function-1510f8d8-n434-private`.

## Progress

Total 5,035 / 5,527 (91.10%). Game 4,362 / 4,854 (89.86%). Init 492 / 492 and Debugger 181 / 181. Zero address drift. Another 216 matches reach 5,251.

Next inspect `func_15111858` in `generated_13D350.c`. Both retail callers match. Its 167-word slot has 150 differences.
