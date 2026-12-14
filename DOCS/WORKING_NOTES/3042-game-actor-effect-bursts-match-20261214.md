# 3042. Actor effect bursts in func_150BE494

2026-12-14 · Game · N402

## What changed

The last function in [generated_EB340.c](../../conker/src/game/generated_EB340.c) now configures a point burst, a model burst and three localized trails. Its old body returned zero. The recovered signature is `void func_150BE494(struct127 *actor, u8 channel, s32 context)`. It exits on a null actor. Otherwise it averages the actor's XZ and Y scales before asking for the origin, dimensions and ground record.

[The original caller](../../conker/asm/nonmatchings/game_A9D90/func_1507D754.s#L89) passes the actor, channel 255 and context 1 at `0x1507D8A4` and ignores the return register. Its full 252-word assembly slot is unchanged. The aligned scan found one direct call and no literal address words. All five service providers match their original slots.

- `func_1515C244` and `func_1504715C` supply the origin and ground result.
- `func_1515080C` receives the 15-argument point request with identity 11. `func_15152190` receives the model request with its separate tables.
- `func_15153F18` uses the same angle, trail and surface records for selectors 0, 2 and 10, in order. The IDO declaration describes the pointer and byte carried in the third and fourth argument registers. The native 32-bit declaration follows the existing provider's two word-sized parameters. Both versions produced identical IDO objects. The native test checks the values at the call boundary with a controlled provider.

## How the match was established

The slot spans `0x150BE494` through `0x150BE84F` (ROM `0xEB944` through `0xEBCFF`). The 352-byte frame and 238-word body match. The final word is zero alignment outside the function symbol. IDO emits **207 / 238 words directly**. The unchanged Make recipe also compiles the alternate float profile for neighboring `func_150BE2E8`. Both compact objects retain all seven neighbors. The two padding tools agree and the generated object matches substitution of the independently assembled original.

Five independent argument setup instructions move forward in the original schedule. In zero-based word indexes the successive moves are 154 to 152, 158 to 156, 162 to 160, 183 to 164 and 206 to 205. Checking all 26 crossings found no register dependency or change to memory and call order. The raw and original multisets of instruction and relocation pairs agree. The [guard table](../../conker/retail_word_patches.us.csv) keeps the 52 previous owner rows and appends 31 expected-word checks, including relocation checks. There are no inserted or omitted instructions. The unguarded build differs at exactly those 31 positions. Every stale opcode and stale relocation test failed as intended, for 62 rejections.

- Fifteen GNU links across five address layouts checked seven calls and eighteen high/low address pairs. All 43 individual binding mutations were detected.
- Eighty MIPS profiles ran against the original, raw C and padded code, including 16 through the literal caller window. All 240 runs, 747 interrupted prefixes and 14 mutation checks passed. Five external services supplied controlled replies.
- Forty vectors passed at each of three optimization levels in the 32-bit SDK harness, with strict aliasing and undefined behavior traps. All 30 native negative controls were effective.
- The embedded tools and an isolated overlay of the separate tools checkout each passed seven tests. Each cold run compiled the baseline and candidate in both profiles. The shared checks verified 11,160 existing files. The replay uses private local inputs and prior full-image evidence. Fresh post-install checks in both environments verified the live source, inputs and complete image.

## Production result

Ordinary Make used two IDO invocations with the existing flags and no forced old targets. The new image agrees with the isolated Make build, the link using the original body and the complete prediction, with no excluded bytes. All 1,454 other linked objects, 5,947 other named functions and 189,088 protected data bytes are unchanged. The 1242 changed bytes comprise 771 in the function slot and 471 in metadata. The symbol comparison accounts for 60 reordered entries and the new body size. The ELF length is unchanged.

| Section | Byte-exact | Address drift | Still different |
| --- | --- | --- | --- |
| Total | 5,002 / 5,527 (90.50%) | 0 | 525 |
| Game | 4,329 / 4,854 (89.18%) | 0 | 525 |
| Init | 492 / 492 (100%) | 0 | 0 |
| Debugger | 181 / 181 (100%) | 0 | 0 |

The conversion counts stay fixed. **249 additional matches** reach 5,251 / 5,527. All earlier private holds remain uncredited.

- Production ELF SHA-256 `652f4526c7da82c06721c43382afd6874b760bde0f97e8de2e9a33749bd6a0d8`
- Private evidence archive SHA-256 `24f4bed1da7bb418c5d914754b88e3fffb120cc182416f0e778da0b16235183d`
- [Replay tests](../../tools/tests/test_game_actor_effect_bursts_150be494_match.py) use the local N402 input bank.

The sampled host scene output still contains an empty stub. Its relationship to the active host build remains unverified. The host checkout, Release build and saves were untouched. These checks establish linked N64 bytes and bounded call behavior. Gameplay, visual and hardware checks remain open.

## Next function

[The same assembly caller](../../conker/asm/nonmatchings/game_A9D90/func_1507D754.s#L60) passes the same three arguments to `func_150F1D10` at `0x1507D838`. The [generated_11C2B0.c](../../conker/src/game/generated_11C2B0.c) placeholder still differs at 245 of 248 slot words. Start with the 240-byte frame, the point call at `0x150F1FF0` and model call at `0x150F20CC`. Verify all 11 calls independently.
