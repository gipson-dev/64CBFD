# 3044. Actor sound and spray in func_151D22B0

2026-12-14 · Game · N404

## What matched

[The recovered C](../../conker/src/game/generated_1FA770.c#L957) replaces the zero-return placeholder at the end of the file. The [original routine](../../conker/asm/1FA770.s#L5485) occupies the slot from `0x151D22B0` to `0x151D26C0` exclusive. IDO emits all 259 instructions directly, including the return delay slot. The final zero is alignment outside the function. The 408-byte frame, 35 relocation records, all seven calls and the other 51 functions in the object agree with the reference. No word guards were added. The owner's 305 existing guards and the compiler profile are unchanged.

[The dispatcher's call at 0x1507DB14](../../conker/asm/nonmatchings/game_A9D90/func_1507D754.s#L252) passes the actor, channel 255 and context 1. The aligned ROM scan found this single direct call and no literal target address words. The 252-word dispatcher and all seven providers match their original slots. The caller ignores the return value.

## Ordering and data

The null actor path does nothing. For a live actor the two audio calls precede sampling the mean XZ and Y scales. The origin and ground queries run next. The point burst receives the ground record and both scaled values, including the signed zero produced by multiplying the mean by zero. The model burst and spray each copy the origin again. The spray builder leaves the final word at offset `0x84` untouched, as anticipated by [the provider](../../conker/src/game/generated_17CAF0.c#L880).

The separate candidate represented the descriptors as scattered stack variables and pointer-sized temporaries. The recovery uses the provider field layouts. With all three descriptors declared at function scope, 178 of 259 instructions landed at the correct offsets. Declaring each record in the block where it is submitted reproduced the full instruction order. The working file uses the repository's LF format to avoid IDO carriage-return diagnostics. Six pre-existing pointer warnings in earlier routines remain.

## Verification

- The raw body and relocations equal independently assembled retail code. Both padding paths agree, and inserting the original function into the old object yields the same complete object. Fifteen GNU links across five placements checked seven callees and fourteen data addresses. All 35 binding mutations were detected.
- The original, raw and padded MIPS streams passed 240 executions over 80 profiles, including 16 through the original caller window. The tests covered null actors, channel truncation, signed scales, provider side effects and the untouched bytes in the spray. All 816 interrupted memory prefixes agreed and all 18 deliberately changed instructions failed the checks.
- The 32-bit native tests passed 40 vectors at each of three optimization levels with strict aliasing and undefined-behavior traps. All 30 negative runs failed as expected. These tests control the services and establish the caller interface and record contents. Gameplay and hardware behavior remain untested.
- The [seven targeted tests](../../tools/tests/test_game_actor_sound_spray_151d22b0_match.py) ran in the embedded tools checkout and in an isolated copy of the sibling tools. The real sibling's changes were preserved. The checks verified 11,178 shared file fingerprints and reused prior broad-suite results. The installed checks repeated input and image verification.
- The ordinary build compiled one owner. Its image matched both the independent link and the prediction over every byte. Of 997 changed bytes, 866 were code and 131 were symbol metadata. All 1,454 other objects, 5,947 other named routines and 189,088 protected data bytes stayed fixed. Conversion rows did not change.

The installed ELF's SHA-256 is `6930cab994a6cf39d68802ffb82f0cd6a288d658cd86c1a4b5cda8775332a587`. The local evidence archive's SHA-256 is `0fb34e4ee7c171bac19171aabf4a092528b6ee5bad985cf33bd406c1cc999a4e`. The graph refresh covers this owner and the task tools. The sampled PC-port scene still has an empty stub. The active host build's provenance was not established. No host build, Release artifact or save was changed.

## Progress and next target

Total **5,004 / 5,527 (90.54%)**. Game **4,331 / 4,854 (89.23%)**. Init and Debugger remain at **492 / 492** and **181 / 181**. There is zero address drift and 523 functions still differ. Another **247** matches reach the 95% threshold of 5,251.

[The next spray caller](../../conker/asm/1FA770.s#L2728), `func_151CFA4C`, still differs in 370 of 374 words. All ten of its helpers match. The dispatcher at `0x1507D88C` is live in production. The call at `0x150289B0` appears only in retail because `func_150265CC` still differs at that site. Exercise both original caller windows separately, then check the order of the random draws and the spray submission at `0x151CFED8`. No new credit applies to this next target.
