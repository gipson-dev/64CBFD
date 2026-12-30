# Spatial membership query matches directly

[querySpatialCategory](../../conker/src/game/generated_6CCB0.c#L33)
takes signed 16-bit X and Z coordinates. The tree stores an unsigned
16-bit radius and signed relative offsets. Using signed 32-bit locals
for the promoted radius and selected offset preserves both the full
radius range and backward links. The initializer runs before the root
load because it can replace or clear the tree.

A loop over non-null nodes and an immediate return on category rejection
let the standard IDO profile emit all 65 words, the 24-byte frame and
all three relocation bindings directly. This retires the 52 guards from
[the earlier guarded match](2062-game-spatial-membership-query-guarded-match-20261104.md).
The actor wrapper already truncates its arguments. The [visibility
caller](../../conker/src/game/generated_13D350.c#L912) passes signed
halfword fields and now declares the same parameter types.

Run `python3 -B scripts/verify-spatial-query.py` with the US build.
The [verifier](../../scripts/verify-spatial-query.py) checks the direct
compiler output, absence of guard rows, both calls and their delay
slots, the linked slot at 0x1503F800 and US bytes at 0x6CCB0.
It exercises 5,394 guest cases covering 63 reachable instructions and
two unreachable delay-path copies. Native 32-bit builds passed 1,024
cases each at -O0, -O2 and -O3. All 11 negative controls failed as
expected, including changing the Z argument to unsigned or narrowing
the radius to a signed halfword.

The two neighboring functions and all 34 functions in the visibility
caller unit retained their raw payloads and relocations. Both padded
objects, all 1,475 object hashes, ELF, map, binary and progress matched
the baseline. All 5,919 converted functions matched with zero drift.
The 67,108,864-byte US ROM retained SHA-1
`4cbadd3c4e0729dec46af64ad018050eada4f47a`.
