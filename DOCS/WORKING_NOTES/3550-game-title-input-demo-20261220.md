# Demo equality and roster reset order

Tools commit `6afdebbb` follows [Note 3549](3549-game-title-input-countdown-20261220.md). With the reset loop bodies on separate lines inside braces, IDO emits the retail store order. The only changed resolved words are 543, 544, 545 and 547. The final 33 words match, and a new check protects that span. Of the 146 words starting at 417, only 442, 455, 460, 461, 462 and 529 differ. Reversing comparison operands and changing literal signedness did not recover the register holding 1. The next pass should examine register lifetime across the mode and page tests.

The guest test now seeds D_8008FE24 with a nonzero sentinel. It checks all 256 demo bytes at 1349 and 1350 ticks with no button, 0x10, A or Start. Only byte 1 takes the demo path, clearing the sentinel and skipping both countdown and page dispatch. The exit request also requires a pressed button and ticks below 1350. A separately compiled nonzero predicate agreed at 0 and 1 but failed at 2.

The 4,632 guest comparisons passed and the tests detected all three mutations. Native multi-frame and 196,608 timer checks passed at both optimization levels. See [Note 3544](3544-game-title-input-layout-20261220.md) for commands. The isolated Make build preserved 59 neighbors. Its private ELF matched the prediction, preserving 5,925 other functions and 189,088 protected bytes. Experimental SHA-256 was `79117e445d2cf29f339f882ce2a119d5b959442fcf847c8c1f4c4af5b27eb801`.

There are 196 differing words. The frame, length, two switch tables and 19 helper call offsets still match. Production is unchanged.
