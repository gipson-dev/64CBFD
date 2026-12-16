# 3138. Actor state selectors in `func_150EB1C0`

2026-12-16 · Game · [C source](../../conker/src/game/generated_118670.c) · [Regression tests](../../tools/tests/test_game_actor_state_selectors.py)

The old 12-byte zero-return stub differed from retail in 152 of 156 words. The recovered signature is `void func_150EB1C0(struct108 *actor)`. IDO emits all 154 instructions directly with a 48-byte frame. The two trailing alignment words complete the 624-byte retail slot. No word guards, insertions or omissions were needed.

## What the callback does

The dispatcher `func_15130230` calls through `D_80089670` at `0x1513025C`. Slot 4 at `0x80089680` contains `0x150EB1C0` in the ELF and at ROM offset `0x22E140`. The Game scan found no direct calls. The callback itself has 20 calls to five byte-exact helpers.

- The first query reads `0xB7`. Its result is ORed with `0x2000` to select the `0xBC` query. The `0xBB` query runs even when the preceding result is false.
- When both results are true, the callback sets selectors `0x405D` through `0x4061` before checking actor state. State `0x100` or a nonzero field at `+0x6C8` prevents the save. Otherwise it tries to save state in slot 3. Success changes flags and passes the unsigned model byte minus one to `func_151254F4`. Even a failed save applies the parameter resets, sets `D_80088A90` and clears selector `0x405C`.
- The other path tries to restore slot 3. Success resets actor fields, changes the index and clears the global. Regardless of success, the callback reverses the selectors and uses the variadic query `(1, 0x4040, 6, 0x9000)` to set or clear bit `0x80`.

## Verification

The guest tests exercised the retail dispatcher and callback in 256 cases, with two stack alignments, volatile register clobbering and helper side effects. Word 145 is a duplicate load skipped by both branch paths. Every other instruction executed. The 32-bit native harness ran 128 cases at each of `-O0` and `-O2`. All 51 behavior-changing mutations were rejected. An initial mutation touched a bit already clear in the fixtures, so the final check targets the actual `0x80` mask.

The final reference uses eight bytes of alignment. An earlier scratch reference included the old stub padding and was superseded. The corrected comparison covered 26 relocation sites in ten GNU links at five placements. The private and installed suites each passed 296 tests. Fingerprints confirmed 11,404 unchanged shared helpers and prior fixtures.

Ordinary production Make compiled one object. The complete ELF agreed with the independent prediction and the reference link, with no exclusions or growth. Of 540 changed bytes, 493 were code and 47 were metadata (23 symbol-table bytes and 24 string-table bytes). Only the target changed size. All 1,454 other objects, 5,947 other named functions and 189,088 protected data bytes stayed fixed. A follow-up dry run scheduled no compilation.

- Production ELF SHA-256 `d66e3349789f00064b35f3cbc7c7c9ce282b6aad21f77694442b150c1eb4ccc5`
- Private evidence ZIP SHA-256 `8ec638ee4b24deee540a7e10f4e93953d888d075932e5c3142c6a9bfd0c6d78f`

The scoped Graphify preview retained all 111,086 prior node IDs and checked the table dispatch and 20 outgoing calls. The sampled PC-port file `recomp_scene/drawroot_out/.c` still contains an empty stub. Its active runtime use is unconfirmed. This work makes no PC-port, gameplay or hardware claim.

## Recount and next function

Total **5,102 / 5,527 (92.31%)**, Game **4,429 / 4,854 (91.24%)**, Init **492 / 492**, Debugger **181 / 181**. Address drift is zero. Of the 425 different functions, 149 more matches reach 5,251 at the current denominator.

Next inspect `func_150EB614` in `generated_1188E0.c`. Its 172-word slot has 157 differences. Both outgoing helpers match. The direct-call scan found no incoming Game calls, so verify indirect bindings before assigning an interface.
