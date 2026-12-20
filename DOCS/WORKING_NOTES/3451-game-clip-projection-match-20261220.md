# Note 3451 - Polygon clipping and projection

## Behavior and caller

The retail caller func_15186794 at 0x15186EA8 supplies three 20-byte records, 26, a Vtx buffer, five cumulative offsets and a split flag. Its C body remains a placeholder. The incoming position pointer supplies three signed coordinates. Six clipping passes alternate between two 26-record buffers. Optional planes 6 and 7 divide the polygon into halves. Planes 8 and 9 process each half to produce four output runs. The projection writes texture coordinates and depth-dependent opacity. The third parameter is reused without a bounds check.

## Validation

IDO emits all 386 words at ROM 0x1B33D4 through 0x1B39DB directly with a 1,176-byte frame. The existing paired compiler rule preserves the no-unroll profile for func_15187978 while the projector uses normal loop unrolling. No new word guards were needed.

Retail, compiled and padded MIPS traces agreed on 1,024 cases with actual clipping callbacks, including 876 nonempty results. Native 32-bit checks with a controlled partition helper passed 1,024 cases each at -O0 and -O2. Tools commit 6800db6b verifies the retail call site, linked clipper, offsets and projected vertex. All 65 selected tests passed. Gameplay rendering remains untested.

Independent prediction, isolated Make and production ELF SHA-256 agree at `2275141879a1aa982d01cdc8b3591b4c6b9e1029d44d3fdb545a60cacb8a2259`. The other 5,925 named functions, 1,454 other objects and 189,088 protected bytes were unchanged.

Total 5,403 / 5,513 (98.00%). Game 4,730 / 4,840 (97.73%). All 110 remaining differences are in Game.
