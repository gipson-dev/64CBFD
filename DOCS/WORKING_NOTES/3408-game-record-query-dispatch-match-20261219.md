# Note 3408 - Record query dispatch

## Dispatch and behavior

The type-3 entry at D_80088498[3] (ROM 0x22CF64) receives a selector, command and argument record from func_1509BE40. The 13 entries at 0x8009F568 dispatch commands 6 through 18. The callback checks actors and views, scans 25 actor slots, packs coordinates, reads record fields and tests active state.

## Byte comparison

The 152-byte frame and local offsets match. The compiler emits 316 instructions. Its shared result reload leaves later commands one word early, so only 42 words match at their original positions before adjustment. Seventeen checked rows restore the actor path reload, adjust branches and reschedule the field selector with its address relocations. One trailing pad word completes the 318-word slot. Three obsolete placeholder guards were removed.

Tools commit `448aeac1` checks the linked callback and jump table. The production and raw MIPS versions passed 960 cases each with controlled helpers and corresponding jump table offsets. Native 32-bit GCC at -O0 and -O2 passed the same modeled cases. All 22 regression tests passed. No live gameplay or hardware testing was performed.

## PC port caveat

Commands 6 and 13 expect actor or view tags. The dispatcher does not enforce this. With unsupported tags both MIPS versions read the prior stack contents at frame offsets 140 and 72 respectively, confirmed with three stack patterns per command. These are uninitialized reads in C. Validate tags before native use. Command 13 also assumes actor lookup succeeds. Native tests exclude those undefined inputs.

The predicted, isolated Make and production ELF SHA-256 is `a6bb4d51ee66e82a7307901dad667ff9bfd1f7c0fe46b0b931ab6c43325a0783`. No symbol reordering occurred. Checks preserved 5,925 other named functions and 189,088 protected bytes.

Total 5,360 / 5,513 (97.22%). Game 4,687 / 4,840 (96.84%). All 153 remaining differences are in Game with zero address drift.
