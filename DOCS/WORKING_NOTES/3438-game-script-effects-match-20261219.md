# Note 3438 - Script effects

## Command dispatch

Reconstructed func_1509D180 in generated_C9EC0.c from retail ROM 0xCA630 through 0xCAC2F. The entry at 0x150AE0F8 selects table D_80088420. The shared caller at 0x150AE140 uses the high nibble of the low halfword to select a one-based slot and clears those bits before calling the handler. Slot 14 (ROM 0x22CF14) points to this routine. Register a1 carries the original script record.

The switch covers 52 entries. Commands 4 through 6 encode a nonzero effect result with a six-bit shift and OR with 0xE004. Command 7 accepts explicit coordinates when the selector is 999. Command 34 uses the height result structure from generated_71820.c to pass the hit triangle and downward direction.

Command 24 initializes a single variant byte from D_8009F0D0. Only index zero is in bounds. The caller does not enforce this. No aligned literal 0x0000E018 was found in the retail image, which does not establish the range in loaded scripts. Nonzero indices remain unverified and would read beyond the C array.

## Match and bindings

The 200-byte frame and 384-word span match retail. 329 words match directly. The 55 checked adjustments cover 34 temporary-register words, 20 independently scheduled stores and argument preparations, and one branch. For a zero result in command 5, word 285 can target word 378 directly. The original compiler path jumps via word 290 to 379 with the identical result reload in delay slot 291. Both paths retain the store at 286. The address pair for D_800CC2D0 retains its relocations.

The owner now binds to jtbl_8009F0D4_game. The added 52 destinations and two floats precede the existing 40 and 42 destinations. All 134 targets and both constants matched retail. The two prior table offsets increased by 0xD8 to compensate for the earlier base. All 18 neighboring functions retained their linked bytes.

## Verification

7,040 raw guest comparisons and 1,760 comparisons through the retail caller with raw and guarded code passed. Native GCC at -O0, -O2 and -O2 with UBSan passed 7,040 cases each. Helpers were simulated. The tools test in commit 3e0b94da exercises the linked handler through the caller. All 52 regression tests passed. No live gameplay or hardware test was performed.

The independent image comparison accounted for 13 reordered symbol records in five groups. Predicted, isolated Make and production ELF SHA-256 is `7d24ba99a2f5acbca16e31906a783c9531af508904a9dd0ec3ff6744e9093e3d`. The comparison preserved 5,925 other named functions, 1,454 other objects and 189,088 protected bytes.

Total 5,390 / 5,513 (97.77%). Game 4,717 / 4,840 (97.46%). All 123 remaining differences are in Game.
