# 3167. Map particle emitter in `func_150AF328`

December 16, 2026

The zero-return placeholder in `conker/src/game/generated_DC6B0.c` now implements the slot 32 particle callback. **238 instructions from C become 239 retail words** after 11 checked adjustments and one inserted hazard `nop`. The production recount gives **5,131 / 5,527 (92.84%)** overall and **4,458 / 4,854 (91.84%)** in Game. Init remains 492/492 and Debugger remains 181/181. Address drift is zero. Another 120 of the 396 differing functions would reach 5,251.

## Behavior

`func_15149264` uses the record's signed byte at `0x11` to select a callback. The entry at `D_8008A4E8[32]` (VA `0x8008A568`, US ROM `0x22F028`) points to `func_150AF328`. The indirect call at `0x151492B0` passes a `struct260 *` and ignores the return register. The complete 45-word dispatcher and all 13 direct provider call sites match retail.

The record holds a three-component position at `0x28` and an emission accumulator at `0x34`. Each update adds `(1352 + draw * 1698) * 0.0001 * timestep` with single-precision rounding. Emission begins and repeats while the accumulator exceeds one. Each pass consumes one unit, including failed allocations.

This emitter shares the packet layout of [slot 90](2633-game-randomized-map-particle-emitter-guarded-byte-match-20261122.md). Slot 32 starts with RGB values (199, 120, 8) and (48, 14, 0). The paired extents use `draw * 71 + 80`. The 112-byte definition and 16-byte extra packet persist across loop iterations. The factory receives kind zero, priority and context. On success the callback copies the extra packet to offset `0xA8`.

## Matching

The slot spans `0x150AF328..0x150AF6E4` (US ROM `0xDC7D8..0xDCB94`, exclusive end). IDO produces the original 272-byte frame and 27 relocations. A target-specific Make binding reuses the six existing floating-point literals at `D_8009F7B8`. No data was added.

The guards move independent address and floating-zero setup, account for one coprocessor hazard delay and adjust the forward branch. Two temporaries exchange registers until the commutative flag merge. Every original C instruction has one corresponding position. Both padding tools agree and 12 GNU links at four placements reproduce the reference. The other 17 functions retain their bytes and relocations. The two existing pointer/integer warnings at `func_150B02C0` calls remain unchanged. Only `func_150AF7C4` still differs in this file.

## Verification

- For each raw and retail stream, 979 guest cases exercised four rounding modes, threshold values, signed zeros, repeated emissions, allocation failure and packet changes by the providers. Four unreachable divide-by-zero traps account for the unvisited instructions. The 424 paired access interruptions agreed on public memory, calls and floating-point status.
- The original caller passed 192 cases per stream. Another 1,728 per stream ran the two original RNGs, the kind-zero factory path and the original copy routine. The underlying allocation was simulated. The tests cover bounded finite values. They do not establish hardware exception behavior.
- Native SDK32 tests with strict aliasing and UBSan passed 133 cases each at `-O0`, `-O2` and `-O3`. Ten source mutations and ten instruction mutations were detected. The original slot 90 also passed 979 guest cases and the three native profiles after the test model was shared.
- Both the isolated and installed suites passed 392 tests. Both tool environments passed the shared checks with 11,427 unchanged dependencies fingerprinted.
- The assembly reference with individually named literals differed from the isolated link only in symbol and string table ordering. Reassembling the same instructions with the verified base symbol and offsets reproduced the complete production ELF. The independent prediction accounts for 726 changed bytes with zero exclusions, including 708 code bytes, nine symbol table bytes and nine string table bytes. All 1,454 other objects, 5,947 other named functions and 189,088 protected data bytes were preserved.

Production ELF SHA-256 is `8097c1cbc82509dd7da40785c778907287e97cc57776dbb223edab13d2a2239d`. Private evidence archive SHA-256 is `7d4c57f74b73dad9dc0b2fe9c35b0b15a7a94599bb6be2b7be6e3d4d60274491`.

## PC port and next step

The sampled host source still contains an empty callback. Its use in the active host build is unverified. No host files, Release artifacts or saves changed. Gameplay remains unverified.

Check `func_150B1F90` at slot 73 against this packet layout and the assembly of `func_150E8470`. Verify its separate constants, lifetime range and kind-one factory behavior.
