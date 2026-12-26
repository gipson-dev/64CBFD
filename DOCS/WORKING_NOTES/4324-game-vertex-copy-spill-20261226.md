# Vertex texture coordinate copy spill recovery

[Note 1269](1269-game-vertex-coordinate-copy-guarded-match-20261011.md) documents the contract of func_1503D804, now named copyVertexTextureCoordinates for native callers. The identity gate, allocation, publication and sequential halfword copy remain unchanged. The original caller func_1503CF20 and the s32 identity and result ABI are unchanged.

Testing all 720 declaration orders under the selected unrolled IDO profile found a two-word residual. Declaring kind before count puts the count save and reload at sp+0x34 directly at offsets 0x94 and 0xA8. The raw frame is still 64 bytes. The paired entry and exit guards at 0 and 0x174 retain the retail 56-byte frame. This is a guarded match with 94 of 96 words emitted directly. No new direct function credit.

Both owner profiles preserved all 14 neighbors. The independent mixed-profile padder and assembler reproduced the fitted object byte for byte. After installation, binding both streams to the live ELF confirmed only the frame pair differed before guards and all 96 words matched the ROM after guards.

Reused the [record pair copy harness](../../tools/tests/test_game_record_pair_copy_match.py) cases 02, 03 and 09 with the current streams and installed body in place of historical fixtures. The 352 guest cases reached all 96 words. Another 82 exercised alias and callback behavior. Native 32-bit tests passed 66,896 cases per profile at -O0 and -O2 including all halfword values. A wrong second coordinate failed as expected. No new gameplay or full caller-chain run.

Focused Make retained all 1,475 object hashes, ELF, map, binary and progress CSV. Existing duplicate recipe warnings remain. All 5,919 linked C functions match without drift. The retention audit passed for 132 assembly slots. The complete 67,108,864-byte US ROM matched SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a.

91,458 guard rows remain across 1,212 functions, including 1,151 Game, 59 Init and two Debugger routines.
