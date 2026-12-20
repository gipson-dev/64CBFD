# Title countdown and opacity

Tools commit `b05c5b5d` gains 15 net matches over [Note 3548](3548-game-title-input-roster-20261220.md). The signed halfword local now receives the decrement before the global write. The upper fade uses the promoted difference directly. Both paths clamp alpha to 0..255, making the right shift equivalent to integer division by four. The test checks words 373 through 396 as one exact span covering three helper calls.

IDO emits 563 words with a 64-byte frame. Both switch tables and 19 of 21 call positions agree. There are 200 differing words. The calls at 56 and 95 still belong at 53 and 94. The timer load is at word 324 and uses a base address held across the demo branch. Retail begins its direct load at 321. Investigate the demo comparison and register used for constant 1 at words 304 and 397 together. Changing timer linkage or adding volatile did not improve the result.

The native harness exercises all 65,536 signed starting values with no button, A or Start and a one-tick step. It independently checks the resulting timer and the draw argument using rounded-up three-quarter opacity, including the no-draw case. All 196,608 cases passed at both -O0 and -O2. The separate guest test passed 2,584 retail comparisons and detected both deliberate mutations. See [Note 3544](3544-game-title-input-layout-20261220.md) for commands. Helpers are controlled.

The isolated Make object preserved 59 neighbors. The private ELF matched its prediction with 5,925 other functions unchanged and 189,088 protected bytes exact. Experimental SHA-256 was `74d80ac81fbfd65681801618d66aa49b2eb87ea6694df917601619d84b85728b`. Production stayed unchanged.
