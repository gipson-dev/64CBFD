# Per-view quad dispatcher `func_1513DB00`

2026-12-16 · N476 · [C source](../../conker/src/game_169510.c) · [Regression tests](../../tools/tests/test_game_quad_dispatcher.py)

The linked US slot at `0x1513DB00` through `0x1513DF9B` matches all 295 words. The former zero-return stub differed in 294. This adds one match.

## Dispatch and state

The [registration table](../../conker/asm/data/22FF90.rodata.s) contains this address at `0x8008BA60`, `0x8008C384` and `0x8008C628`. The original Game code has no direct JAL to this entry. The dispatcher takes a display-list cursor, an actor and a signed 16-bit view. A disabled actor leaves the cursor and cache intact. A failed view mask, a hidden attachment or a null builder result releases any cached pointer for that view and clears the slot.

Actor byte `0x73` selects a vertex builder in `D_80089E1C`. At `0x1513DC24` the dispatcher passes the actor and view. Slot 26 links to [the interpolated quad builder](3112-game-interpolated-quad-match-20261216.md). A valid result leads to lighting and color setup, culling, optional texture setup and mode selection. The final two commands load four vertices and draw triangles 0–1–2 and 0–2–3.

## Matching and checks

The original five-stage Make recipe produces a 144-byte stack frame and 295 words. Of those, 254 match directly. The 41 expected-word checks cover 12 cache and view register choices, one reload of the saved cursor, 16 blend and texture setup instructions and 12 display-list temporaries. Five sites change relocation records. All 20 bindings match the independently assembled retail routine. Ten GNU links check five layouts including low halves on both sides of the sign boundary. The padder rejected 82 deliberate changes to expected words and relocation specifications.

The guest tests compare the unadjusted compiler stream with the retail stream in 112 cases. They check helper arguments, return values and external memory events across different stack alignments. The 293 visited instructions exclude two unreachable default assignments at indices 115 and 146. The native fixture checks 96 paths. Both test environments passed 167 tests and detected 18 deliberate source mutations. The helper calls are modeled. These tests do not establish visual or gameplay acceptance.

All 58 neighboring routines and the existing jump table remain fixed. The dimensions type moved to file scope so the dispatcher and `func_1513FFF4` share the same 12-byte stride. The other 1,454 objects remained byte-identical. Independent prediction, the retail assembly substitution link, isolated Make and ordinary production Make agree across the complete ELF. The 899 changed bytes comprise 897 code bytes and 2 symbol-size bytes. All 189,088 protected bytes across 720 owners match. The follow-up Make plan needs no compiler invocations.

- Production ELF SHA-256 `03ccd4d79042f85afafe5e12c3808093d5b5f859e55e40d42d2bd6a56edc5d59`
- Private evidence archive SHA-256 `62c4b1e8494c5166ec5b912df23227c9af7801a2b5e658e78f7968f2c12edec9`
- Shared helpers and prior fixtures rechecked · 11,381

The sampled host drawroot output still contains empty stubs for the dispatcher and four related functions. Its use in the active host build remains unverified. No host files, Release artifacts or saves changed.

## Recount and next slot

Total **5,077 / 5,527 (91.86%)**, Game **4,404 / 4,854 (90.73%)**, zero address drift, 450 still different. The 95% threshold is 5,251 matches, leaving 174.

Next inspect `func_1513CBF0` in the same file. All 235 words differ. Verify the two table entries at `0x8008BA2C` and `0x8008C3B8` and the nine direct calls before adoption. No credit is assigned to this candidate.
