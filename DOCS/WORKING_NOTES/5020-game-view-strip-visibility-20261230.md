# Game view strip visibility

[drawViewFacingTrailStrip](../../conker/src/game/generated_1C2C60.c#L2660)
names selector 12 at 0x8008A2D4. The retail symbol remains `func_1519B4B8`.
[Note 3498](3498-game-view-strip-guarded-match-20261220.md) describes
the original camera-facing strip reconstruction.

## Compiler changes

Compute the prior endpoint before the latest one and form the differences
in XYZ order. Express the vertical extent as twice the profile width plus
the absolute Y difference. IDO emits the retail add and now matches all
103 opening words directly, including the visibility helper. All 22
relocation sites and targets match. The eight direct call sites are fixed.

Declaring normalZ between the widths and texture coordinates and moving
lengthSquared below the cursor restores the stack locations used by the
strip helpers and the loop. The cursor is at sp+200 and sync at sp+227.
The frame remains 312 bytes. Of 601 words, 277 match directly, up from
223. All 324 remaining guards were present at the same offsets before
this change. No insertion or omission is required.

## Verification

The old test replaced the strip with a stub. That changes IDO output for
the adjacent quad `func_1519C56C` even on the pre-change source. Tools
commit `48bb44a2` checks the 69 live definitions, text, relocation map
and literal pool against the production owner manifest. Separate before
and after builds preserved the other 68 functions and the pool in each
of the default, scan and preset profiles.

Run the regression in the US build environment with
`python3 -B -m unittest tools.tests.test_game_view_strip_1519b4b8_study`.
The path comparison now uses a common stack layout for both bodies.
It passed 125 setup and 16 loop paths and rejected 17 mutations.
The dispatcher passed 288 paired MIPS cases. A separate local SDK32
comparison of old and new C checked 288 finite-input cases at each of
-O0, -O2 and -O3. Changing the width multiplier to three failed the check.
These use simulated helpers. Hardware and gameplay were not tested.

The private object and ELF matched the baseline. Production preserved
all 1,475 object hashes, ELF, map, binary and progress CSV. Nine strip
and trail tests passed. All 5,919 converted functions match retail.
The 67,108,864-byte US ROM retained SHA-1
`4cbadd3c4e0729dec46af64ad018050eada4f47a`.
