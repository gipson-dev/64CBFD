# 3158. Ring list callback

On 2026-12-16, `func_1519897C` in [generated_1C2C60.c](../../conker/src/game/generated_1C2C60.c) replaced a zero-return stub. The 740 bytes at `0x1519897C..0x15198C60` match the US ROM at `0x1C5E2C..0x1C6110`. The file now has 62 of 69 exact functions.

## What the return value controls

The tick dispatcher `func_15196748` calls through `D_8008F880[1]` at `0x15196ACC` and exits early on zero. The function accepts a single owner pointer. If the associated actor has no state pointer it returns zero. If the state byte at offset `0x58` differs from one it also clears bit `0x100` in the actor flags at `0x2F8`. Otherwise it processes the lists and returns one.

The three bytes at `D_8008F8A0` select lists 21, 22 and 23. For each nonempty list the callback takes a fresh cursor and walks the ring backward, wrapping at the capacity. The cursor carries across objects in that list. The next object pointer is saved before any helper calls. Each ring point uses a strict comparison between squared distance and the squared size plus 900. On a hit the function calls `func_15183ACC` and `func_15168B10`, updates the object, then passes the truncated coordinates to `func_1510F8D8`. The helper result is stored as a float.

## Compiler and linkage

- IDO produced a 200-byte frame and 185 instructions. 175 words matched directly. The [guard ledger](../../conker/retail_word_patches.us.csv) schedules an independent spill and address calculation, exchanges the point and stride registers with their initialization order, and restores the end-comparison register. Two rows move the low relocation for `D_800DDE80`. No instructions were inserted or removed.
- The [compiler manifest](../../tools/experiments/game_particle_ring_state_15199a10_owner.json) covers all 69 functions. Before changing it, the five-step recipe reproduced the previous padded object. The previous and revised profiles each rejected the other's object. The three float literals, shared pools, and all 68 other bodies and their relative relocations stayed fixed. The larger function shifts subsequent offsets in the compact object.
- The padded body has 23 ordinary relocations. Fifteen GNU links compared the compact, padded and assembly reference versions across five placements. Each of ten separate guard omissions caused a difference. All three direct providers were checked against the original bytes.

## Verification

The [regression tests](../../tools/tests/test_game_ring_list_callback.py) exercise both flag paths, empty lists, cursor wrap, exact and near thresholds, repeated callbacks, and helpers that change the next pointer and position. The guest uses the original dispatcher window and controlled helper results. Moving the object storage outside the synthetic stack exposed public writes to the memory comparison. Five instruction mutations then failed as expected. All 288 cases agreed across the four guest code forms. Each native 32-bit build at `-O0` and `-O2` also passed 144 cases.

Both the isolated and installed suites passed 356 tests. The additional focused runs included the existing segment motion checks against the new manifest. Shared checks passed in both tools views and 11,422 existing helpers and fixtures were rehashed. The separate tools checkout retained its local changes.

Ordinary production Make compiled one source file. All 1,454 other objects and 5,947 other named functions stayed fixed. The production image exactly matched the independent prediction. Of 580 changed bytes, 578 are in this routine and 2 encode its symbol size. All 189,088 protected bytes matched. The follow-up dry run scheduled no compiler work.

| Section | Byte-exact | Still different |
| --- | ---: | ---: |
| Total | 5,122 / 5,527 (92.67%) | 405 |
| Init | 492 / 492 | 0 |
| Game | 4,449 / 4,854 (91.66%) | 405 |
| Debugger | 181 / 181 | 0 |

Zero address drift. Another 129 matches reach 5,251, the first count at or above 95%.

Production ELF SHA-256 `f298e0a16fa0b7e5ca6b5c13bc231ad66207aa68b0355c7021f14c9533f9ba0e`

Private qualification archive SHA-256 `a39a5b2aefe980dfe20519d8d91996d09d70f103d856b5b8d92b283932fda4a9`

## Next check

The same dispatcher calls `func_15198110` directly at `0x15196898`. Its 280-word slot has a two-argument void interface and eleven direct call sites. Recover it with a fresh compiler manifest and recheck the ring callback.

The sampled PC-port scene output contains an empty stub. Its active build provenance is unverified. The port, Release build and saves were left alone. The evidence above covers the decomp build and simulated behavior. No gameplay or hardware test was performed.
