# 3052. Ribbon strip renderer in `func_151CF380`

On 2026-12-14, N412 replaced the zero-return stub in `conker/src/game/generated_1FA770.c`. The linked 305-word slot from `0x151CF380` up to `0x151CF844` matches the US ROM. IDO emits 304 words and the original 160-byte frame. This match uses the existing guarded object builders.

## Source and caller

The constructor `func_151CEAAC` selects update and draw callbacks with index 15. The update in `func_151CEC54` fills a ring of 40-byte samples. The renderer uses the same payload and sample types. At `0x15147CF8`, `func_15147C4C` dispatches through `D_8008A2A4[15]` with the actor, an advanced display list pointer and a signed 16-bit view. The pointer at `0x8008A2E0` corresponds to ROM offset `0x22EDA0`. The caller returns the new display list pointer.

The renderer skips rings with fewer than two samples and linked owners whose word at offset `0x1D4` is zero. The other paths request 32 bytes per slot plus 160 bytes, then set up the color, combiner and render state. The original expects valid storage. There is no fallback for an allocation failure.

The write cursor points just past the newest sample. The first two vertices straddle its position. Each side gets the same displacement along the sample normal and the opposite lateral offset. The loop walks backwards to the oldest sample, wrapping at zero. Each segment adds two vertices, reuses the preceding pair, then issues `gSPVertex` and `gSP2Triangles`. Position components truncate toward zero and the flag is cleared. The other eight bytes in each vertex stay untouched.

The alternate source helped identify the loop and helper sequence. The original instructions resolve byte counts, signed indices, the halfword stores, floating-point operations and the two aggregate copies as the loop advances.

## Guard audit

- Of 304 IDO words, 169 agree at the original offsets and 178 remain unchanged after aligning the extra word. The 127 expected-word guards replace 126 words and insert one address calculation. The 645 existing owner guards are unchanged. No relocation changed.
- IDO folds the two loads of the older sample's offset into displacements 24 and 28. The original materializes their common base in A2 at word 276, then loads at zero and four. The normalizer derives the address from the first displacement, rebases both loads, and adjusts the four branches that cross the insertion. A2 is available after the display list cursor moves to S0.
- The checked register map follows the saved actor and cursor, ring indices, stack copies, GBI constants and float temporaries. Four unsigned address additions commute their operands. The schedule changes only the opening moves and three groups of independent loads, copies and arithmetic. Each original instruction is accounted for. All 127 altered expected values failed the padder checks.

## Verification

- Both object builders reproduced the target with all nine original relocations. All 51 neighboring functions stayed fixed. Fifteen GNU links across five layouts agreed. The checks rejected 305 changed words, 54 wrong bindings and eight altered caller, table or provider sites.
- The guest ran 624 profiles on each of the original, raw and padded streams. All 1,872 runs agreed on observable memory, access counts, the multiset of reads, ordered stores, calls and return values. The original and padded streams also agreed on full interpreter state across 2,436 interrupted runs. Raw load order can differ. Word 17 is unreachable because the taken branch skips it and the other path returns. Removing any of the 20 output stores or four stack cursor updates was detected.
- The SDK32 tests ran the C function directly and through its dispatcher at three optimization levels with strict aliasing and UBSan traps. All 1,728 positive entries passed and 27 negative controls were rejected. Both harnesses modeled the five rendering helpers. The linked provider slots were checked separately across all 282 words.
- Production Make rebuilt one owner. The whole ELF matched the private build and independent prediction. Of 884 changed bytes, 882 were inside the function and 2 in symbol metadata. All 1,454 other objects, 5,947 other named functions and 189,088 protected bytes across 720 owners stayed fixed. Image size and conversion rows were unchanged.
- Seven focused tests passed in each of the embedded tools checkout and isolated sibling overlay. The shared checks verified 11,250 existing helper and fixture fingerprints. Prior broad suite results were reused. All 358 existing sibling changes were preserved. The scoped graph refresh retained all prior IDs and checked the dispatcher and five direct calls. The assembly allocator receives no C matching credit.
- The sampled PC scene still contains an empty generated function. Its active build provenance remains unknown. The host checkout, frozen Release artifacts and saves stayed untouched. Rendering on hardware and gameplay remain untested.

## Evidence and handoff

Local evidence is under `conker/build/game-next-function-151cf380-n412-private`.

Production ELF SHA-256 `f430c1b77e49b27ea14e6cfc3d4b7283f58036364a3b422e2ac229d10b91dab5`

Private evidence archive SHA-256 `23302483d7819042d1d9d40e7a96c815d499478e97a21133d3f4d2a7257a7b2a`

Total **5,012 / 5,527 (90.68%)**, Game **4,339 / 4,854 (89.39%)**, zero address drift and 515 still different. **239 more** exact functions reach 5,251 and the 95% goal.

Four zero-return stubs remain in this owner. Next is `func_151D1C98`. Its 361-word slot has 348 differing words and a 232-byte frame. The same dispatcher selects it through `D_8008A2A4[18]`. All six direct providers match. This candidate and earlier private holds remain uncredited.
