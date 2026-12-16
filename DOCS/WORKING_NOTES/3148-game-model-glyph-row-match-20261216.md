# 3148. Model and glyph row

On 2026-12-16, `func_150FAE18` replaced the last zero-return placeholder in `conker/src/game/generated_126F60.c`. The production image now matches all **18 function slots and 6,672 bytes** from `0x150F9AB0` through `0x150FB4BF`. The recount reached **5,112 / 5,527 (92.49%)** overall and **4,439 / 4,854 (91.45%)** in Game. All 415 remaining differences are in Game, with zero address drift. Another **139** matches reach 95% at the current denominator.

## Calling convention and behavior

The original dispatcher at `0x15027AD0` reads a signed halfword lifetime from stack offset `0x662` and an unsigned channel byte from `0x773`. It supplies context 1 in the call delay slot and exits the case with a result of 1. The production caller `func_150265CC` is still a placeholder. The caller test executes the six original instructions in isolation.

The constructor asks `func_15157010` for a model. It then snapshots the eight halfwords at `D_800A1D20` even if the model allocation failed. Each low byte selects a glyph for `func_1515548C` at Y = 62 and X = −65 + 24.75 × index. Both providers copy 88 descriptor bytes. Successful requests receive the signed lifetime at model offset `0x120` or glyph offset `0x70`. A failed glyph request leaves the remaining attempts intact.

## Matching evidence

- IDO emits 220 instructions in a 288-byte frame. 103 words are already in position. The 117 expected-word guards reorder the same instructions and relocations without rewriting operands. A register and memory dependency check covered all 161 pairs that changed order within the two initialization sequences. No words were inserted or omitted.
- Five placements and ten GNU links verified the eight relocation sites. All 117 guards rejected stale words and incorrect relocations. The other 17 functions in the file stayed fixed.
- Raw and padded instructions each passed all 512 allocation masks and 24 original dispatcher cases. The tests run the original `memcpy`, simulate both allocators and check the entire descriptors, including untouched bytes. Table changes before and after the snapshot distinguish the local copy from a live table lookup. The native 32-bit fixture passed all 512 masks at both `-O0` and `-O2`.
- Two initial mutations changed OR of two zero registers to AND of the same zeros, preserving the result. Changing those inputs instead gave 18 detected mutations across the 18 sites.
- Both suites passed 326 tests. Two tools checks passed and 11,414 previous files were fingerprinted. Private and production Make matched the independent original-assembly link and complete image prediction. Of 708 changed bytes, 682 were code and 26 were ELF metadata. All 1,454 other objects and 189,088 protected data bytes were unchanged.
- The sampled PC-port scene still has an empty constructor and dispatcher. Host gameplay was not tested. Release files and saves were untouched.

The production ELF SHA-256 is `4b249a25521ee9901d4012bafdb52a7db4cd06b3f6b6ee52c339b91786dc2345`. The private archive SHA-256 is `325b2db8898dacf83399f0b67ccd3d85b756277f45a55b93ca669c10c156ee10`.

## Next

Verify the display-list output of `func_1512E5F0` in `generated_15BAA0.c` and its caller. The next candidate has no matching credit in these totals.
