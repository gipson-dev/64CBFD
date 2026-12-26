# Active record count directly from C

[Note 377](377-game-active-record-counter-match-20260928.md) recorded the original four scheduling guards for func_1509CB68. The native alias is countActiveGameRecords. Its sole direct retail caller at 0x1503FBA8 takes no arguments for this call and stores the returned count at sp + 0xC4.

The indexed loop checks four records per pass over 204 records of 20 bytes each. IDO derives the end from D_80087430 + 0xFF0 bytes. The start and end require different upper halves (0x8008 and 0x8009). Preserving compiler relocation order (0, 16, 4, 12 in bytes) pairs each high half with its own low addend. Sorting by instruction address incorrectly loads the start at 0x80097430. The Makefile uses the existing RETAIL_ORDERED_FUNCTIONS option for this function alone. No instruction replacements remain.

Run `python3 -B scripts/verify-game-active-record-count.py` under WSL with Unicorn available. The test checks all 27 linked instructions and the caller window from the call through the result store. It passed 207 emulated cases, including every single occupied position. The test uses a KSEG0 alias and read-only table pages. Unicorn raised a CPU exception with memory hooks enabled, so no exact read trace is claimed. Native UBSan tests passed 4,096 cases each at -O0, -O2 and -O3. No live gameplay was tested.

All 18 neighboring functions kept their bytes and relocations. A private full link matched the production ELF byte for byte. The rebuilt object matched the independently padded object and the other 1,474 objects retained their hashes. The ELF, map, binary and progress CSV remained identical. Existing duplicate Make recipe warnings remain. All 5,919 linked C functions match without drift. The retention audit passed for 132 assembly slots. The complete 67,108,864-byte US ROM matched SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a.

90,958 guard rows remain across 1,175 functions, including 1,117 Game, 57 Init and one Debugger function.
