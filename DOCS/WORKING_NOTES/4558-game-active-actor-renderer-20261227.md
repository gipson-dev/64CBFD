# Game active actor renderer

[drawActiveActorDisplayList](../../conker/src/game/generated_15F680.c#L409) (func_15132B80) now emits all 151 instructions directly. Reading the actor flags in the visibility and geometry expressions recovers the saved register assignment. Keeping 1 and 4 separate in the geometry mask recovers the scratch register schedule. The lighting decision still reloads flags after func_15142B7C. All 69 guards were removed. The 112-byte frame and 11 relocation sites are unchanged.

## Verification

- The [live regression](../../scripts/verify-active-actor-renderer.py) compares the unpadded IDO body and relocations with the production object, then binds and compares against the ELF and ROM. All 1,288 guest cases and 1,152 dispatcher cases passed. Columns 25 and 72 use the first window in retail. The second window uses an explicit alternate mode fixture.
- The SDK32 test passed 1,284 vectors through direct and indirect calls at three optimization profiles (7,704 entries). All eight negative controls failed at each profile, including moving the lighting read before the geometry call. Helpers use bounded models. No GPU, gameplay or hardware claim is made.
- All 1,475 production object hashes, the ELF, map, binary and progress CSV stayed identical. All 5,919 linked C functions match with zero drift. The assembly audit retained 132 entries. The independent 67,108,864-byte US ROM check passed SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a.
- The build still reports duplicate Make recipes and two pointer/integer warnings in unrelated cleanup calls in the same file. No gameplay or hardware testing was performed.

85,406 guard rows remain across 958 Game, 56 Init and one Debugger function. Compiler-only matches now total 4,288 Game, 436 Init and 180 Debugger.
