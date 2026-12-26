# Restore linker references in the Debugger loop

[Note 4304](4304-debugger-loop-frame-20261226.md) recorded 194 guards for `func_16000B14` (`runDebuggerLoop`). The former patch table hardcoded retail addresses even when the original relocation already gave the correct result. Thirty instructions now use their original compiler relocations without guards. The remaining 164 offsets are precisely the word differences after resolving the compiler's references.

The compiler emits 59 relocation sites. The fitted loop now has 61, including the second HI16/LO16 pair for D_160038A4. Retail clears the flag before testing whether to set it, while the C expression assigns the result once. Both stores now refer to the same symbol. The two D_160039AC pointers retain the zero and 128-byte addends for the table start and end. All five calls use linker references. The C logic is unchanged.

Run `python3 -B scripts/verify-debugger-loop.py`. The verifier compares binding inventories, address addends, guard offsets, Init call, ELF and US bytes. The raw and retail loops agreed in 192 emulated cases with modeled helpers. Native SDK32 passed 256 cases and rejected two negative controls per profile at -O0, -O2 and -O3. No live debugger or hardware run was performed.

Only the debugger object changed among 1,475 production objects. It matched the private prediction, with all 22 neighboring functions unchanged. The ELF, map, binary and progress CSV kept their hashes. All 5,919 linked C slots and the 67,108,864-byte US ROM matched, with ROM SHA-1 `4cbadd3c4e0729dec46af64ad018050eada4f47a`. All 132 assembly slots remain.

There are 91,629 guards across 1,218 routines. Debugger retains 164 on this loop and five on `func_16000F8C`. Direct C remains 4,701 of 5,919 including 179 of 181 Debugger routines. Alternative float temporaries and loop alignment expressions tested privately did not recover a complete direct match.
