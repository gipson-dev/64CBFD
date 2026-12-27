# Region particle emitter

[Note 3173](3173-game-region-emitter-match-20261217.md) established the region payload, enable gate and random call order. emitRegionParticles (func_151082D0) now emits all 226 words and 20 relocations directly with the original 264-byte frame. Keeping the 0x8000 and 0x4000 flags separate alongside the random 0x40 bit restores the IDO temporary register sequence. The combined bits and draw count are unchanged. Nine guard rows were removed.

## Verification

Run `python3 -B -m unittest -v tools.tests.test_game_region_emitter` under WSL with the [updated tools test](https://github.com/gipson-dev/64CBFD-Tools/blob/7b0e007418b92c73a99d1f6513b12043ab6ce5d7/tests/test_game_region_emitter.py).

- The test compiles the raw IDO object from the Make recipe, verifies the complete 16-byte literal pool and binds .rodata to D_800A2450 before comparing instructions and relocations with production. The linked body agrees with the retail image.
- The MIPS model exercised all 226 words across 1,962 cases. Twelve additional cases enter the dispatcher func_15149264 through slot 38 with both enable flags, three allocation masks and two stack alignments. Helper results are modeled.
- SDK32 builds at -O0, -O2 and -O3 each passed 255 cases. Removing either fixed flag independently failed the native check as expected.
- The private three-function object and independently linked ELF were byte-identical. Focused production Make preserved all 1,475 object hashes, ELF, map, decompressed image and progress CSV. Existing duplicate recipe warnings remain.
- All 5,919 linked functions match without drift. The inventory retained 132 assembly slots. The 67,108,864-byte US ROM matched SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a. No gameplay or hardware tests ran.

The remaining 88,940 guard rows cover 1,061 Game, 57 Init and one Debugger function.
