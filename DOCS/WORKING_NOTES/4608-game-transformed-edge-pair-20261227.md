# Game transformed edge pair guard reduction

[emitTransformedEdgePair](../../conker/src/game/generated_E8C10.c#L726) (func_150BD740) now names the shared corner and the two base and tip pairs. The second direction is read after the first line callback so changes to the transformed points remain visible. The sample count precedes the direction locals. IDO now reproduces the retail 0x138 frame and all array and direction offsets.

Six of the previous 44 guards remain. The end of the third array and the start of the second array have the same stack address. IDO reuses that address while retail forms it twice. Six instruction sites including two relocated address loads differ in the initial pointer setup. Both versions have 133 words and 13 relocations. The compiler-only count is unchanged.

## Verification

[verify-transformed-edge-pair.py](../../scripts/verify-transformed-edge-pair.py) checks the call at image offset 0x19F120 and compares fresh IDO output, the fitted object, linked ELF and US image. The existing edge-effect test module imports the local n319 baseline ELF. This run used the current linked point arrays and production source for its fixtures.

- All 552 guest cases agreed on the complete modeled machine state, including the twelve transforms and two line submissions on active paths. Cases include absent actors and matrices, two stack phases and callbacks that modify the data.
- Native SDK32 passed 282 cases each at -O0, -O2 and -O3 with strict aliasing and LTO. These tests model the external services. Live gameplay was outside the checks.
- The other seven raw functions in this owner stayed unchanged. All 1,475 object hashes, ELF bytes and 20,292 symbols, map, binary and progress CSV stayed identical. Existing duplicate Make recipe warnings remain.
- All 5,919 linked C functions match without drift. The assembly inventory retained 132 entries. The 67,108,864-byte US ROM matched SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a.

83,687 guard rows remain across 929 Game, 56 Init and one Debugger function.
