# 3053. Textured trail renderer in `func_151D1C98`

On 2026-12-14, N413 replaced the zero-return stub in `conker/src/game/generated_1FA770.c`. All 361 linked words from `0x151D1C98` up to `0x151D223C` match the US ROM. The raw IDO output has the original length and 232-byte frame. It matches 153 words directly and uses 208 checked word replacements.

## Caller and data

`func_151D1448` allocates a 32-byte payload and a ring of 40-byte samples. It selects update 17 and draw 18. The draw callback shares the sample and configuration layouts with the update. At `0x15147CF8`, `func_15147C4C` dispatches through `D_8008A2A4[18]`. The pointer is at `0x8008A2EC`, ROM offset `0x22EDAC`. The actor, display list cursor and signed 16-bit view arrive in A0 through A2. The returned cursor goes back to the dispatcher.

With fewer than two samples the callback returns immediately. Otherwise it requests 32 bytes per ring slot plus 160 bytes and returns the original cursor if the allocation fails. It sets the texture and render state, then walks the samples from newest to oldest. Each pair of vertices straddles its sample along the horizontal normal scaled by the sample width. Both vertices receive the high byte of the product of the sample and configuration levels. Each segment reuses the previous pair and emits two triangles.

## Texture wrap

The alternate source under `CBFD-Recompiled` helped recover the loop. The original stores determine which vertices to adjust. When the next phase is higher, the callback copies the last 32 bytes forward. It then subtracts 8,192 from the T coordinate of each **original** vertex. Both stores use the cursor displacement `-0x16` before advancing by one vertex. The duplicates keep their coordinates for the following segment. A two-sample test detected the earlier draft that adjusted the copies instead. The four differing byte offsets were 42, 58, 74 and 90. That draft received no credit.

## Object and register checks

- All six call positions and all 12 relocations agree before padding. Both object builders reproduced the original slot and preserved the other 51 functions and constant pool. The previous 772 guard rows for this owner are unchanged. Every one of the 208 new guards rejected a stale expected word. There are no insertions, branch distance edits or relocated literals.
- IDO forms each of the first two sample addresses twice. The original shares the sums, reloads the state pointer at SP+228 for each sample and leaves a latency nop between the Y conversion and store. The position copies occupy SP+204 through SP+227. They leave the state pointer intact. Three address additions commute operands.
- The register map touches 181 words. Scheduling changes touch 90, including 63 that also change register fields. The private register analysis compared 514 operand origins across the branch edges, likely delay slots, call clobbers and loop. It checks register dependencies. The guest and native suites cover memory effects.
- Fifteen GNU links across five layouts agreed. The checks rejected 361 single-word mutations, 96 wrong symbol bindings and nine changes to the dispatcher, table or providers.

## Execution and production build

- The guest ran 624 profiles each on the original, raw and padded code, reaching every word. All 1,872 runs agreed on final memory, ordered nonstack writes, calls and return values. Each stream included 144 allocation failures and 260 calls to the linked `memcpy`. The five rendering helpers used models. The six provider slots match all 339 words. The tests detected all 40 removed stores, including cursor updates. Original and padded interpreter state also agreed across 3,280 interrupted runs. The raw code can reorder private stack accesses.
- SDK32 exercised the C renderer directly and through its C dispatcher at O0, O2 and O3 with strict aliasing and UBSan traps. All 1,728 positive entries passed and all 30 intentional errors were detected. This harness modeled the helpers and instrumented the explicit copy.
- Production Make rebuilt one owner. The complete ELF matched the private build, independent link and prediction. Of 1075 changed bytes, 1073 were in the function and 2 in symbol metadata. All 1,454 other objects, 5,947 other named functions and 189,088 protected bytes across 720 owners stayed fixed. Image size and conversion totals were unchanged.
- Seven focused tests passed in both the embedded tools checkout and the isolated sibling overlay. Shared checks covered 11,259 existing helper and fixture fingerprints. Prior broad suites were reused. All 358 existing changes in the separate tools checkout were preserved. The scoped graph refresh retained the previous IDs and checked the dispatcher and six calls.
- The sampled PC scene still has an empty generated function. Its active build provenance remains unknown. The host checkout, frozen Release artifacts and saves stayed untouched. Gameplay and hardware rendering remain untested.

## Evidence and handoff

Local evidence is under `conker/build/game-next-function-151d1c98-n413-private`.

Production ELF SHA-256 `9a516e12dd39617640b215f6f834b8ab2a5f6a04afd198fde396c4be06bf9b3b`

Private evidence archive SHA-256 `d82cb7897327ca1c26a93ee7aad54baf3c719e5a7ff47786339a22c08f9ed705`

Total **5,013 / 5,527 (90.70%)**, Game **4,340 / 4,854 (89.41%)**, zero address drift and 514 still different. **238 more** exact functions reach 5,251 and the 95% goal.

Three zero-return stubs remain in this file. Next is `func_151CDE20` at draw selector 9. Its 407-word slot has 390 differing words and a 192-byte frame. Its dispatcher and six direct providers match. This candidate and previous private holds remain uncredited.
