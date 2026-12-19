# Note 3413 - Camera entry

## Behavior and reachability

The call at ROM offset 0x150868 in func_1512317C passes the camera pointer after func_15123934 succeeds. The caller ignores the return value. The restored routine initializes transition state at offset 0x740. It selects yaw, pitch and distance limits using the current actor type and camera flags. A volatile byte store preserves the zero then one sequence observed in retail. The angle helper runs before the optional override and the linked actor receives the target yaw before the late camera reset.

## Byte comparison

The raw IDO build matches 309 of 318 words and uses the retail 40-byte frame. Nine checked adjustments move the saved actor type from stack offset 36 to 32 and the transition pointer from 24 to 28 across helper calls. Neither slot overlaps the saved return address or camera argument. The adjusted function matches all 1,272 retail bytes.

Tools commit `53e06495` verifies 20 actor types across 128 input combinations. Both raw and adjusted MIPS passed all 2,560 cases with controlled helpers and full camera and linked record comparisons. Native 32-bit GCC passed the selected field and call checks at -O0 and -O2. All 27 production regression tests passed. No live gameplay or hardware test was performed.

The predicted, isolated Make and production ELF SHA-256 is `282d2892c8f41aea83fd204bbdfc9f5567a0deeac10ef1a9c54d341d2f0d6a29`. The prediction models one pair and one four-entry rotation in the symbol and string tables, including the variable-length name offsets. Checks preserved 5,925 other named functions and 189,088 protected bytes.

Total 5,365 / 5,513 (97.32%). Game 4,692 / 4,840 (96.94%). All 148 remaining differences are in Game with zero address drift.
