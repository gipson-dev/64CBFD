# Title roster shift and reset

Tools commit `0dbd2dc5` reuses the source index for both roster reset loops. IDO now emits six more matching words than [Note 3547](3547-game-title-input-repeat-20261220.md). The candidate retains the 563-word length, 64-byte frame, both switch tables and 19 aligned calls. The early calls remain at 56 and 95 instead of 53 and 94. There are 215 differing words.

The guest harness checks 16 shift counts at fade values 0, 0.5 and 1. With shift k, the interval [k, 16-k) receives the original entries starting at 2k in both arrays. At k >= 8 the interval is empty. Below the fade threshold the reset overrides the shift, setting the first ID to zero, the other IDs to 0xFF and all paired bytes to zero. The test checks both arrays and the cleared shift byte against independent expectations and retail.

All 2,584 guest comparisons and both mutations passed. The native multi-frame tests passed at -O0 and -O2. See [Note 3544](3544-game-title-input-layout-20261220.md) for commands. The isolated Make object preserved 59 neighbors. The full private ELF matched its prediction with 5,925 other functions unchanged and 189,088 protected bytes exact. Experimental SHA-256 was `89bceb80b10976d82ecce20f18683fea73f83bfe7eb904463d4ce52963d7fe70`. The production ELF remained unchanged.

A structured exit with pointer arithmetic for the first stick sample aligned the call at 94 but duplicated address calculation and lost controller matches. Keep the current path. Investigate the signed countdown next. At word 321 retail loads the halfword directly into a0 and sign-extends the decremented value in registers. IDO keeps the timer address in a1 and reloads the stored value.
