# Note 3434 - Chapter menu

## Behavior and reachability

Retail func_151DE8F0 calls func_151E0424 at ROM 0x20C564 in its menu switch and branches to the epilogue. The dispatcher remains unfinished in C. The recovered handler takes no arguments and returns no value.

The handler fades the chapter controls, wraps the signed row index, sums the earlier page sizes and records the selected entry. Five-entry pages animate selection and suppress confirmation during motion. Other pages draw centered rows with a highlighted label. The alternate CBFD-Recompiled source helped identify the control flow. Retail loads the page and row as signed bytes and the input mask as a halfword. The second drawing opacity comes from the low byte of the saved word at stack offset 48.

## Verification

All 366 words at ROM 0x20D8D4 through 0x20DE8B match directly with an 80-byte frame and no word guards. The menu translation unit passes the text format as a pointer. The existing func_15042E3C provider in game_70200.c accepts its address as s32 and casts it back to a byte pointer. Both use one register in the N64 ABI. Unify these declarations before a native 64-bit integration. Other routines in the object retained identical text and relocations.

Tools commit 8e7179df adds 2,048 linked MIPS cases covering pages, fades, input masks, sounds, text rows and selection. All 48 regression tests passed. Native 32-bit GCC -O0 and -O2 each passed 8,192 comparisons of selected state bytes and helper call counts against retail emulation. The helpers were simulated. Visual output and audio remain untested.

Predicted, isolated Make and production ELF SHA-256 is `6c64c82315137b7bef1c75b0a710b2dc3e540851392a7d63c1a05c26baef6f6e`. The comparison accounted for four reordered symbol entries. Checks preserved 5,925 other named functions and 189,088 protected bytes.

Total 5,386 / 5,513 (97.70%). Game 4,713 / 4,840 (97.38%). All 127 remaining differences are in Game.
