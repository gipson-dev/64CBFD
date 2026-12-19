# Note 3409 - Region emission

## Dispatch and behavior

Mode 3 of D_80082F28 at ROM 0x2279F4 receives a region and scaled density from func_15013C38. The callback emits while the computed count exceeds one. Each iteration samples a horizontal point and vertical interval, chooses a height in the middle half, limits the radius by the nearer boundary and submits a descriptor beginning eight bytes after the sampling bounds. The native path explicitly reads the clock before drawing each random value.

## Byte comparison

The 280-byte frame matches. IDO emits 326 instructions, with 131 matching at their original positions before adjustment. Eleven guarded rows reschedule height stores, select the nearer bound using a likely branch, separate a store from the next clock call and account for its empty delay slot. The final slot matches all 327 words. The Makefile binds the seven verified single-precision constants to D_8009616C.

Tools commit `99049816` verifies the linked code. Both raw MIPS and retail passed 256 cases with controlled calls. Native 32-bit GCC passed the same inputs at -O0 and -O2. Tests cover density thresholds, equal bounds, repeated emissions, random and clock order, and descriptor fields. All 23 regression tests passed. No live graphics or hardware checks were performed.

The predicted, isolated Make and production ELF SHA-256 is `74d700057ecb54cc91320b1e3eb2e515df396ea99375110ca2bb5a7f00266710`. No symbol reordering occurred. Checks preserved 5,925 other named functions and 189,088 protected bytes.

Total 5,361 / 5,513 (97.24%). Game 4,688 / 4,840 (96.86%). All 152 remaining differences are in Game with zero address drift.
