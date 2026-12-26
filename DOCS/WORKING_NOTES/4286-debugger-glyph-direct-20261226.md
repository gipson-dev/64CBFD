# Debugger glyph direct match

## Debugger

[Note 4285](4285-debugger-glyph-loop-20261226.md) left two independent instructions in reverse order. Putting the two counter assignments and glyph pointer setup on one source line restores the retail order at +0x3C and +0x40 in the IDO debug-info build. The earlier split-line form emitted the row initialization first.

`func_160014F0` (`drawDebuggerGlyph`) now emits all 71 words and six relocations directly. All 22 neighboring compact functions are unchanged. The ABI, space clamp, eight rows and framebuffer advance are unchanged.

## Verification

- `scripts/verify-debugger-glyph-loop.py` requires zero guards and identical raw and production words and relocations and compares the linked Debugger section with retail. Raw and fitted MIPS each passed 384 cases using character codes 0 through 127 and pitches of 8, 292 and 320 pixels. Tests check the pixel colors, surrounding memory and 16-byte destination advance.
- SDK32 passed 256 cases per profile at -O0 and -O2. Both profiles detected the wrong bit mask, missing final row and incorrect return address. These are isolated blitter tests. They do not exercise a live crash display.
- Production Make preserved all 1,475 object hashes, ELF, map, binary and progress. Existing duplicate recipe and pointer type warnings remain. All 5,919 linked C functions match without drift. The inventory retains 132 assembly slots. Independent US ROM verification matched all 67,108,864 bytes with SHA-1 `4cbadd3c4e0729dec46af64ad018050eada4f47a`.

The 1,252 guarded functions use 92,495 rows across 1,187 Game, 60 Init and five Debugger functions.
