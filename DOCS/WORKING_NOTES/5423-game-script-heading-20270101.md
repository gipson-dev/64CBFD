# Script heading selector

[Note 2237](2237-game-script-heading-selector-guarded-match-20261110.md)
qualified func_1507AA48 with 62 guards and a duplicate MFC1 insertion.
Inline the unsigned conversion into the heading assignment after the angle
helper returns. This keeps the post-call actor and script bytes live and
avoids an extra temporary. With -Wab,-no_at_compression restricted to this
function, IDO emits all 154 words and the 24-byte frame. The paired
object is compile index 1. The primary profile still supplies the other
functions and the existing literal checks remain in place.

All nine switch targets in the paired object match the original offsets.
The remaining 21 guards cover operand order, conversion scheduling and
register allocation, including the high relocation for D_800D1893 at
word 77 moving to word 78. This removes 41 modifying rows and the need
for insertion. The routine remains guarded.

## Checks

Run `python3 -B scripts/verify-script-heading.py` from the checkout in WSL.
It derives the jump offsets from the fresh object, checks the projection
against the fitted object and verifies the linked slot against the US image.

- Guest checks covered all 256 selectors in 354 cases per stream. The
  private run exercised 153 of 154 words per stream and 36 rebases.
  The dispatcher test ran 258 times with 246 handler invocations.
- SDK32 UBSan passed 347 defined-input cases and 12 negative controls
  at each of -O0, -O2 and -O3. Invalid float conversions and physical
  aliases were tested only in the guest. FCSR checks cover the modeled
  conversion paths and do not establish hardware behavior.
- The private fitted object, ELF and binary matched. Targeted Make retained
  all 1,475 production object hashes, ELF, map, binary and progress CSV.
  All 5,919 linked functions matched. The complete US ROM retained SHA-1
  4cbadd3c4e0729dec46af64ad018050eada4f47a.

Private evidence is in conker/build/asm-5435-private.
