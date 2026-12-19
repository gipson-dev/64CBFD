# Note 3422 - Clipped ribbon

## Behavior and reachability

The retail image contains a pointer to func_151019C4 at ROM 0x22E924. No aligned direct J or JAL was found. The routine takes an owner and a signed 16-bit view index and returns the first vertex or NULL. The indirect caller remains unidentified.

The visibility and enable checks precede buffer acquisition. On first use the routine seeds both banks from the four-vertex template. It clips the segment to 3508 units, then uses the eye and closest point to compute a perpendicular scaled by the half-width. A zero cross product collapses the width. When the texture coordinates overflow the checked limits, the routine wraps the start in steps of 8192 and preserves the span.

## Byte comparison

The 208-byte frame and 324 of 355 words match directly from C. Three expected-word guards change the clipping divisor register and 28 handle scheduling and corresponding branch offsets. With those guards all words match ROM 0x12EE74 through 0x12F3FF. Both existing generated_12DAB0 compile profiles ran. Neighbor text and relocations remain unchanged.

Tools commit `f46919c3` checks 1,152 cases covering visibility, buffer availability, fresh and reused banks, clipping, wrapping and degenerate geometry. Both raw and guarded MIPS and 32-bit native GCC at -O0 and -O2 passed with mocked helpers. All 36 linked regression tests passed. Live graphics and hardware remain untested.

The predicted, isolated Make and production ELF SHA-256 is `5cca85092adb7b119dcb6facc5149a0aae77dfbe77c8b1c73c468b72b806fea2`. The prediction covers the exchange of D_800A2288 and D_800ABB98 in the symbol table. Checks preserved 5,925 other named functions and 189,088 protected bytes.

Total 5,374 / 5,513 (97.48%). Game 4,701 / 4,840 (97.13%). All 139 remaining differences are in Game with zero address drift.
