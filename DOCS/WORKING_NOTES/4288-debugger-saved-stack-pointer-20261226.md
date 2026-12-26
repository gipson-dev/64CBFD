# Debugger saved stack pointer

## Debugger

[Note 4287](4287-debugger-memory-view-20261226.md) restored the fixed highlight ranges. The remaining 13 guards in `func_1600078C` (`drawDebuggerMemoryView`) came from reading the low word at offset 0xF4 directly. The SDK declares the saved stack pointer as a 64-bit register at offset 0xF0 in `OSThread`. Reading `context.sp` and narrowing to a 32-bit address restores IDO's temporary register allocation. On big-endian MIPS the compiler still loads only the word at 0xF4.

All 180 raw words and 38 relocations match the production slot. The other 22 compact routines are unchanged. The dispatcher still selects the viewer through D_16003AF8[3]. The local cast leaves the other uses of the debugger context untouched.

## Verification

- `scripts/verify-debugger-memory-view.py` rejects any remaining guard, compares raw and production code and checks the linked Debugger section against retail. Raw and linked MIPS each passed 60 cases with distinct upper and lower register halves, modeled draw calls and synthetic memory.
- SDK32 asserts the saved register offset and width. At both -O0 and -O2, 21 cases passed and four controls detected the wrong register half, shifted color range, missing row and incorrect prefix. No live crash-screen or hardware test was performed.
- Production Make preserved all 1,475 object hashes, ELF, map, binary and progress. Existing duplicate recipe and pointer type warnings remain. All 5,919 linked C functions match without drift. The inventory retains 132 assembly slots. Independent US ROM verification matched all 67,108,864 bytes with SHA-1 `4cbadd3c4e0729dec46af64ad018050eada4f47a`.

The 1,251 guarded functions use 92,470 rows across 1,187 Game, 60 Init and four Debugger functions.
