# 3050. Linked ribbon update in `func_151CEC54`

On 2026-12-14, N410 replaced the zero-return stub in `conker/src/game/generated_1FA770.c`. The 307 words from `0x151CEC54` up to `0x151CF120` match the US ROM. IDO produces 247 matching words after binding. Both object builders reproduce the full slot and all eight original relocations.

## Source and caller

The constructor `func_151CEAAC` supplies a 40-byte payload, 40-byte records and selector 15. The dispatcher `func_15147740` calls `D_8008A23C[15]` at `0x15147820` and tests the result at `0x1514782C`. Its pointer at `0x8008A278` corresponds to ROM offset `0x22ED38`.

A non-null owner whose first pointer has cleared or whose identity byte changed causes a zero return, even with the clock stopped. Otherwise the callback returns one. With a positive clock it reads a position from the attachment or owner through `func_151CEC10`. The first successful reading establishes the origin. A failed read clears flag 4. The current helper always succeeds, so the failure test substitutes a controlled return for that path only.

The first nonzero horizontal displacement seeds a perpendicular direction and a 51-unit offset. The append test uses the full three-dimensional distance from `func_15143E64`. A vertical movement can pass it with zero horizontal length. With smoothing enabled and at least three retained points, the routine adjusts the preceding joint or clears its four direction and offset components. A separate record type keeps the offset pair at +0x18 distinct from the phase and width stored there by [the other trail callback](3049-game-trail-append-match-20261214.md).

## Verification

- The existing IDO flags produce the original 176-byte frame, both calls at offsets `0x84` and `0x1C4`, and 51 unchanged neighbor functions. All 567 earlier guards remain intact. No instruction was inserted or removed.
- Four relocation checks keep the two copies of 0.0001 bound to `D_800AB00C` and `D_800AB010`. The other 60 checks derive from the stride and scale loads, the `v0` and `v1` register assignments and the timing of the successful return. Moving two constants ahead of their tests changes both branch locations by one word. The proof preserves the predicates, destinations and delay-slot instructions. All 64 stale guards failed.
- Fifteen GNU links across five layouts verify the original, compact and padded outputs. The compact object locates the same-file helper at a different offset. Its linked 17 words and actual call target are checked before rebasing that call for comparison. All 307 word mutations, 32 wrong bindings and five dispatcher or provider mutations were detected.
- The guest ran 2,622 complete and 1,896 interrupted executions. The three streams shared memory effects, accesses and calls. The padded and original states matched. The 874 profiles per stream include 400 direct cases, 454 dispatcher cases and 20 controlled position failures. Word indices 53 and 153 are duplicate loads bypassed by the branch-likely paths. All 38 store mutations were detected after the first-sample fixture was expanded to vary all three coordinates.
- The SDK32 harness exercised the actual C dispatcher and both C providers across 400 fixtures with strict aliasing and UBSan traps. All 2,400 entries passed at three optimization levels. All 27 altered controls failed as intended.
- Ordinary production Make rebuilt one owner. The full ELF matched both the private build and the independent substitution prediction. Of 919 changed bytes, 917 were in this callback and 2 in metadata. All 1,454 other objects, 5,947 other named functions and 189,088 protected bytes across 720 data owners stayed fixed. The conversion rows, symbol ordering and image size stayed fixed.
- Seven focused tests passed in both the embedded and isolated sibling environments. The shared check verified 11,232 unchanged helper and fixture fingerprints. Prior broad suites were reused. The separate checkout retained all 358 local changes. The scoped graph refresh verifies selector 15, both providers, the older validated edges and retention of every previous node ID.
- The sampled host scene still has an empty generated function. No active host build provenance was established. The host checkout, Release artifacts and saves were left alone. These tests do not establish gameplay or hardware acceptance.

## Evidence and handoff

Local evidence is under `conker/build/game-next-function-151cec54-n410-private`.

Production ELF SHA-256 `ac18fbbdd4749d545583fa7f0c4461962f9938199c3b3450813a374f5c01c219`

Private evidence archive SHA-256 `3ace6fcb4977f494d4e8785f2121c77f6df5bd4c27e7732dd33758809d456972`

Total **5,010 / 5,527 (90.65%)**, Game **4,337 / 4,854 (89.35%)**, zero address drift and 517 still different. **241 more** exact functions reach 5,251 and the 95% goal.

Six zero-return stubs remain in this owner. Next is `func_151CD7BC`, reached through selector 9 at ROM offset `0x22ED20`. Its 246-word slot has 239 differing words and a 192-byte frame. Its seven calls reach three exact providers, `func_15144B68`, `func_150ADA68` and `sinf`. It remains uncredited, as do the earlier private holds.
