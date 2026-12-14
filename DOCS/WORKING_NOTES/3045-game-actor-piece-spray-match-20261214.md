# 3045. Seven actor pieces and spray in func_151CFA4C

2026-12-14 · Game · N405

## What matched

[The recovered C](../../conker/src/game/generated_1FA770.c#L636) replaces the zero-return placeholder in [the 374-word slot](../../conker/asm/1FA770.s#L2728) from `0x151CFA4C` to `0x151D0024` exclusive. The function captures an origin 200 units above the actor, returns early if there is no matrix, and otherwise emits seven pieces with resource IDs 111 through 117. It then requests spray, a surface effect and a ground-based effect. The IDO expression and the explicit native pitch draw both consume the pitch value before sampling speed.

The [production dispatcher](../../conker/asm/nonmatchings/game_A9D90/func_1507D754.s#L84) supplies channel 255 and context 1 at `0x1507D88C`. The [other retail caller](../../conker/asm/50D80.s#L5611) loads a stack byte for the channel at `0x150289B0`. Its current placeholder omits that call. The aligned ROM scan found both calls and no direct pointer to this entry. All ten providers match their complete slots.

## Compiler and binding checks

The final linked function matches all **374 words**. IDO emits **256** matching words directly, with the original 584-byte frame and 16 call sites. The remaining 118 words use a different register allocation. The first three rename the matrix temporary before the first call. The other 115 form one permutation of caller-saved temporaries after that call. A separate 20 relocation guards map ten packed float literals to the individually named retail addresses starting at `D_800AB028`. Those bindings already agree numerically in the retail layout. All 138 new rows reject stale input. There are no inserted, omitted or rescheduled instructions, alignment words or new assembly providers.

The existing 305 guard rows in this object stay intact. The C shares the previous spray declaration and gives `D_800AAF9C` its three-float row type. The adjusted argument in `func_151D10E4` produces the same object code. The surface descriptor uses the receiver's three-float array, checked against `generated_17CAF0.c`. Both padders, all 40 relocation records, 15 independent GNU links over five layouts and the assembly substitution check passed. All 51 neighboring routines stayed fixed. Six existing IDO pointer warnings remained unchanged.

## Behavior and build evidence

- Retail, raw and padded MIPS runs agreed across 112 cases each. These included 48 caller-window cases per stream and all 76 calls on the active path. The checks cover matrix changes, callback order, channel truncation, unsigned random draws, negative pitch, descriptor bytes and untouched stack padding. The suite also checked 1,701 interrupted prefixes and rejected 20 instruction mutations.
- The 32-bit native harness replayed 54 vectors at each of three optimization levels with strict aliasing and UBSan traps. All 162 runs passed and 36 negative controls were effective. These tests use controlled providers. They do not establish visual or hardware acceptance.
- Both tools environments passed seven fresh tests. The second used an isolated overlay. Fingerprints covered 11,187 unchanged helpers and fixtures. The broader earlier suites were reused. The final private Make and ordinary production Make each compiled just this owner.
- The complete ELF matched the independent substitution link and prediction with zero exclusions. Of 1316 changed bytes, 1264 belong to this routine and 52 to metadata. The ELF size, 1,454 other objects, 5,947 other named functions, 189,088 protected data bytes and conversion rows stayed fixed.

The production ELF SHA-256 is `ce0482375f78cf0508f69cca176756f257e98478dd21202749ff985a4b6f5a04`. The private evidence archive SHA-256 is `f52f2e9f5fcc9962f2a5974e65603c695d1f8209fabc82774879c184634d0a72`. The graph refresh covers the owner and its new tools. The sampled PC-port scene still contains an empty stub. Active host build provenance remains unconfirmed. No host build, Release artifact or save changed.

## Progress and next target

Total **5,005 / 5,527 (90.56%)**. Game **4,332 / 4,854 (89.25%)**. Init and Debugger remain at **492 / 492** and **181 / 181**. Zero functions have address drift and 522 still differ. **246 more** matches reach the 95% threshold of 5,251.

Of the 11 remaining zero-return placeholders in this file, [func_151D09A8](../../conker/asm/1FA770.s#L3751) has a live [direct caller](../../conker/src/game_981E0.c#L1879). Its 332-word slot differs in 328 words. The caller at `0x15071A4C` and all ten providers across 12 call sites match. Start by tracing the actor argument, the 488-byte frame and the order of the random draws. This audit adds no matching credit.
