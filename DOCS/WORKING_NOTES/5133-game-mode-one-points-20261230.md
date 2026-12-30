# Mode 1 point generation

[buildModeOnePoints](../../conker/src/game/generated_13D350.c#L528)
publishes a 64,000-byte allocation and fills 8,000 eight-byte records.
The [mode switch](../../conker/src/game/generated_13D350.c#L498)
releases the previous buffer first. The [other caller](../../conker/src/game_2DF70.c#L228)
also retains the void signature.

IDO folds the boundary before advancing the pointer. The remainder,
kind byte store, divide check and loop increment now match at words
140 through 146. Only words 22, 24 and 26 differ. They use v1 in place
of a0 for the buffer address after the allocation call. Both registers
are dead after publication. Raw IDO matches 164 of 167 words with a
152-byte frame and 16 relocation bindings.

Run `python3 -B -m unittest -v tools.tests.test_game_mode_points`
from the repository root after building with tools revision `4274780d`.
The test derives the three register substitutions, checks all three
constant loads in the padded owner and compares the linked constants
and code against retail. It replaces stale expectations for three pool
guards retired before this change.

The raw and retail guest scans and the 32-bit native mode transition
used the same 56,000 bounded RNG and trigonometric calls. All 64,000
output bytes matched, including the poles and unsigned inputs above
INT_MAX. A corrupted coordinate store failed the comparison.

The other 33 functions in the compact unit stayed unchanged. The
padded object, all 1,475 production object hashes, ELF, map, binary
and progress matched the baseline. All 5,919 converted functions matched
without drift. The 67,108,864-byte US ROM retained SHA-1
`4cbadd3c4e0729dec46af64ad018050eada4f47a`.
