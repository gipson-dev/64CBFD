# Game transition completion burst

[updateTransitionCompletionBurst](../../conker/src/game/generated_FC5F0.c#L203) (func_150CF800) now emits all 251 words with the 264-byte frame. Expressing 0x38 as 0x08, 0x10 and 0x20 recovers the scratch registers used for the descriptor, child call and loop counter. All 11 guards were removed. Both random decisions remain in order.

The six constants at D_800A0860 agree with the ROM at 0x245320. Twelve of the 31 relocation sites reference this pool. The existing build names the section without changing any instructions.

## Verification

- The [transition regression](../../scripts/verify-transition-burst.py) checks 2,304 guest cases and 128 kind-12 callback windows, including completion with zero or two through five children. The separate SDK32 caller and driver passed 1,728 cases per optimization level. Removing bit 0x10 failed at -O0, -O2 and -O3. Helper behavior is scripted and native comparisons omit inherited descriptor padding.
- The [shared pool test](../../scripts/verify-emitter-pools.py) now checks that neither command 51 nor this transition callback has any guard entries.
- All 1,475 production object hashes, the ELF, map, binary and progress CSV stayed identical. All 5,919 linked C functions match with zero drift. The assembly audit retained 132 entries. The independent 67,108,864-byte US ROM check passed SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a.
- The build still reports duplicate Make recipes. No gameplay or hardware testing was performed.

85,342 guard rows remain across 956 Game, 56 Init and one Debugger function. Compiler-only matches now total 4,290 Game, 436 Init and 180 Debugger.
