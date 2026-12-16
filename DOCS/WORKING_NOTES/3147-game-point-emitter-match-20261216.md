# 3147. Three-point effect emitter

On 2026-12-16, `func_150FA520` replaced a zero-return placeholder in `conker/src/game/generated_126F60.c`. Production reached **5,111 / 5,527 (92.47%)** overall and **4,438 / 4,854 (91.43%)** in Game. All 416 remaining differences are in Game. Address drift is zero. Another **140** matches reach 95% at the current denominator.

## Point selection and effects

`func_15071998`, `func_150719CC` and `func_15071A00` pass the owner from `D_800D154C`, point indices 0 through 2 respectively, channel 255 and context 1. Without the link at owner offset `0x1D4`, the routine returns immediately. Otherwise it transforms the selected vector from `D_800A1CFC` with the matrix at link offset `0x140` and queries the owner's height data.

The trail and burst each receive a separate copy of the point and a pointer to the same height result. The code passes the first eight bytes of each local packet as angle bounds and the remaining bytes as emitter settings. Two floating-point samples determine duration and intensity. The decay is intensity divided by the square of the duration. Two further draws select flags `0x40` and `0x80` in that order.

A successful particle allocation receives 20 bytes of state at offset `0xA8`. The point notification still runs on failure. The names describe the memory layouts and observed calls. The exact on-screen effect has not been tested.

## Verification

- IDO emits 328 words with the original 376-byte frame. 215 words match directly. The other 113 have expected-word and relocation checks. The adjustments reschedule the two point copies and settings, rotate temporary registers and move the first flag's spill and reload from stack offset `0x28` to `0x24`. A permutation check reproduced the original object words and relocation map without inserting or dropping instructions.
- Ten GNU links verified 33 relocation sites at five placements. All 113 guards rejected a changed input word and a wrong relocation. The other 17 functions in the same object stayed fixed.
- Raw and padded guest code each passed 27 direct cases and 27 through the original callers with the original `memcpy`. The tests simulate the other helpers and check call order, packet bytes including untouched padding, channel truncation, flag combinations, allocation failure and the missing link. They detected all 14 instruction mutations. A separate 32-bit C fixture passed 48 cases at each of `-O0` and `-O2`.
- Both isolated and installed suites passed 323 tests. The checks fingerprinted 11,413 prior files. Private and production Make outputs matched the independent whole-image prediction and original-instruction link. Of 1101 changed bytes, 1056 are code and 45 are ELF metadata. All 1,454 other objects and 189,088 protected data bytes stayed fixed.
- The sampled PC-port scene still has an empty emitter. The active host build was not established. Release files and saves were untouched.

The production ELF SHA-256 is `83c697347e218c11aac446f0e3d55bc291f48c46810df38f2dfbba6818547d2e`. The private archive SHA-256 is `f3a5cac85bb0cd68d84f9e01021ee19a1bd3896dc86c05f2611b1599015f51ab`.

## Next

The last different slot in this owner is `func_150FAE18`. Verify its signed lifetime, local glyph table and copies to successful allocations before counting it.
