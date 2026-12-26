# Debugger loop directly from C

[Note 4335](4335-debugger-loop-exception-flags-20261226.md) left 15 guards in func_16000B14 (runDebuggerLoop). All 286 words and 61 relocation sites now match directly with the production compiler profile.

Testing the saved PC directly and using a single page base recovered nine instructions. The loop aligns to 4 KiB, saves bit 12 as a 32-bit selector and clears it to compare the 8 KiB pair. The other six instructions depended on the return type of [func_16003650](../../conker/asm/nonmatchings/debugger_258ED0/func_16003650.s). That handwritten routine sets up its own pointers and reads all 32 TLB entries into four arrays. It returns without writing v0. Declaring it void lets IDO use v0 immediately after the call. The assembly is unchanged.

Run python3 -B scripts/verify-debugger-loop.py. The verifier rejects any guard on the loop, compares the raw and fitted instructions and relocation maps, verifies the Init call at 0x10008070 and checks the loop and TLB reader against US bytes. All 1,728 emulated cases passed. SDK32 passed 512 cases and rejected five incorrect variants at each of -O0, -O2 and -O3. Helpers are modeled, including the TLB reader. No live debugger or hardware test.

All 22 other raw functions kept their instructions and relative relocations. Independent padding and assembly reproduced the entire fitted object. Focused Make preserved all 1,475 object hashes, ELF, map, binary and progress CSV. Existing duplicate recipe and pointer warnings remain. All 5,919 linked C functions match without drift and the retention audit passed for 132 assembly slots. The complete 67,108,864-byte US ROM matched SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a.

91,349 guard rows remain across 1,201 functions. The last guarded Debugger function is func_16000F8C (drawDebuggerFloat), with five register differences.
