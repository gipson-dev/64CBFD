# 3089. Player status resolution

## Result

Replaced the zero-return placeholder and commented draft for [`func_1507D4F8`](../../conker/src/game_A9D90.c) with a void routine taking a 32-bit actor index. IDO matches all 151 words at 0x1507D4F8 through 0x1507D753, ROM 0xAA9A8. No new patches, profile overrides or assembly substitutions were needed.

## Interface and behavior

The retail Game scan found nine calls in six functions. The exact callers are [`func_1506B370` and `func_1506D538`](../../conker/src/game_981E0.c) and [`func_1507CD64`](../../conker/asm/nonmatchings/game_A9D90/func_1507CD64.s). The six other sites are retail evidence only. They belong to `func_1504A730`, `func_1507C8FC` and `func_15097A8C`.

- Retail saves the incoming word at SP+0x30, loads a signed halfword at SP+0x32 for the [status helpers](../../conker/src/game/generated_B21B0.c) and indexes the 812-byte actor array with the full word. The draft's signed short parameter lost that distinction.
- Unless bit 0 of `D_8008FDBC` is set, the routine writes 1 to field 4. It then reads field 3. A nonzero result updates field 5 and clears the actor halfword at +0xB2. Depending on the mode and flags, it passes that actor to [`func_1507D1D8`](../../conker/asm/nonmatchings/game_A9D90/func_1507D1D8.s), sets state 10 or submits a scene transition. The local declaration now takes the actor pointer consumed at +0x31C.
- A zero result either sets a player bit or calls `func_1509C3A0`, updates fields 5 and 2, and requests scene 0x18. The final path conditionally decrements the byte at `D_8008FD94`, sets state 10 and decrements `D_800BE618`. The signed byte accesses to `D_800E0C20` and `D_8008FD94` use offset zero of the existing word declarations.
- The penultimate version differed at words 138 through 140. Explicit volatile accesses preserve the retail byte store before reloading the state pointer. This is an instruction ordering constraint. No concurrency assumption is needed.

## Verification

- The five-stage Make recipe retains the assembly processor, layout padder and `jtbl_8009B884_game`. The original source reproduced its production object. All 15 other functions and the data pools matched before and after padding. The two complete file builds emitted identical diagnostics, including existing warnings in `functions.h`. All 48 relocations agreed in 15 GNU links at five address layouts.
- The [regression tests](../../tools/tests/test_game_player_status_resolution.py) check the linked target, three exact callers and all five helpers. The MIPS simulation covers 480 cases including a synthetic large slot in sparse memory. The guest executes 150 of the 151 positions. Word 50 is copied to the taken delay slot at 45 and skipped on the other path. Both copies match retail. Native 32-bit C covers 2,496 cases using only the 26 valid actor indices, including signed byte wraparound and changes made by helper calls.
- All 85 focused tests passed in the isolated and installed builds. Both rejected all 16 deliberate mutations. Shared checks passed in the embedded tools and an isolated overlay preserving the dirty standalone checkout. Rechecked 11,358 unchanged helper and fixture fingerprints. Other broad suites use previous receipts.
- Each Make build compiled one owner. All 1,454 other objects and 5,947 other named functions stayed fixed. The independent full-image prediction matched without exclusions. Of 494 changed bytes, 492 are inside the target and 2 record its symbol size. All 189,088 protected bytes across 720 owners matched. The final dry run scheduled zero compiler invocations.

Production ELF SHA-256 `4c4d6aeb920b4e2062a6901c76f896dc6b477ea81f10d181e32c523db5cb8afa`. Private archive SHA-256 `3a08ee57a419c603f7b12d3ff0084458844efec1c3ddea50361762dd353cf815`.

## Status and next work

Total **5,051 / 5,527 (91.39%)**, Game **4,378 / 4,854 (90.19%)**, Init 492 / 492 and Debugger 181 / 181. Zero address drift. Of 476 remaining differences, 200 matches reach 5,251.

The sampled host output contains empty bodies for the target, three exact callers and five helpers. Active host provenance and gameplay remain unverified. No host source, Release artifacts or saves changed.

Next inspect `func_1507DB6C` in the same file. Its 184-word slot differs at 182 words. The call at 0x15019C84 in `func_15019BB8` and all three providers match retail. Check the two argument registers and the caller's delay slot before relying on the current placeholder declaration.
