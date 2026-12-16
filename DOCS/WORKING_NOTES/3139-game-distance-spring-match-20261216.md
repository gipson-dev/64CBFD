# 3139. Distance spring callback in `func_150EB614`

2026-12-16 · Game · [Source](../../conker/src/game/generated_1188E0.c) · [Tests](../../tools/tests/test_game_distance_spring.py)

The 12-byte zero-return placeholder had 157 different words. The recovered `void func_150EB614(u8 *record)` emits all 172 words directly from C. It uses a 64-byte frame and 12 relocation sites. No guards, insertions, omissions or alignment words were needed. The 29 existing guards for the two neighboring routines are unchanged.

## How preset 44 runs

The sole retail pointer is at `0x80088EA0` (ROM `0x22D960`). The 12-byte entry `D_80088C90[44]` holds the callback address followed by two zeros. Case 10 in `func_1509E900` writes the primary pointer to record offset `0x38`. The two dispatch paths in `func_15113E54` pass the record in A0 at `0x15113EE8` and `0x15113FC0`. Neither consumes a callback result. The second path can reach the call through either a direct pointer load or a reload after copying saved fields.

- In states 0 and 1 the target defaults to −40 degrees. When bit `0x04` at offset `0x4F` is set, the callback computes the distance to the first object, caps it at 740 and scales it to an eight-degree adjustment. The code preserves the floating-point addition order.
- A nonzero byte at `unk31C->unk57` in that distance path selects state 2 and resets the controls. This invocation still finishes the current update. The signed error comes from `func_15048A70`. The spring snaps to target only when both the error and damped speed have magnitude below 0.01. Otherwise the angle wraps by at most one revolution.
- State 2 calls `func_15117770`. If the angle did not change, the callback reloads the flags, selects state 3 and clears the angle. State 3 returns immediately.

## Matching and verification

The first 172-word compile swapped two registers at 11 sites. Testing the masked state directly in both branches recovered the allocation. Keeping velocity first among the locals preserved its stack slot and allowed separate names for velocity and the Z displacement.

The raw and padded function payloads and relocations agree with the assembly reference. Ten independent GNU links covered five placements. The other four function payloads and bindings stayed fixed. The whole owner now has four exact functions and one outstanding stub.

The guest tests cover both dispatcher call windows, the original angle helper and controlled reflected-spring results over 384 cases. They compare external memory, helper arguments and saved registers. Words 130, 140 and 150 are duplicate instructions skipped by the surrounding branches. The remaining 169 instructions executed. The native 32-bit harness passed 192 cases at each of `-O0` and `-O2` with undefined-behavior checks. A threshold mutation initially escaped detection. The added 0.0105-degree case distinguishes the 0.01 settling tolerance from the adjacent distance scale. All 65 mutations were rejected.

Both the private and installed suites passed 299 tests. Fingerprints covered 11,405 unchanged shared helpers and fixtures. Ordinary production Make compiled one object and the follow-up dry run scheduled none. The entire ELF matched the independently linked reference and prediction without exclusions. Of 590 changed bytes, 496 were code and 94 were metadata (38 symbol-table and 56 string-table bytes). Only the target symbol changed size. All 1,454 other objects, 5,947 other named functions and 189,088 protected data bytes stayed fixed.

- Production ELF SHA-256 `839af0e052dd43e0a0e7ab5bdc28a9102fad8bfbd8ca4a293c86ff6598f701ec`
- Private evidence ZIP SHA-256 `983bd59aabc46234447fee11104e9649a85f110e99b4652cfbf5eca8f57f2d72`

The scoped Graphify refresh covers the owner and test file and retains the previous 111,104 IDs. The sampled PC-port source `recomp_scene/drawroot_out/.c` has an empty stub. Whether that file supplies the running port remains unverified. No host build, gameplay or hardware validation is claimed.

## Recount

Total **5,103 / 5,527 (92.33%)**, Game **4,430 / 4,854 (91.26%)**, Init **492 / 492**, Debugger **181 / 181**. Zero address drift, 424 different. Another 148 exact matches reach 5,251 at the current denominator.

Next investigate the remaining 239-word `func_150EB8C4` in the same file. Check the result handling in script command 41, the random draw order and the four descriptor submissions.
