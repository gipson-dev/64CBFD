# 3103. Pause overlay callback

2026-12-15 · N465 · `func_151EB06C` · `conker/src/game/generated_215960.c`

All **561 words** of the slot-zero callback now compile directly from C. The US ROM span is `[0x21851C, 0x218DE0)`. The previous zero-return placeholder differed in 542 words. No word patches, insertions or omissions were needed.

## Control flow

`func_151E8620` calls `D_8008FFC0[0]` at `0x151E8654` and takes the returned display-list cursor. The pointer at ROM offset `0x234A80` is `0x151EB06C`.

- The unpaused multiplayer path conditionally submits the HUD. On dismissal the callback releases the two cached models when the first exists, clears the first pointer and resets the fade and delay. Retail leaves the second pointer untouched.
- The first eligible frame in mode 4 decrements references for a range of 360 resources. In scene 19 the first 72 entries exclude IDs 0x1647–0x1649 and 0x1653–0x1655. The second loop starts at index 78. The five-frame delay uses a signed byte. The signed halfword fade rises by 32, capped at 255 after narrowing.
- The overlay requests eight common images. Multiplayer requests two more and submits the alternate panel. Single-player computes the amount from field 6, event flags, the object count and a conditional adjustment. Field 3 supplies the lives counter. The routine places the model and digits using a strict power-of-ten comparison, including the original behavior at 10 and 100.

## Allocation failure and integration limits

The first model constructor can return null. When the amount is positive and that model is absent, the original routine reads the previous contents of SP+0x8C for the horizontal offset. The retail compiler path preserves that behavior. **GNU C builds initialize the offset to −16** for a deterministic one-digit fallback. This is an explicit native choice. The MIPS fixture varies the incoming stack word independently across all four allocation outcomes.

There are 33 calls to 15 distinct helpers. The linked addresses and original call sequences were checked for all sites. Thirty calls reach byte-exact providers. `func_151E89A0` remains a nonmatching HUD implementation. `func_150900F0` and `func_151EA15C` still return zero in the current project. The tests intercept helper calls and check their arguments, return cursor use and ordering. Full rendering still depends on those routines.

## Verification

- The raw IDO, processed and padded bodies match after binding all 165 relocation sites. The 152-byte frame, saved registers, local homes and three IDO scheduling boundaries were retained. Both cached model globals now use the existing owner pointer type. All 26 neighboring bodies and the constant pools remained fixed.
- Fifteen GNU links across five placements checked the raw object, padded object and independent layout reconstruction. The compact owner places `func_151E89A0` and `func_151EA15C` at different offsets from their retail slots. Each raw link was checked using its actual symbols. All padded links used the prescribed slot layout.
- `tools/tests/test_game_pause_overlay.py` covers 121 cases in the original MIPS and native SDK32 harnesses, plus 12 guest stack-seed combinations. The menu notice fixture now extracts its shared descriptor and prototypes separately. All 137 focused tests passed in the isolated overlay and installed checkout. Each suite detected 16 deliberate mutations. Both tools checks passed and 11,371 unchanged shared helpers and fixtures were fingerprinted. Earlier broad suites were reused.
- The isolated Make link, independent image prediction and ordinary production build agree byte for byte. Of 1756 changed bytes, 1731 belong to the target code and 25 to ELF metadata. A three-name permutation and the target size account for the metadata. No ranges were excluded. All 1,454 other objects, 5,947 other checked function bodies and 189,088 protected bytes remained unchanged. The next Make plan scheduled no compilations.
- The scoped Graphify refresh retained all 110,532 prior node IDs and 33 audited interior annotations. The sampled PC recompilation file has empty bodies for the dispatcher, callback and 15 helpers. Its active build provenance remains unverified. Host source, Release output and saves were untouched. No gameplay or hardware validation was performed.

## Progress and next target

The production recount gives **5,065 / 5,527 (91.64%)** overall and **4,392 / 4,854 (90.48%)** in Game. Init remains 492 / 492 and Debugger 181 / 181. With zero address drift and 462 differences, **186** more matches reach 5,251.

Next recover `func_151EA15C` in the same file. The placeholder differs in 804 of 808 words. All 22 outgoing calls reach six exact helpers. The three caller windows below match the original. When the signed byte at offset 0x42 of `D_8008FDD4` is 11 or 12, a nonzero fourth argument returns the input cursor immediately. Preserve that mode distinction when recovering the body. No credit was taken for this next routine.

| Caller | Call site | Second argument | Alpha | Fourth argument |
| --- | --- | --- | --- | --- |
| `func_151EB06C` | `0x151EB90C` | 133 | `D_8008FDCC` | 1 |
| `func_151EB930` | `0x151EB94C` | 106 | `D_8008FDCC` | 0 |
| `func_151EC648` | `0x151ED058` | 106 | 255 | 0 |

| Local artifact | SHA-256 |
| --- | --- |
| Production ELF | `95b58061fd34973a4c8ef39eab5f4be25dcd5567da4ec0aaeb943fccd8003938` |
| Private evidence archive | `b5c563e01f95da1862285225e033ee10a8626f4576b7bb6ad31f541e27c4ca38` |
