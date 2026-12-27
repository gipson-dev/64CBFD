# Game registered model renderer

[drawRegisteredModel](../../conker/src/game/generated_183640.c#L748) (func_15157420) branches to the draw path when the visibility check is disabled, the visibility pointer is null or the requested view is enabled. An earlier callback can still reject the draw. This control flow restores the delay slots before the graphics state setup.

The local RenderModePair type indexes two render words per texture. Changing the shared table declaration also changed register allocation in func_151564F8, so this change keeps its flat declaration intact. The split texture flags and paired reads restore the remaining schedule. All 272 words match with the 136-byte frame and 24 relocation sites. All 103 guards were removed.

## Verification

- The [model regression](../../scripts/verify-registered-model-renderer.py) compares raw IDO instructions and relocations to the production object and verifies bound bytes against the ELF and ROM. There were 1,088 guest cases, 32 connected color-helper cases, three alias cases and 24 dispatcher cases. The tests compare public memory, access order, calls, snapshots of escaped outputs and returned cursors.
- The SDK32 harness passed 3,264 executions across -O0, -O2 and -O3. It rejected changes to the visibility bit, callback rejection, texture mask and second table word. Tests use modeled services and the valid view range.
- All 1,475 production object hashes, the ELF, map, binary and progress CSV stayed identical. All 5,919 linked C functions match with zero drift. The assembly audit retained 132 entries. The independent 67,108,864-byte US ROM check passed SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a.
- The build still reports duplicate Make recipes and six unrelated pointer warnings. No gameplay or hardware testing was performed.

85,193 guard rows remain across 952 Game, 56 Init and one Debugger function. Compiler-only matches now total 4,294 Game, 436 Init and 180 Debugger.
