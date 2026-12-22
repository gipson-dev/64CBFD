# Contact table lookup - 2026-12-22

func_1508108C scans 23 four-byte records and returns the first index whose unsigned 16-bit type matches the actor ID byte. A miss returns -1. IDO unrolls the loop into three leading checks and five groups of four. All 48 linked words match without guards.

## Object and link verification

The assembly used individual labels for D_8009BD30 plus offsets 4, 8 and 12. IDO emitted four relocation pairs against the table base with those offsets in the low instructions. Reversing just this representation in a private comparison copy reproduced the entire original object. The production build uses the compiler output directly.

The independently linked candidate predicted the complete production ELF (SHA-256 7348d58c6fd90bf2c04f661848dabec227b47a4d4d3d565f0d6d6658157eb6f4). Eight symbol entries changed order. All symbol names, values, sizes and attributes were preserved, and every byte outside the symbol and string tables stayed identical. Only generated_AE1D0.c.o changed among 1,475 objects. The production map, guard CSV and 189,088 protected bytes stayed identical.

## Execution tests

The MIPS harness ran 12,800 cases through the calls at 0x150811A0 and 0x15081600. It exercised all 256 IDs against retail data and synthetic tables with first hits at each position, duplicates, high-byte mismatches and misses. The aligned 32-bit native harness passed 65,536 cases at each of -O0 and -O2 and rejected eight mutations at both settings.

All 5,674 converted functions matched with zero address drift. Of these, 3,968 have no guard CSV entry. The complete 67,108,864-byte US ROM matched retail SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a. No gameplay or host-port test was run.
