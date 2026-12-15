# 3087. Paired attachment constructor

2026-12-15 · N449 · [generated_124260.c](../../conker/src/game/generated_124260.c)

## Result

`func_150F6DE4` replaces a three-word zero-return placeholder. All 162 words match retail from 0x150F6DE4 through 0x150F7068, ROM [0x124294, 0x12451C). IDO emits the complete instruction set with the original 304-byte frame. Of those words, 73 are in their final positions. The [ledger](../../conker/retail_word_patches.us.csv) reorders 89 positions using the original instructions and their relocations. This is a guarded match.

## Owner and children

The only direct call in the retail scan occurs at 0x1509D2D8. The [caller](../../conker/src/game/generated_C9EC0.c) remains a stub. In retail, `func_1509D180` skips a null owner, passes the owner to this constructor and forwards the result, owner and 0x1B to `func_1514EC1C`. The graph distinguishes the retail call from the current C.

The constructor records the owner and its identity byte at +0x3B, clears the two child slots and a state byte, then requests a 120-byte payload from `func_15149130`. On allocation failure it returns null. On success it copies the payload into the parent at +0x28. The remaining 106 bytes of that copy come from the existing stack contents. They have no fixed C value.

Both children use the same 112-byte descriptor. The first receives a blue color quartet and the second a red one. The constructor keeps the returned handles at parent offsets +0x30 and +0x34, including null returns. It reloads the parent's +0x0C and +1 bytes before the second call. The descriptor retains bytes +0x67, +0x6A and +0x6B. The child calls share the vector at D_800A5480 and a 1511.0f extent. The [Makefile](../../conker/Makefile) binds the one verified 0x44BCE000 literal to D_800A1BB0.

## Evidence

- The first candidate emitted 162 words with a 312-byte frame and 104 differences. Recovering the literal and local declaration order restored the 304-byte frame, both object offsets and all saved-register locations.
- The raw and retail schedules differ only between word indices 39 and 131. Relocating the vector address, descriptor pointer, vector destination and two argument preparations changes 89 positions. The permutation check accounted for all 89 pairwise crossings. Each involved an independent register operation and preserved the order of memory accesses. The same instruction and relocation pairs produced retail under five placements and 15 GNU links.
- Both padders agreed on the object. They rejected 12 stale instruction or relocation controls. All six neighboring functions stayed fixed. The [test](../../tools/tests/test_game_paired_attachment.py) covers 48 seeded MIPS cases, 128 native 32-bit cases and every instruction. The guest compares all 120 copied bytes against seeded memory. The native harness checks the initialized fields and transports the retained bytes without assigning them a fixed value.
- Both isolated and installed suites passed all 80 tests and rejected 15 deliberate behavior changes each. Shared checks passed in both namespaces with 11,357 unchanged helpers and fixtures fingerprinted. The dirty standalone tools checkout remained untouched.
- Private Make and production Make each compiled one owner. All 1,454 other objects, 5,947 other named functions and 189,088 protected data bytes stayed fixed. The complete ELF matched the independent prediction with no exclusions. Of 521 changed bytes, 497 are code and 24 are metadata (13 in .symtab and 11 in .strtab). Three names changed order. Only the target grew. The production map matched, and the next Make plan scheduled no compiler invocations. A final comment placement adjustment preserved the exact build commands.

Production ELF SHA-256 `fadd4fe6dd1bc11d5a4f7ef8485ee63ff6bef2491288aeae8f29b8bbee70608f`. Private archive SHA-256 `d023021207a9fbfe01493bde67906d6d4de92647a00329cde19ac1d3e0234ee1`.

## Status and next work

Total **5,049 / 5,527 (91.35%)**, Game **4,376 / 4,854 (90.15%)**, Init 492 / 492 and Debugger 181 / 181. Address drift is zero. Of 478 remaining differences, 202 matches reach 5,251.

The sampled host output contains empty bodies for the constructor, the caller and both effect factories. Active host provenance and gameplay remain unverified. No host source, saves or Release artifacts changed.

Next inspect `func_150F706C` in the same owner. The 169-word slot has four exact providers. The [table](../../conker/asm/data/22EF80.rodata.s) includes the function at 0x8008A5F4. The retail scan found no direct JAL caller.
