# 3135. Random edge emitter in func_150E76D0

December 16, 2026

The 177 linked words at `0x150E76D0` match retail. [Note 937](937-game-random-edge-emitter-semantic-recovery-20261004.md) recovered the C behavior. This change adds one byte match and leaves the conversion count unchanged.

## Source and calling convention

[The emitter](../../conker/src/game/generated_113D60.c) takes an unsigned byte for opacity and signed halfwords for the two sizes. Retail loads them with `lbu` at stack offset `0xC3` and `lh` at `0xC6` and `0xCA` in a 176-byte frame. Its sole direct caller, `func_150E7290`, passes 255, 64 and 3 at the call at `0x150E74F8`. The complete caller still matches.

The first integer draw selects one of four edge positions. Each pair of variants copies its three tags as a structure before the second integer draw. The unsigned remainder selects the saved tag before a float draw supplies the other coordinate. Nested switches retain the original default branches even though the initial two-bit mask makes them unreachable.

The helper forwards the submission result in the N64 return register. This file still declares `func_1515548C` as returning a 32-bit handle. Its [definition](../../conker/src/game/generated_17CAF0.c) returns a pointer. The tests check the 32-bit result including null and high-bit values. A native 64-bit port must reconcile those declarations before relying on this interface.

## What the guards change

The previous compiler output occupied 155 words. The selected source emits 176. Of those, 169 pass through unchanged. The [patch ledger](../../conker/retail_word_patches.us.csv) checks seven source words.

- For variant 1, IDO branches to the common slot load and stores X in the delay slot. Retail stores X first, then branches past the common load and executes a copy of that load in its delay slot. Two checked rows at offsets `0x1C8` and `0x1CC` reproduce this order and add the copied load. Both sequences store X and read the slot once.
- The five earlier branches crossing this insertion each need one extra word of displacement. The original shared load stays available to the other paths.
- All seven stale-word controls failed at the intended offsets. The ten relocation records matched the assembly reference after accounting for the insertion. The complete owner matched at five link placements and all 28 neighbors were unchanged.

## Verification

The [edge tests](../../tools/tests/test_game_random_edge_emitter.py) exercise all four variants, high-bit selectors, callback mutation, descriptor contents and untouched bytes, null pairs, and return forwarding. Each instruction stream ran 144 cases at two stack alignments. Retail covered 169 of 177 words and raw IDO covered 168 of 176. The eight skipped words are three unreachable default branches with their delay slots and two duplicate constant loads bypassed by branch-likely instructions. All 26 deliberate instruction changes were detected.

Native fixtures ran at `-O0` and `-O2`, including a connected dispatch through both emitters. Both the isolated and installed suites passed 263 tests with no skips. Both tools checks passed and 11,402 unchanged helpers and fixtures were verified again.

The ordinary production build recompiled one owner. All 1,454 other objects and all 189,088 protected data bytes remained unchanged. The entire ELF matched the independent prediction without exclusions. The 532 changed bytes consist of 531 in the emitter and 1 in its symbol size, which grew from 620 to 708 bytes.

- Production ELF SHA-256 `c0329d351589d875117216de9a34621616fbc24db2b0c2a90b236dbd79cd14c7`
- Private evidence archive SHA-256 `953d3e5c5827025c3ff42c19bd27a66c821faf3386534fa2083dd8848240323d`

The recount reached **5,099 / 5,527 (92.26%)** overall and **4,426 / 4,854 (91.18%)** in Game. Init remains 492/492 and Debugger 181/181. There is zero address drift. Of the 428 remaining differences, 152 more matches reach the 95% threshold of 5,251 functions.

## Next work

Two slots in this file still differ. Check the 224-word `func_150E8D5C` next, followed by the 208-word `func_150E93DC`. Both need independent validation.

The sampled PC-port generated source has empty bodies for this function and its caller. Its use in the active host build remains unverified. The port, frozen Release and saves were left alone. No gameplay or hardware validation was performed.
