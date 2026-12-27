# Game paired oscillations

[emitPairedOscillations](../../conker/src/game/generated_185560.c#L1377) (func_1515AB88) combines two random option bits with four fixed high bits. Spelling out those four bits lets IDO allocate the scratch registers directly. This removes seven guards while preserving the 272-byte frame, 257 words and 24 relocation sites.

The six remaining guards bind three floating-point literals to retail addresses. Direct named references added six instructions. The emitter stays in the guarded count. The pool checker accepts both owner profiles.

## Verification

- The [regression](../../scripts/verify-paired-oscillations.py) checks the compact object, literal bindings and retail bytes. It exercises 324 guest cases and connected comparisons with and without the dispatcher. The allocator is modeled.
- The SDK32 harness passed 981 executions across -O0, -O2 and -O3. It rejected a missing fixed bit, a changed random option and an inclusive accumulator threshold.
- All 1,475 production object hashes, the ELF, map, binary and progress CSV stayed identical. All 5,919 linked C functions match with zero drift. The assembly audit retained 132 entries. The independent 67,108,864-byte US ROM check passed SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a.
- The build still reports duplicate Make recipes and four unrelated pointer warnings. No gameplay or hardware testing was performed.

85,186 guard rows remain across 952 Game, 56 Init and one Debugger function. Compiler-only matches now total 4,294 Game, 436 Init and 180 Debugger.
