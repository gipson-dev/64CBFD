# Game command glyph lookup

[lookupCommandGlyph](../../conker/src/game/generated_6E770.c#L597) (func_15042C40) accepts a byte from the drawing and measurement paths at lines 300 and 555. It returns 96 for space, the first matching index in the 95-byte glyph table, or the original byte on a miss. Only ASCII lowercase letters are folded for comparison.

A conditional expression keeps the argument in a0 during the range check and subtraction and uses the saved byte in v1 on the fallback path. This removes the guards at +0x18, +0x20 and +0x30. IDO now emits 56 of 65 words directly. Nine guards still map the loop index and bound registers. All eight relocation sites, the frameless ABI and three padding words are preserved.

## Verification

Run `python3 -B scripts/verify-command-glyph.py` after a US build with Unicorn installed. The script uses Make's compiler command, checks the relocation-aware differences against the guard offsets and compares the fitted and linked function with the prepared image. It executes all 256 bytes against ASCII, high-byte and repeated-letter tables on both retail and compact MIPS, including nonzero upper argument bits.

Each stream passed 768 cases. A freestanding 32-bit GCC harness passed the same 768 cases at each of -O0, -O2 and -O3 through a volatile function pointer. Both source callers were inspected and their fitted code was unchanged. Rendering was not tested.

The private fit reproduced the eight-function object and ELF. Production Make preserved all 1,475 object hashes, 20,292 ELF symbols, map, binary and progress. All 5,919 converted functions match with zero drift. The inventory retained 132 assembly entries. The 67,108,864-byte US ROM matched SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a.
