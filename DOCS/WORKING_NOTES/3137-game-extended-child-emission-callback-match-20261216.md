# 3137. Extended child emission callback

December 16, 2026 · [Source](../../conker/src/game/generated_113D60.c) · [Tests](../../tools/tests/test_game_extended_child_emission.py)

## Result

`void func_150E93DC(u8 *record)` matches all 208 words (832 bytes) in the production ELF. The old compiler body occupied 206 words with a 312-byte frame and differed in 200 slot words. IDO now emits all 208 words with the original 296-byte frame. All 29 slots in this file match retail. This checkpoint adds one exact C function.

## Dispatch and side effects

The parent `func_150E9178` requests type 0x37 through `func_15149130` and copies a 60-byte payload to record + 0x28 on success. The child uses its position and rate fields. At [game_1765E0.c line 49](../../conker/src/game/done/game_1765E0.c#L49), `func_15149264` dispatches through `D_8008A4E8`. Slot 55 at 0x8008A5C4 (ROM 0x22F084) holds 0x150E93DC. The indirect call is at 0x151492B0. There are no direct callers. The 16 outgoing JAL sites resolve to five byte-exact providers.

The initial float draw precedes the rate reads. While progress exceeds 1.0, each iteration consumes two integer draws and ten float draws. The first integer result selects index zero for both tables. The code uses unsigned remainder by one to preserve the draw and express that single choice. This is a reconstruction of the observed index. The second integer draw still occurs before the fixed value 100 is stored.

The resource byte follows the first integer draw. The scale table read follows the next float draw. With that draw in a separate statement, the order is explicit across compilers. The spherical helper writes the local offset before the callback adds the parent position. A successful allocation copies 28 unspecified bytes from sp + 0x88 to result + 0x170. The copy stops short of the descriptor at sp + 0xA8. Failure skips the copy and still consumes a unit of progress.

## Matching evidence

- 177 words require no guard. Sixteen address guards bind the eight compact literals to 0x800A13C8 through 0x800A13E4. The equal values at 0x800A13DC and 0x800A13E0 retain separate addresses. The first nine pool entries and their prior bindings are unchanged.
- A private expression produced the retail multiply directly, but C allowed the table read to precede the draw. The chosen C sequence reverses the operands of one commutative multiply at word 98. Sixteen later instructions exchange f4 and f18. Two of these are also literal loads, giving 31 distinct checked rows. No instruction was inserted or removed.
- Verified all 38 relocations and every neighboring slot. The padded object matched an independently assembled reference at five link placements. All 31 stale expected words were rejected.
- The guest ran 128 cases at two stack alignments each for retail and raw IDO code. It visited all 208 instructions and checked the descriptor holes, patterned copy bytes, resource changes, literal load timing and allocation failures. All 49 altered-instruction controls failed as expected.
- Native tests ran the parent, child, spherical helper and wrapper against a constructor fixture. Both the isolated and installed suites passed 293 tests. Rechecked 11,403 shared helper and fixture fingerprints. Historical broad suites were not rerun.
- Ordinary Make compiled one object. All 1,454 other objects and 189,088 protected bytes stayed identical. The production ELF matched the independent prediction including metadata, with 630 changed bytes comprising 629 code bytes and 1 symbol-size byte. No ranges were excluded.

## Progress

Total **5,101 / 5,527 (92.29%)**, Game **4,428 / 4,854 (91.22%)**, Init **492 / 492**, Debugger **181 / 181**. Zero address drift and 426 remaining differences. The 95% threshold is 5,251, leaving 150 matches.

The sampled PC-port scene source contains an empty callback. Its relationship to any running build remains unverified. The PC port, Release files and saves were left alone.

- Production ELF SHA-256 `1072398dbf7a50cae2c110425be322a522ce21d5969555c70140e9d9d9f7529e`
- Private evidence archive SHA-256 `57f447f59e91510457d0501664badd4ca1012a634dfe8595a17fd06b2d5979ec`
