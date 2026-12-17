# 3159. Ring segment spawn

On 2026-12-16, `func_15198110` in [generated_1C2C60.c](../../conker/src/game/generated_1C2C60.c) replaced an empty two-argument function. The 1,120 bytes at `0x15198110..0x15198570` match the US ROM at `0x1C55C0..0x1C5A20`. The file now has 63 of 69 functions byte-exact.

## When a segment emits

At `0x15196898`, `func_15196748` passes the owner and the current ring index when the lifetime drops below the configured threshold and the entry is unmarked. The helper accumulates the emission rate and marks the current entry even when it cannot emit. It wraps the next index at capacity and skips the segment if that next index is the ring boundary.

The phase must exceed one. One random draw selects the kind for the whole batch. Each emission draws two angles, a lifetime offset and a flag. The four calls to `func_151423D8` supply the direction components. The displacement uses 80% of the next point’s size and applies the same offset to both endpoints. The segment runs from the next point back to the current point. The packet preserves both velocities in that order.

`func_1513D524` receives the 88-byte descriptor. On success, `memcpy` copies the 92-byte motion packet to offset `0x110` of the returned object. A failed allocation consumes one unit of phase too. The test checks the untouched packet bytes against a patterned guest stack.

## Compiler and verification

- IDO emitted the original 384-byte frame, 280 instructions and 35 relocation sites. The [guard ledger](../../conker/retail_word_patches.us.csv) schedules 25 existing words during descriptor setup. The other 255 match directly. All 25 words and their associated relocations form a permutation. No instruction was inserted or omitted.
- The [literal binder](../../tools/check_actor_ring_proximity_151987cc_pool.py) checks the original three constants followed by 25137.0, 6733.0 and 0.8 in the expanded pool. Appending the function in C preserves the earlier pool offsets. The padder places it at the retail address. The previous profiles remain supported. All 68 other functions kept their compact and padded bodies and relocations.
- Fifteen GNU links agreed across five placements. Both wrong profile combinations failed. After correcting a shadowed variable in the binder’s padding report, the regression test verified 24 literal bytes and 8 padding bytes. Flipping one bit in each of the 32 bytes caused rejection in every case. The production rebuild produced the same ELF. Removing any single new guard changed the result.
- The [segment tests](../../tools/tests/test_game_ring_segment_spawn.py) cover two presets, four ring layouts, five phase and rate pairs, three draw sequences and two allocation patterns. All 480 direct and caller-window cases agreed across retail, bound C, padded and reference code with controlled helpers. Five mutations failed as expected. Each 32-bit native build passed 240 cases at `-O0` and `-O2`.
- The isolated and installed suites each passed 360 tests. Shared checks passed in both tools views, including a fresh fingerprint check of 11,422 existing helpers and fixtures.
- Ordinary production Make compiled one source file. The ELF matched the independent prediction with zero exclusions. Of 1123 changed bytes, 906 belong to the function and 217 to ELF metadata (89 symbol-table and 128 string-table bytes). All 1,454 other objects, 5,947 other named functions and 189,088 protected data bytes remained unchanged. The follow-up dry run scheduled no compiler work.

| Section | Byte-exact | Still different |
| --- | ---: | ---: |
| Total | 5,123 / 5,527 (92.69%) | 404 |
| Init | 492 / 492 | 0 |
| Game | 4,450 / 4,854 (91.68%) | 404 |
| Debugger | 181 / 181 | 0 |

Zero address drift. Another 128 matches reach 5,251, the first count at or above 95%.

The sampled PC port source has an empty stub for this helper. Its active build provenance remains unverified. No port files, Release artifacts or saves changed. This work verifies the decompilation build only.

## Next function

Check `func_15197C10` at view callback slot `D_80089E1C[9]`. The exact dispatcher `func_1513DB00` passes the object and a sign-extended view at `0x1513DC24`. The retail body calls `func_151D5D60` and makes two calls to `memcpy`. Both providers match. The earlier `func_15198570` experiment remains uncredited.

Production ELF SHA-256 is `a7d2859f9f459f28a0b89f9c6bb5423b522bb4935786caea6591c74bc9c33681`. Initial private evidence archive SHA-256 is `523df91a3889e6cb6b2c1b85edbd6118519b77bd85c93c2490b670a281b9b41e`.
