# Timed trail sampling and box dimensions

The existing IDO 5.3 profiles distinguish integer 2 from 2.0f in these expressions. The other operand is already floating-point. With integer 2, IDO emits the original multiply for the trail and the three original divides for the box. The float literal instead led to doubling by addition and multiplying by a reciprocal.

- [Trail sampler](124-game-float-scale-offset-match-20260926.md) sampleTimedTrail (func_151BD750) now uses the shared Trail161520 callback type and reads a signed counter at 0x80. It samples before adding the tick count modulo 65536. All 19 words and six relocations match without 15 guards.
- [Box setup](142-game-dimension-ratio-setup-match-20260926.md) setBoxDimensionsAndRatios (func_150492CC) writes the dimensions and halves before substituting the fallback divisor for zero width. All 33 words and 18 relocations match without 16 guards.

## Verification

Run `python3 -B scripts/verify-trail-and-box.py` under WSL.

- The [verifier](../../scripts/verify-trail-and-box.py) checks fresh IDO output and linked slots. The full func_15134E48 dispatcher ran 105 ticks using D_80089B5C entry 3. Another 180 cases entered at the four retail box calls with prepared o32 arguments and checked all eight outputs and boundary sentinels. These isolate the call instructions from the rest of the box callers.
- Native 32-bit tests ran all 65,536 signed timer values and 257 boxes per profile at -O0, -O2 and -O3. Mutating the multiplier, divisor and zero-width fallback failed as expected.
- Only the two intended raw function payloads changed. The six existing pointer/integer diagnostics in generated_1E73B0.c were unchanged. The two padded objects (57 and three functions) and independently linked ELF matched byte for byte. Focused production Make preserved all 1,475 object hashes, ELF, map, decompressed image and progress CSV. Existing duplicate recipe warnings remain.
- All 5,919 linked functions match without drift. The inventory retained 132 assembly slots. The 67,108,864-byte US ROM matched SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a. No gameplay or hardware tests ran.

The remaining 88,949 guard rows cover 1,062 Game, 57 Init and one Debugger function.
