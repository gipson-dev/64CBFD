# Note 3397 - Burst steering and sprite selection

## Recovery

The callback at ROM 0x2314A0 updates a child created by `func_15177F90`. It packs a target angle and countdown in the steering word, turns across the 8-bit heading boundary and doubles the turn amount above 800. It clamps the vertical component, projects horizontal motion against the camera and selects resources 6 through 9 with a flip flag.

The alternate CBFD-Recompiled source in `conker/conker/src/game/game_1A5440.c` provided a reference for the control flow. Retail loads and stores established the signed halfword fields and the heading helper takes a single vector pointer. Only its X and Z components are read. The volatile coordinate locals retain the original stack loads before the radius check. With the sampled coordinates equal to the parent coordinates the clamp normally has no effect. The constructor retains its original bytes and relocations.

## Verification

The production slot at ROM [0x1A5718, 0x1A5C00) matches all 314 words. The raw compiler output differs in eight words. Checking the permutation of words 29 through 37 reproduces the full retail sequence without changing any opcode, operand or relocation.

Tools commit `a5e59136` tests the linked slot. Linked and raw MIPS and native 32-bit GCC at -O0 and -O2 passed 1,152 cases each. MIPS checks cover the entire 76-byte child record, call order, heading inputs, random draws, camera angles and resource selection. Trigonometric, heading and random helpers were modeled. Live gameplay and hardware remain untested.

The predicted ELF and isolated and production Make builds agree on SHA-256 `e91de5de0aee3bf3e06108152384a92266c68564e4e2b952bd176e7ea2932ba9`. No symbols moved. Checks preserved 5,925 other named functions, 1,454 other objects and 189,088 protected bytes.

Total 5,350 / 5,514 (97.03%). Game 4,677 / 4,841 (96.61%). All 164 remaining differences are in Game.
