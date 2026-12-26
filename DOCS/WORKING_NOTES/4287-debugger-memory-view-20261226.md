# Debugger memory view

## Stack highlighting

[Note 009](009-debugger-memory-view-byte-match-20260925.md) established the linked match for `func_1600078C` (`drawDebuggerMemoryView`). The old raw C subtracted 0x2B50 from the address of D_8002D4B0 when the scroll offset was nonzero. Retail's ADDIU uses the signed low half of the symbol address after LUI 0x8003. Subtracting it again from the complete address moved the first highlight range to 0x8002A960. The guards already corrected the linked result.

The C now uses the fixed half-open ranges [0x8002D4B0, 0x8002D8B0) and [0x8002D8B0, 0x800318B0) for all offsets. It highlights the initial unscrolled stack pointer in red. Unsigned address calculation preserves 32-bit wrapping. All 38 relocations and 167 of 180 words match directly. The remaining 13 guards only change temporary registers. All 22 compact neighbors are unchanged.

## Verification

- `scripts/verify-debugger-memory-view.py` checks the raw and fitted slots, table entry D_16003AF8[3], the linked Debugger section and every guard. Raw and linked MIPS passed 60 cases each with modeled text, number and color calls. Tests cover range edges, misalignment, rejected addresses, all 22 rows and preserved registers. Synthetic memory extends beyond the last accepted start at 0x80800000. No physical memory or live crash-screen behavior is claimed.
- SDK32 passed 21 cases each at -O0 and -O2. Both profiles rejected the old subtraction, a short loop and an incorrect prefix.
- Production Make preserved all 1,475 object hashes, ELF, map, binary and progress. Existing duplicate recipe and pointer type warnings remain. All 5,919 linked C functions match without drift. The inventory retains 132 assembly slots. Independent US ROM verification matched all 67,108,864 bytes with SHA-1 `4cbadd3c4e0729dec46af64ad018050eada4f47a`.

The 1,252 guarded functions use 92,483 rows across 1,187 Game, 60 Init and five Debugger functions.
