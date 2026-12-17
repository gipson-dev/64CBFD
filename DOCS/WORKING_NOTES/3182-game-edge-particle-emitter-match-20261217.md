# 3182. Edge particle emitter in slot 88

December 17, 2026 · Game · `func_150B0D20` · `conker/src/game/generated_DDB60.c`

## Callback and ownership

`func_150B0C58` creates a record of type 88 with a lifetime of 300. It copies a 12-byte payload containing the owner, identity and a zero accumulator to offset `0x28`. The dispatcher `func_15149264` calls the record handler through `D_8008A4E8[88]` at `0x8008A648` (ROM `0x22F108`). Its indirect call at `0x151492B0` passes the record. All 13 direct calls in the callback lead to seven byte-exact providers.

An inactive owner or a stale identity byte at `0x3B` expires the record by writing -1 at `0x0E`. The byte at `0x124` selects a player context with stride `0x32C`. For kind 2, the callback compares the owner's speed against 1.35 times the context speed and requires the larger value to exceed 26. The rate and random span come from element 1 of `D_8009F860` and `D_8009F868`. The frame step scales the increment.

While the accumulator exceeds one, each emission consumes one unit even when allocation fails. A failed motion lookup uses `D_800A5480`. The owner heading supplies perpendicular axes for `func_150B0A60`, which samples the edge position and direction. The emitter subtracts scaled horizontal motion, then calls `func_151D9014` with 16 arguments, including lifetime 20–40 and alpha 155–255. Argument 12 is an integer zero.

## Match and guard

ROM `0xDE1D0–0xDE5A0` (exclusive end) contains 242 instructions and two unchanged zero words. The compiler produces the original 264-byte frame and 41 relocation sites. The nine new float literals start at `D_8009F874` (ROM `0x244334`). The Makefile binds this owner to that pool. All five neighboring slots and the sampler's five guards stayed fixed. Five of the six slots now match. `func_150B06B0` remains a placeholder.

Of the 242 instructions, 241 match directly. At byte offset `0x15C`, the guard requires `0xC6B20030` before substituting `0xC6920008`. The compiler loads `f18` from `48(s5)`. Retail uses `8(s4)`. Word 2 sets `s5` to the record and word 19 forms `s4 = s5 + 40`. Neither register is redefined before word 87 and the intervening random draw preserves both. The two loads read the same accumulator. Stale instruction and relocation controls were rejected. No instructions were added or removed.

## Verification

| Check | Result |
| --- | --- |
| Object and link | Both padders, 15 GNU links across five base layouts and independent image prediction passed |
| Guest execution | 889 cases per stream and 384 dispatch cases per stream. Each stream exercised 241 of 242 instructions. Word 30 duplicates a player index load on a path bypassed by the valid-owner branch. |
| Faults | 1,038 paired access prefixes checked |
| Connected random generators | 768 cases per stream with the original two generators. Other calls used models. |
| Native C | 126 cases each at `-O0`, `-O2` and `-O3` |
| Mutation controls | 21 instruction changes and 10 native source changes detected |
| Regression checks | 432 tests passed in each of the isolated and installed environments |

Production Make recompiled one owner. The installed ELF matched the isolated build and independent prediction without exclusions. The 775 changed bytes comprise 773 target code bytes and 2 function-size bytes in the symbol table. The other 1,454 objects and 189,088 protected bytes across 720 owners stayed identical. The next dry run requested zero compilations. The shared check fingerprinted 11,457 unchanged helpers and fixtures.

| Evidence | SHA-256 |
| --- | --- |
| Installed ELF | `2513ad042544e9e36501a2e63d7df41277ec3a61ddf85d11b630547818249404` |
| Private qualification archive | `6b8c531d7ca37c38732d73be464201880bf3779d7bc618b9536e44302a3f6a05` |

The sampled PC port source still has an empty callback. No gameplay or hardware test was performed. The port, frozen Release, saves and separate tools checkout stayed untouched.

## Progress

The installed recount gives **5,146 / 5,527 (93.11%)** overall and **4,473 / 4,854 (92.15%)** in Game. Init and Debugger remain exact. All 381 differences are in Game, with zero address drift. Another 105 matches reach the 5,251 needed for 95%.

Next, qualify `func_150D2924` in slot 50. Its 274-word slot differs at 260 words. All 11 provider calls resolve to byte-exact functions. Private drafts receive no credit.
