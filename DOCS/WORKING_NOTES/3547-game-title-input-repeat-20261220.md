# Horizontal repeat and demo return

Tools commit `36191791` improves [Note 3546](3546-game-title-input-timer-20261220.md) by 24 net words. The byte mask clears the centered port by subtracting its one-hot bit from 0xFF. The demo branch returns directly. IDO now aligns more of the repeat loop, although its subtraction still differs from the retail NOR and separate address load. The candidate retains a 64-byte frame, both six-entry tables and 19 of 21 call positions. There are 221 differing words.

The guest test adds 1,024 comparisons. Each of the four ports is centered in turn for every possible initial mask byte. The other ports stay at +50. The result must match retail and independently equal the initial byte with only the selected bit cleared. All 2,536 comparisons and both mutation checks passed. Native multi-frame checks passed at -O0 and -O2. Reproduction commands are in [Note 3544](3544-game-title-input-layout-20261220.md).

The isolated Make owner preserved 59 neighbors. At 0x75C and 0x7B8 the raw table loads now read 0x8C390000 and 0x8C2E0018. The predicted and actual private ELF agreed, preserving 5,925 other functions and 189,088 protected bytes. Experimental SHA-256 was `b5a1a148c3c911d655ac616985dc9af8c35db3603178db789a3c0614308229c4`. Production stayed unchanged.

The structured exit variant moved the calls from 56 and 95 to 55 and 94, but the pre-loop load of the roster shift address moved ahead of the exit branch. The controller check at 112 also lost its branch-likely delay-slot load. Investigate these two scheduling decisions together before replacing the current exit path.
