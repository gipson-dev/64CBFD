# Debugger exception flag stores

[Note 4314](4314-debugger-loop-page-scan-20261226.md) left 44 guards in func_16000B14 (runDebuggerLoop). The top byte of D_8003C8E0 selects the alternate context when it equals 0x0C. Explicitly narrowing the unsigned shift restores the mask. Signed byte stores of one let IDO reuse the page scan constant. The loop clears D_160038A4 before testing the exception cause and saved PC, then sets it only for cause 32 at func_150AD770.

The compiler now emits 271 of 286 words directly and all 61 relocation sites, including both address pairs for the exception flag. Fifteen guards remain between +0x90 and +0x124 for the register snapshot and page setup. The input loop and everything from +0x128 onward match directly. All 22 other raw functions retained their instructions and relative relocations. Independent padding and assembly reproduced the complete fitted object.

Run python3 -B scripts/verify-debugger-loop.py. The verifier checked the Init call at 0x10008070, the fitted loop against ELF and US bytes, and 1,728 raw and retail cases. It observes flag write order, both context pointers and both saved contexts. The alternate context pointer is 0x80031AE0 with physical backing at 0x31AE0. SDK32 passed 512 cases and rejected four incorrect variants at each of -O0, -O2 and -O3. Helpers are modeled. No live debugger or hardware run.

Focused Make preserved all 1,475 object hashes, ELF, map, binary and progress CSV. Existing duplicate recipe and pointer warnings remain. All 5,919 linked C functions match without drift. The retention audit passed for 132 assembly slots. The complete 67,108,864-byte US ROM matched SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a.

91,364 guard rows remain across 1,202 functions. The two guarded Debugger functions account for 20 rows, including five in func_16000F8C.
