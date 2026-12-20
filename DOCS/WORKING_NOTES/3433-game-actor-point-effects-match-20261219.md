# Note 3433 - Actor point effects

## Behavior and reachability

The call at ROM 0x166114 in func_15138BC0 follows the point and surface queries. The caller ignores the result and retail defines no consistent return value. The caller declaration and recovered definition now both use void.

func_15138424 builds the primary effect at the supplied point. Type 4 checks attachment keys 118 through 120 and emits at most one extra part. Types 5 and 6 emit parts whose bits are clear at actor offset 0x94. Type 15 scales the average actor dimensions by 0.6. The six tables remain bound to their original addresses from 0x800A4118 through 0x800A4158.

## Verification

All 353 words match directly at ROM 0x1658D4 through 0x165E57, including the 336-byte frame. No word guards were added. Keeping individual descriptor stores on separate lines reproduced the IDO schedule.

Tools commit dcf018be exercises 160 linked MIPS cases with simulated helpers. The cases check distinct random draws, descriptor fields, lookup order, masks and factory arguments. All 47 regression tests passed. Native 32-bit GCC -O0 and -O2 passed 512 cases each with constant random draws. C argument evaluation order is compiler dependent. A host port should sequence the two angle draws before speed explicitly. The tests do not verify rendered particles.

Predicted, isolated Make and production ELF SHA-256 is `20abeee8b38076b85f38b922bfb490e9ac95e897c487a309cb54e6ad9d52f151`. The comparison accounted for 63 reordered symbol entries. Checks preserved 5,925 other named functions and 189,088 protected bytes.

Total 5,385 / 5,513 (97.68%). Game 4,712 / 4,840 (97.36%). All 128 remaining differences are in Game.
