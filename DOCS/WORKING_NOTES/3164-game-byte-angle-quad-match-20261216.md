# 3164. Byte-angle quad in `func_1518E73C`

December 16, 2026

`func_1518E73C` in `conker/src/game/generated_1BA1D0.c` replaces a zero-return stub. The 980-byte slot matches all **245 words** in the production ELF. IDO emits 236 directly from C. Nine expected-word checks preserve the original instruction choices. This brings the file to 56 of 61 exact functions.

The production recount is **5,128 / 5,527 (92.78%)** overall and **4,455 / 4,854 (91.78%)** in Game. Init and Debugger remain at 492/492 and 181/181. Address drift is zero. Of the remaining 399 functions, 123 more matches reach the 95% threshold of 5,251.

## Dispatch and geometry

`func_1513DB00` reads the selector at actor offset `0x73` and sign-extends the view argument before the indirect call at `0x1513DC24`. The table entry `D_80089E1C[5]` at `0x80089E30` (US ROM `0x22E8F0`) points to this function. There are no direct callers.

The callback requests a vertex buffer, returns null on failure and copies the template twice for a fresh allocation. It reads the destination again for the second copy. It takes both view components before the angle lookups, projects the endpoint displacement and scales the square root of its magnitude by the factor at actor offset `0x160`. The upper limit is π/2. The result sets four vertex positions while preserving the template flags, texture coordinates and colors.

The related [slot 13 callback](3163-game-tilted-quad-match-20261216.md) uses a different factor, trigonometry interface and vertex order. That callback clears flags and reads the view components again after the trigonometry calls.

## Unsigned phase conversion

The signed angle is multiplied by `D_800A7B64` (bits `0x4222F983`). IDO truncates toward zero, tests the signed result and retries large values after subtracting 2³¹. A result outside the unsigned 32-bit range becomes all ones before the low byte is selected. For example, a scaled value of −0.5 produces phase 0, while −2 produces 255. The portable path checks the range before conversion. Both `func_15048A40` and `func_150489B0` receive the same byte.

## Build and tests

- The ordinary three-stage recipe retains the 120-byte frame and all 15 relocations. The Makefile is unchanged. Word 54 swaps the inputs of one multiplication. Words 116 and 119 save and restore the masked phase as a word. Words 122–127 move the view reload ahead of five independent instructions. No guard touches a relocation. All nine stale expected-word probes were rejected.
- Fifteen GNU links at five placements validated the raw object with those nine differences accounted for, the final object and the independent assembly reference. All 60 neighboring functions and the owner pools stayed fixed. The dispatcher and all five outgoing call sites resolve to exact functions.
- The isolated and production builds match the full prediction and independent original-code link with no exclusions. All 786 changed bytes are accounted for, with 703 in the callback and 83 in symbol and string tables. Image size, 1,454 other objects, 5,947 other named functions and 189,088 protected bytes stayed fixed. Eight deliberately altered images were rejected.
- `tools/tests/test_game_byte_angle_quad.py` exercised the raw and final instruction streams in 1,664 runs across direct entry, dispatch, both stack phases and four allocation modes. Each stream reached 244 words. Zero-based word 109 is bypassed by both unconditional branches and has no incoming edge. The byte comparison covers it. Five deliberate behavior changes were detected.
- Native C passed 52 cases each at `-O0` and `-O2`. The isolated and installed suites each passed 380 tests. Verification covered 11,428 unchanged shared helpers and fixtures. The original dirty sibling checkout was preserved.

The sampled `64CBFDOGL` drawroot still contains empty bodies for this function and its dispatcher. Its active build provenance is unverified. No host source, Release build or saves were changed. These checks establish the decompilation match without making a gameplay claim.

- Production ELF SHA-256 `31aa9065194b7e19f2c009c09be5fa7764a1759e2342f9af91997575c1611d80`
- Private evidence archive SHA-256 `702bc1edb134c49efd4a2c485fdd4c8427535a086371b2d9326879d2011522f3`

## Next

`func_15191520` occupies 215 words. The record update in `func_1513CFE4` uses the byte at offset `0x70` to call `D_80089CB8[13]` at `0x80089CEC`. Verify the motion, height result and three impact paths before adoption. The ribbon draft for `func_15197148` remains private.
