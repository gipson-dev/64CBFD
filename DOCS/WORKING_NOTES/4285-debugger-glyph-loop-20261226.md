# Debugger glyph loop

## Debugger

[Note 005](005-debugger-glyph-blitter-byte-match-20260925.md) described an allocation difference across the unrolled pixel loop. The previous table had 21 entries. In `func_160014F0` (`drawDebuggerGlyph`), advancing a glyph pointer and initializing the two counters together recovers the mask and stride registers. All six relocations now match directly, including the stride low half at +0x44. Of 71 raw words, only +0x3C and +0x40 differ. IDO clears the row counter before computing the glyph pointer. Two guards exchange those independent instructions.

The text renderer uses the returned address for the next character, minus sign and digits. The wide glyph routine is separate. The other 22 compact routines are unchanged.

## Verification

- `scripts/verify-debugger-glyph-loop.py` checks both guards and compares the linked Debugger section with retail. Raw and fitted MIPS each passed 384 cases using character codes 0 through 127 and pitches of 8, 292 and 320 pixels. Tests check the pixel colors, surrounding memory and 16-byte destination advance.
- SDK32 passed 256 cases per profile at -O0 and -O2. Both profiles detected the wrong bit mask, missing final row and incorrect return address. These are isolated blitter tests. They do not exercise a live crash display.
- Production Make preserved all 1,475 object hashes, ELF, map, binary and progress. Existing duplicate recipe and pointer type warnings remain. All 5,919 linked C functions match without drift. The inventory retains 132 assembly slots. Independent US ROM verification matched all 67,108,864 bytes with SHA-1 `4cbadd3c4e0729dec46af64ad018050eada4f47a`.

The 1,253 guarded functions use 92,497 rows across 1,187 Game, 60 Init and six Debugger functions.
