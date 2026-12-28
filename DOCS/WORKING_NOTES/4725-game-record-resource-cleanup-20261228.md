# Game record resource cleanup - 2026-12-28

[releaseRecordResources](../../conker/src/game/generated_1BA1D0.c#L1820) (func_151904BC) now emits 20 of 23 words directly, up from 18 in [Note 274](274-game-callback-resource-cleanup-match-20260927.md). A callback pointer at US ROM offset 0x234720 references this slot. The record is the owner argument to stopMatchingActorSounds. The signed word at record+0x10 is the sound key.

The default assembler filled the null branch delay slot with a sound key load and used a branch-likely. The IDO option -Wab,-no_branch_target reproduces retail's ordinary branch and empty delay slot. Only words 10 through 12 still need reordering, including the callback HI16 relocation. Combining this option with the existing -Wo,-nordstore profile disturbed four words in func_151918BC. Make therefore selects the branch profile only for func_151904BC. The original paired profile still matches all 49 words of func_151918BC.

Run python3 -B scripts/verify-record-resource-cleanup.py from the repository root. The 128 guest cases per stream check both raw IDO and retail code. Hooks change the link between reads, the key after release and the resource index during sound cleanup. They verify call order and arguments with simulated callees. The native fixture passed 64 cases per profile at -O0, -O2 and -O3. The naming audit verified 802 symbols.

Against ef931cb84, all 61 default raw functions retained code and bindings. Only this owner's Make commands changed. Independent and production links preserved all 1,475 fitted objects, ELF with 20,292 symbols, map, binary and progress CSV. All 5,919 linked functions match without drift and 132 assembly entries remain. The complete 67,108,864-byte US ROM matches SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a.
