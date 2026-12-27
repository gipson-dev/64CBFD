# Basis and angular band emitters match directly

| Routine | Words | Relocations | Guards removed |
| --- | ---: | ---: | ---: |
| [emitBasisBandRequests](../../conker/src/game/generated_17CAF0.c#L297) (func_1514FF44) | 141 | 13 | 8 |
| [emitAngularBandRequests](../../conker/src/game/generated_17CAF0.c#L344) (func_15150178) | 162 | 14 | 8 |

Both functions recover the 184-byte frame with the velocity vector at sp+168. Declaring the counter first and letting IDO evaluate the random draws as arguments recovers the three multiply operand orders in each routine. The native branch explicitly sequences the same draws. The basis version checks the vector gate before drawing the count. The angular version samples two angles before the radius. Both submit to func_151D9014.

## Shared literal pool

The compact pool starts at D_800A5FF0. IDO emits two 1.4f literals, the 0x3F0F9DB3 request field for func_1515080C, and two 1.7f trail literals. [The Make check](../../scripts/verify-trail-factories.py) validates all five words, twelve padding bytes, all five function extents and ten relocation sites. The padded object changes four pairs of literal bindings and addends. Their linked addresses stay the same. The first pair already used D_800A5FF0.

## Verification

- [Band emitter tests](../../scripts/verify-band-emitters.py) checked fresh raw, fitted and linked output for all five slots, nine direct caller sites, and the literal bytes against the US image. Each single-bit literal corruption was rejected.
- Each recovered routine passed 1,024 MIPS cases covering the byte channel, two stack phases, empty and repeated emissions, and parameter changes between submissions. The SDK32 harness passed 1,024 cases per profile at -O0, -O2 and -O3. It caught a changed constant, angle and probability test at each level. Helpers are modeled. No live gameplay or hardware test ran.
- The existing localized and angular trail checks passed 256 cases each and checked 651 requests.
- Production reproduced the private prediction. The other 1,474 object hashes stayed identical. Two of 20,292 symbol entries reordered. All 43 changed ELF bytes were metadata, with the same decoded symbols, map, extracted image and progress CSV. The complete 67,108,864-byte US ROM passed direct comparison and SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a. Existing Make recipe warnings remain.

All 5,919 linked functions match with zero drift. The 88,684 remaining guard rows cover 1,042 Game, 57 Init and one Debugger function. The 132 assembly slots remain unchanged.
