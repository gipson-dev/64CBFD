# Game record dispatch, effects and RDP other mode

The unguarded count advanced to 4,483 of 5,919 (75.74%). The remaining 94,868 guard rows cover 1,436 C functions.

| Function | Raw words | Relocations | Removed | Native name |
| --- | ---: | ---: | ---: | --- |
| func_15076768 | 35 | 9 | 5 | dispatchActorPositionEffect |
| func_15142FBC | 34 | 6 | 3 | emitChangedOtherMode |
| func_1511C548 | 60 | 10 | 2 | advancePairedSineOffsets |
| func_1514DAA4 | 29 | 3 | 2 | createZeroPayloadEffect |
| func_15013000 | 45 | 12 | 14 | dispatchRecordCallbacks |
| func_150C5370 | 48 | 3 | 8 | createType46DistanceRecord |
| func_151D3E6C | 42 | 3 | 8 | submitActorMidpoint |

Narrowing local scopes restored the descriptor, command pointer, sine sample, payload, record flags, distance vector and heading allocation in the seven owners. The three callback pointers occur at extracted image offsets 0x22B30C, 0x22D7F8 and 0x22F578. The record loop has a direct call at offset 0x35524, the distance constructor at 0x17AAB4 and the midpoint helper at 0x12B4D0, 0x12BA1C and 0x12D1C4. The other-mode helper has 50 aligned JAL encodings in the scanned image range.

scripts/verify-game-records-effects-and-other-mode.py checks 335 direct cases per image. scripts/verify-native-game-records-effects-and-other-mode.py runs the live C bodies at O0/O2/O3. Both use controlled helpers, including identity sine and wrap functions, to isolate call ordering and stored results. The tests cover mode cache hits, allocation failures, shortening the record list from a callback, and signed heading adjustments. All 17 IDO diagnostics with source lines referred to unchanged lines outside these functions. No runtime gameplay or rendering acceptance is claimed.

Private padded objects, all 1,475 production object hashes, linked ELF, map, extracted image and progress rows were unchanged. The assembly inventory and README counts passed. The linked recount returned 5,919 exact C slots. The independent US rebuild matched all 67,108,864 bytes, SHA-1 `4cbadd3c4e0729dec46af64ad018050eada4f47a`.
