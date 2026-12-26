# Vertex texture scrolling guard reduction

`func_15062FC0` (`scrollVertexTextureCoordinates`) indexes the mesh's vertex pointer table at offset 0x28C after computing the mesh base. The current pointer uses the full selector. The source uses the result of comparing that selector with zero. The two signed coordinate comparisons and wrapping 32-bit offsets follow [Note 2738](2738-game-vertex-texture-coordinate-updater-guarded-byte-match-20261127.md).

The updated C emits 91 of 106 bound words directly, up from 85. IDO now selects the retail base and selector registers and emits the T-coordinate addition in retail operand order. Six guards were removed and the expected inputs at +0x24 and +0x2C were updated. The remaining 15 changes are register fields in the pointer and part lookup. There is no new compiler-only function credit.

Run `python3 -B scripts/verify-game-vertex-scroll.py` under WSL. Both the raw and fitted routines passed 3,096 guest cases each, including aliasing, ordered memory access and the preserved registers. All 106 words executed. For each version, 392 cases ran the complete 68-word caller at 0x150ED638 and 18 ran the four-word call window at 0x15062270. The full second caller was outside this test.

Native 32-bit tests passed 409,120 cases each at -O0, -O2 and -O3 using the Note 2738 typed fixture and byte reference. Two negative controls reversed the source bank test and changed the negative T-coordinate correction. Both failed with the expected exit code. No gameplay or hardware validation is claimed.

The other 88 functions in the padded unit retained their code and relocations. The production object matched the private build and 1,474 other object hashes stayed fixed. The independent and production links reproduced the baseline ELF byte for byte. The map, decompressed image and progress CSV were unchanged. IDO still warns about pointer and integer combinations in two unrelated routines. Existing duplicate Make recipe warnings remain. All 5,919 linked C functions match without drift. The retention audit passed for 132 assembly slots. The complete 67,108,864-byte US ROM matched SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a.

90,757 guard rows remain across 1,165 functions, including 1,107 Game, 57 Init and one Debugger function.
