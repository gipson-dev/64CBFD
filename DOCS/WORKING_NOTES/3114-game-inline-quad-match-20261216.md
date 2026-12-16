# Inline quad renderer `func_1513CBF0`

2026-12-16 · N477 · [C source](../../conker/src/game_169510.c) · [Regression tests](../../tools/tests/test_game_inline_quad.py)

The linked US slot from `0x1513CBF0` through `0x1513CF9B` matches all 235 words. Every word in the prior zero-return slot differed. This recovery adds one match.

## Rendering path

The [registration table](../../conker/asm/data/22FF90.rodata.s) stores the function address at `0x8008BA2C` and `0x8008C3B8`. Both entries and the function body match the original image. No direct Game JAL targets the renderer.

The function receives a display-list cursor, an actor and a signed 16-bit view. It returns the incoming cursor for a disabled actor or an excluded view. Flag `0x2000` enables the view mask at byte `0x38`. The low bytes of the two halfwords at `0x30` supply the mode and blend indices. It reads those indices and the culling bits before the lighting call.

The renderer sets up both colors, culling, optional lighting and a texture when byte `0x1E` differs from `0xFF`. It reads that byte again after mode setup. It loads the four vertices beginning at actor offset `0x40` and emits two separate single-triangle commands for 0–1–2 and 0–2–3. The command cursor advances by 24 bytes after the final helper. [Note 3113](3113-game-quad-dispatcher-match-20261216.md) covers the related callback-based renderer.

## Matching and checks

The original five-stage Make recipe produced 235 words with a 128-byte stack frame. The compiler matched 214 words directly. Ten checked adjustments cover the blend registers and order of combining render flags. Eleven more preserve vertex and triangle command temporaries. The two blend address guards retain both relocation types and symbols. All 15 bindings agree with the independent assembly reference. Ten GNU links tested five address layouts. The padder rejected 42 deliberately incorrect expected words and relocation specifications.

The guest harness compared unadjusted compiler output and retail instructions in 80 cases, checking call arguments, return cursors and external memory events. Coverage reached 232 instructions. The three unreachable duplicate assignments are at indices 59, 90 and 132. The native fixture checked 64 paths, including both visibility exits, texture handling and all three final commands. Both test environments passed 170 tests and detected 18 deliberate source changes. Helper calls are modeled. Visual acceptance remains untested.

The shared declarations moved above the earlier renderer. The other 58 routines in the object, the jump table and 1,454 other objects were unchanged. Independent image prediction, the retail assembly substitution link, isolated Make and production Make agreed across the complete ELF. The 727 changed bytes comprise 725 code bytes and 2 symbol-size bytes. All 189,088 protected bytes across 720 owners matched. The follow-up Make plan required no compilation.

- Production ELF SHA-256 `40c718772abfa3f53e879f5c71d4092cba2afdbd67af7cd253f7ccd1064f2f34`
- Private evidence archive SHA-256 `829a7eca44ece3cb9a592a4d341ff6d2dbfd668460b2db44e04dc7ee6d43bc3d`
- Shared helpers and prior fixtures rechecked · 11,382

The sampled host drawroot output contains empty stubs for this renderer and four related functions. Its use in the active host build remains unverified. No host files, Release artifacts or saves changed.

## Recount and next slot

Total **5,078 / 5,527 (91.88%)**, Game **4,405 / 4,854 (90.75%)**, zero address drift, 449 still different. The 95% threshold is 5,251 matches, leaving 173.

Next inspect `func_1513D6FC`. Its 257-word slot differs in 235 words. Check the commented draft against the original assembly, the byte-exact caller `func_1513D594` and all eight direct call sites. The live prototype in `functions.h` carries two 32-bit values that `func_1510E388` consumes as pointers. Check [the provider](../../conker/src/game/generated_13AE20.c) and the [triangle call sites](../../conker/src/game/generated_17CAF0.c) before changing any types. In the alternate path, `func_15145128` takes two `struct17 *` arguments. Verify the contiguous vector storage behind the draft's separate float locals. No matching credit is assigned to this candidate.
