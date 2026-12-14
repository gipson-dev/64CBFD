# 3043. Elevated effect bursts in func_150F1D10

2026-12-14 · Game · N403

## Actor and caller

[The actor dispatcher](../../conker/asm/nonmatchings/game_A9D90/func_1507D754.s#L60) calls this branch at `0x1507D838` with the actor, channel 255 and context 1. The full 252-word caller and all ten distinct providers match their original slots. The aligned scan found this one direct call and no literal target address words.

[The recovered C](../../conker/src/game/generated_11C2B0.c) returns immediately if the actor is null. It adds 20 to the actor's Y position and averages the XZ and Y scales before calling any providers. The separate source tree's candidate read all five fields as integers. The original loads and [actor definition](../../conker/include/structs.h#L1076) establish 32-bit floats, so the recovery uses the named float fields.

The first requests share a mutable three-float origin. The sound ID is `0x2B6 + (random & 8)` with coordinates truncated from that origin. The next burst uses a float draw followed by an unsigned integer draw, with the latter reduced modulo 56 and increased by 200. The point request uses identity 12 and three selector entries. The model request uses a separate two-entry table.

## Matching details

The original 248-word body spans `0x150F1D10..0x150F20EF`, ROM `0x11F1C0..0x11F59F`, with a 240-byte frame and no separate alignment word. The first draft emitted 243 words in a 248-byte frame. Integer-to-float casts on the unit and zero coefficients retain both original multiplications. Scoping the float draw to its only use reproduces the request setup order.

**246 / 248 instructions emit directly.** The only differences are the store of F0 in the second random call's delay slot and the reload into F18. The compiler uses `SP + 0x5C`. The original uses `SP + 0x58`. These are the only two accesses to that eight-byte interval. The lowest pointer passed into the request records starts at `SP + 0x60`. Two [expected-word guards](../../conker/retail_word_patches.us.csv) at offsets `0x164` and `0x168` adjust just the private stack offset. Both intentionally stale checks failed. The other 297 owner guards, the compiler profile and all conversion rows are unchanged.

- Both padding tools match the original body. Substituting the independently assembled original into the previous object produces the same complete object. The other 43 functions are unchanged.
- Fifteen GNU links across five layouts verified 11 direct calls and 12 high/low pairs. All 35 changed bindings were detected.
- The guest harness ran 80 profiles against each of the original, raw and guarded programs. Sixteen profiles entered through the original caller window. All 240 runs, 687 interrupted prefixes and 13 negative controls passed. Only the raw program's two private spill accesses and their four stack bytes use address translation during comparison. The guarded program compares literally.
- The native 32-bit SDK harness verified 40 vectors at each of three optimization levels. All 120 positive runs passed and 30 mutations were rejected under strict aliasing and undefined behavior traps. Both harnesses supply controlled responses for ten external services.
- The embedded tools and an isolated overlay of the separate tools checkout each passed seven replay tests. Each cold run rebuilt the previous and selected objects. Shared checks verified 11,169 existing files. After installation, both environments freshly checked the live inputs and image against the saved private build.

## Production and progress

Ordinary Make compiled this file once. The isolated Make build, independent link using the original function, complete image prediction and actual production ELF agree with zero excluded bytes. Of 1152 changed bytes, 803 are in the function slot and 349 are metadata. The symbol comparison accounts for 22 reordered entries and the new function size. All 1,454 unrelated objects, 5,947 other named functions and 189,088 protected data bytes remained fixed.

| Section | Byte-exact | Address drift | Still different |
| --- | --- | --- | --- |
| Total | 5,003 / 5,527 (90.52%) | 0 | 524 |
| Game | 4,330 / 4,854 (89.20%) | 0 | 524 |
| Init | 492 / 492 (100%) | 0 | 0 |
| Debugger | 181 / 181 (100%) | 0 | 0 |

**248 further matches** reach 5,251 / 5,527. All earlier private holds remain uncredited.

- Production ELF SHA-256 `64a66a2f1faa059732004d878cc6d7f75964d74e8bf8163be94e8051beca2532`
- Private evidence archive SHA-256 `f6c131b1caff87a49cc70506c8e039ff49b0d88d8e5c565bb42211ee231de684`
- [Replay tests](../../tools/tests/test_game_elevated_effect_bursts_150f1d10_match.py) use the N403 local bank.

The sampled host scene output contains an empty stub. Its relationship to the active host build remains unverified. The host checkout, Release build and saves were untouched. The checks cover linked N64 code and bounded call behavior. Gameplay, audio playback, visual and hardware acceptance remain open.

## Next function

[The dispatcher's last branch](../../conker/asm/nonmatchings/game_A9D90/func_1507D754.s#L252) calls `func_151D22B0` at `0x1507DB14` with the same argument setup. The [generated_1FA770.c](../../conker/src/game/generated_1FA770.c) placeholder has 258 differing words in its 260-word slot. Start with the 408-byte frame and seven calls, including `func_1515080C` at `0x151D244C` and `func_15152190` at `0x151D2534`.
