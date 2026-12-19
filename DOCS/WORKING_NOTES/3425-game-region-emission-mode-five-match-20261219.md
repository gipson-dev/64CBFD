# Note 3425 - Region emission mode five

## Behavior and reachability

func_15013C38 dispatches a region pointer and floating-point density through D_80082F28. Mode 5 at ROM 0x2279FC selects func_1500DE88. The callback returns void.

Each emission uses twelve clock and random pairs plus two individual random flag draws. Native builds sequence the clock reads and flags explicitly. A local layout corrects the old sketch's sampling offsets. The vertical position is the sampled height, and the radius uses the nearer boundary. Successful allocations copy 28 bytes to child offset 0xA8. Retail initializes 24 bytes of that payload and leaves four padding bytes unspecified.

## Byte comparison

The 280-byte frame matches. The compact function emits 375 words. The 91 checked adjustments reorder initialization and size stores, rotate temporary registers after flag selection, and schedule height selection and a clock delay slot. The linked symbol spans 376 words followed by two padding words. All 378 words match ROM 0x3B338 through 0x3B91F. Neighbor text and relocations are unchanged.

Tools commit `ac691f5c` checks the linked descriptor, call order, allocation paths, copy length and initialized payload. Both unadjusted and adjusted MIPS and native GCC at -O0 and -O2 passed 256 deterministic cases each. All 39 linked regression tests passed. Live graphics and hardware remain untested.

The predicted, isolated Make and production ELF SHA-256 is `5c665604f916fb6ff0a5cb12542a2415dbb74e8a15ddbe14fee763cfca3067f2`. No symbol reorder was needed. Checks preserved 5,925 other named functions and 189,088 protected bytes.

Total 5,377 / 5,513 (97.53%). Game 4,704 / 4,840 (97.19%). All 136 remaining differences are in Game with zero address drift.
