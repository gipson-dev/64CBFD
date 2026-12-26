# Init spatial volume callback directly from C

[Note 598](598-init-spatial-channel-value-updater-match-20260930.md) left 18 guards in func_1000C934. The native alias is updateSpatialChannelVolume. The query result is masked with 0xFF00 in place before subtraction. IDO now retains the pending value in a1. The 16-bit cast applies to the comparison result, so a change in the upper half of the previous value still triggers channel 84.

The prototype and definition now use the five arguments passed by func_1000D2F8 through D_8002B07C[76] at 0x8002B53C. The old declaration had four integer arguments. The caller supplies a prior value, a byte channel and three floats. Only the prior value participates in this callback's comparison.

Run python3 -B scripts/verify-init-spatial-volume.py. It checks the raw IDO output, fitted object, linked image and US bytes. All 57 words and six relocations match. The 17-word caller window from 0x1000D634 through 0x1000D674 passed 144 cases, including the fifth argument on the stack and the write back to the record. SDK32 passed 1,048,576 cases and rejected three incorrect variants per profile at -O0, -O2 and -O3. The query and channel update are modeled. No full caller or live audio test.

All 49 other raw functions kept their instructions and relative relocations. Independent processing, padding and assembly reproduced the complete object. Focused Make preserved all 1,475 object hashes, ELF, map, binary and progress CSV. Existing duplicate recipe and pointer warnings remain. All 5,919 linked C functions match without drift. The retention audit passed for 132 assembly slots. The complete 67,108,864-byte US ROM matched SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a.

91,331 guard rows remain across 1,200 functions. The final five Debugger guards remain in drawDebuggerFloat.
