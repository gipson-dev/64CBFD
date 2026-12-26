# Scene view limit directly from C

[Note 3293](3293-game-view-limit-match-20261218.md) left two guards in func_151108C4. Its native alias is selectSceneViewLimit. The recovered caller func_1510FEA0 passes x, y, z, pitch and yaw at 0x1511021C. It skips the view callback when the result is zero.

For scene 11, actor 24 is queried before actor 46. The second query occurs only when the first returns one. On the active path, the height selects 30 below 1218, 160 from 1218 up to 2000 and 320 at or above 2000. Giving the upper limit its own local after the first threshold lets IDO load 320 into v1 at +0x2F0 and copy it to v0 at +0x310. The 32-byte frame is unchanged.

## Verification

Run `python3 -B -m unittest -v tools.tests.test_game_view_limit` from the configured Linux checkout.

- All 270 words and 22 relocation sites agree with the fitted function after binding the local read-only section to jtbl_800A2E00_game. The bound bytes and linked ELF match ROM offset 0x13DD74. The 66 switch targets and six following constants also match retail.
- The guest test passed 646 cases, including the threshold boundaries and query order. It reached 266 words. Indices 69, 93, 101 and 187 remain covered by byte comparison only.
- The native test now selects the five-argument definition and passes yaw. It passed at -O0, -O2 and -O3 and detected all five deliberate changes at -O2. The queries are simulated. No gameplay or hardware test.
- All 33 neighboring functions retained their instructions and relative relocations.

Independent padding and assembly reproduced the full fitted object. Focused Make preserved all 1,475 object hashes, ELF, map, binary and progress CSV. Existing duplicate recipe warnings remain. All 5,919 linked C functions match without drift. The retention audit passed for 132 assembly slots. The complete 67,108,864-byte US ROM matched SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a.

91,154 guard rows remain across 1,187 functions, including 1,128 Game, 58 Init and one Debugger function.
