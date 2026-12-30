# Game view strip allocation

[drawViewFacingTrailStrip](../../conker/src/game/generated_1C2C60.c#L2660)
names selector 12 at 0x8008A2D4. The retail symbol remains `func_1519B4B8`.
[Note 3498](3498-game-view-strip-guarded-match-20261220.md) describes
the original camera-facing strip reconstruction.

## Compiler changes

[Note 5020](5020-game-view-strip-visibility-20261230.md) recovered the
visibility check and stack layout. Express the allocation as two vertices
per ring entry plus ten spare vertices. With a 16-byte Vtx this preserves
the original byte count for every possible unsigned capacity. Finish each
vertex by clearing its flag and advancing the cursor in the same statement.
Read opacity before texture U on both history paths and in the loop.

The first 157 words now match directly, including allocation and initial
material setup. The remaining compiler changes from the previous build
are a cyclic rename of t3 through t9 and reordering within four groups of
loads and stores at words 188?190, 215?216, 232?236 and 580?584.
A separate disassembly comparison accounted for all 444 trailing words.
All 22 relocations and eight helper calls retain their targets and sites.

Direct matches rose from 277 to 299 of 601 words. The 312-byte frame and
shared stack layout are unchanged. There are 302 guard rows, all at
previously guarded offsets. No words were inserted or omitted.

## Verification

Tools commit `d9fb4f45` extends the direct-word assertions and tests a
one-vertex allocation error. All three IDO profiles preserved the
68 neighboring functions and the literal pool.

The two timer tests initially failed when their historical stub controls
changed IDO scheduling in the strip. Tools commit `f794ad56` compiles
the live source and verifies all 69 function sizes, offsets, hashes,
relocations and the literal pool against the same manifest used by Make.
The individual bound hashes and behavioral checks still apply.

Run the regression in the US build environment with
`python3 -B -m unittest tools.tests.test_game_view_strip_1519b4b8_study`.
The path comparison now uses a common stack layout for both bodies.
It passed 125 setup and 16 loop paths and rejected 18 mutations.
The dispatcher passed 288 paired MIPS cases. A separate local SDK32
comparison of old and new C checked 288 finite-input cases at each of
-O0, -O2 and -O3. Reducing the spare count by one and clearing point opacity each failed the check.
These use simulated helpers. Hardware and gameplay were not tested.

The private object and ELF matched the baseline. Production preserved
all 1,475 object hashes, ELF, map, binary and progress CSV. Nine strip
and trail tests passed. All 5,919 converted functions match retail.
The 67,108,864-byte US ROM retained SHA-1
`4cbadd3c4e0729dec46af64ad018050eada4f47a`.
