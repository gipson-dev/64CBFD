# Debugger main loop stack frame

[Note 010](010-debugger-main-loop-byte-match-20260925.md) established the 286-word linked slot for `func_16000B14` (`runDebuggerLoop`). Declaring state first and firstPass after the odd-page flag recovers the 80-byte frame, firstPass at sp+0x40 and context spill at sp+0x50. No new locals or compiler flags are needed.

Of 13 changed compiler words, seven now match retail directly at offsets 0x000, 0x02C, 0x03C, 0x044, 0x0C8, 0x3E8 and 0x474. Six other guards still cover different registers or scheduling and now expect corrected stack offsets. All 59 raw relocations are unchanged. 194 guards remain, including fixed-address bindings. After resolving relocations, 164 of 286 raw words still differ. The other guarded Debugger routine, `func_16000F8C`, retains five rows.

Run `python3 -B scripts/verify-debugger-loop.py`. It checks the Init call at 0x10008070, compiler frame, guard coverage, ELF and US reference. The raw and retail loops agreed in 192 emulated cases with modeled cache, TLB capture, drawing and input calls. SDK32 covered all 32 TLB slots with even and odd pages, both validity states and two causes for 256 cases each at -O0, -O2 and -O3. Wrong odd-page masks and resume increments failed at every level. This does not test hardware exception handling.

All 22 neighbors and the entire fitted object were unchanged. Focused Make preserved all 1,475 object hashes, ELF, map, binary and progress CSV. Existing duplicate recipe and incompatible pointer warnings remain. All 5,919 linked C functions match without drift and 132 assembly slots remain. The independent 67,108,864-byte US ROM check passed with SHA-1 `4cbadd3c4e0729dec46af64ad018050eada4f47a`.
