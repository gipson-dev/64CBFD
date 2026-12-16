# 3144. Linked pair emission

On 2026-12-16, `func_150F4DEC` replaced the last placeholder in `conker/src/game/generated_121A20.c`. The production image matches all six slots across 3,120 bytes. Total **5,108 / 5,527 (92.42%)**, Game **4,435 / 4,854 (91.37%)**, zero address drift. **143 more** matches reach 95%.

## Callback and state

`func_15149264` can reach the same address at `0x8008A640` through slot 86 of `D_8008A4E8` or slot 96 of `D_8008A4C0`. The latter path requires a negative lifetime. `func_150F4D5C` requests slot 86 and copies the payload to offset `0x28`. The direct constructor call at ROM `0x3E648` passes selector zero. This calls `func_150F51BC`, which consumes the byte latch at `0x80088B40`. The signed sentinel -1 bypasses the gate. No other selector was assumed valid.

Each update adds a randomized, time-scaled increment. While the accumulator exceeds one, the callback projects two points at the heading plus and minus 21, adds the center, and may swap their order. The resource row has three or sixteen entries. The unsigned remainder selects a halfword identifier and a scale. The emitter takes the low byte of the identifier. After calling `func_150F4570`, the callback reloads the accumulator and subtracts one.

## Verification

- Computing the two signed offsets at the projection calls and declaring the resource pointer before the temporary vector reproduced the 216-byte frame. The IDO build emits all 236 instructions directly. A zero alignment word completes the 237-word slot. The Makefile binds the compact object's single `381.0f` literal to `D_800A1AA4`. All 29 relocations passed five layouts and ten links. The patch ledger is unchanged.
- The raw and padded routines each passed 48 direct cases and 24 through the original dispatcher. Tests execute the original latch callback, simulate the external random, position, projection and emission services, and compare arguments, endpoint contents and public memory. They cover equality at one, repeated emissions, both resource rows and changes to resources and accumulator during calls. Ten instruction mutations and eight image mutations were detected.
- The native path uses three-element arrays and sequences the final sample before reading the identifier and scale. Sixteen cases passed at each of `-O0` and `-O2`. The isolated and installed suites each passed 314 tests. Both tools checks passed and 11,410 prior files were rechecked.
- The private and production builds matched the independent original-assembly link and complete image prediction. All 1,454 other objects and 189,088 protected data bytes were unchanged. Of 757 changed bytes, 727 belong to the callback and 30 to ELF metadata. The image size stayed fixed.
- The sampled PC-port scene still has a stub. This check establishes no runtime result for the PC port. Release builds and saves were untouched.

The production ELF SHA-256 is `8218143a45417f04aa7dc8db2f252f1542b38ba7468046d2c53d876141813a0f`. The private evidence archive SHA-256 is `bf7d3fc193dff9277094c87e638314f88363a7ccf729e59e037429399c5aed17`.

## Next

Check the caller contract, four transformed vectors and lifetime threshold in `func_150FA1B8` in `generated_126F60.c`.
