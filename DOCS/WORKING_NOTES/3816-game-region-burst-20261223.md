# Region burst - 2026-12-23

The only aligned Game JAL to func_151A5D58 comes from func_150D65F0 at 150D668C. No aligned literal function pointer was found in the extracted image. The existing declaration in generated_1028F0.c agrees with the float scale, intensity byte, two pointers, signed duration, three byte arguments and context. The caller passes durations 50 through 80. See [Note 3675](3675-game-randomized-effect-and-flash-20261222.md).

Nonpositive durations return NULL before any draw or submission. Retail retains the -1 defaults below that check. The routine builds the 40-byte descriptor copied by func_1513C350 through func_1513C650. It computes the step with the full promoted duration plus 20 even when the stored lifetime crosses the signed halfword boundary. The first random draw supplies a byte, the third supplies the high variant bit and the second supplies the low bit. The submission result is returned unchanged.

## Matching and verification

- The recovered C emits 134 words with all four call bindings intact. The first two random draws use stack offsets 0x50 and 0x54 instead of retail 0x48 and 0x4C. Four expected-word guards move only the paired stores and reloads at offsets 0x158, 0x160, 0x19C and 0x1A0. The project now uses 93,536 guard rows.
- Retail, raw compiler and padded versions passed 1,296 MIPS cases each with controlled draws and submission. The harness compared the full descriptor, arguments, draw order, stack restoration and return pointer.
- Native 32-bit builds at -O0 and -O2 each passed 262,144 cases covering every signed halfword duration and four flag combinations. Both rejected mutations of the cutoff, variant mask, step numerator and resource count.
- Production Make compiled the changed owner with Makefile and CSV timestamps ignored after the scoped guard review. All 1,475 object hashes, the ELF, map and 189,088 protected bytes were unchanged. All 5,765 converted functions matched with no address drift. A second dry run was up to date.
- The 541 original slots verified. The 286 remaining assembly entries span 240,004 bytes with 148 Game frames for further review. The independent US ROM build matched all 67,108,864 bytes and SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a. No gameplay or host-port test was run.
