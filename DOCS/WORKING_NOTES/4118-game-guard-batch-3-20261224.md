# Five direct Game matches

Removing 36 retail word guards leaves 96,642 rows for 1,598 functions. The count without word guards is 4,321 of 5,919 (73.00%), leaving 119 to reach 4,440.

| Function | Raw words | Relocations | Removed | Change |
| --- | ---: | ---: | ---: | --- |
| func_151A1E34 | 45 | 0 | 2 | Read the signed lifetime halfword directly in each ramp |
| func_15169850 | 41 | 1 | 5 | Dereference the supplied value address at each use |
| func_1519C09C | 89 | 5 | 10 | Save the owner before populating the effect configuration |
| func_1502EA0C | 17 | 0 | 10 | Use unsigned packing shifts and store the final byte last |
| func_1517EC1C | 135 | 9 | 9 | Assign the distance in the divisor expression |

The effect constructor shares a 69-function owner with a protected literal pool. The prior compact owner passed the existing profile. Recompiling changed only ten words of this constructor. All 68 neighboring bodies, their positions and relative relocations were identical. The source fingerprint was already stale before this batch. The refreshed profile passed the binding verifier. The facing routine needs the distance assignment for IDO allocation. Eliminating the local left four word differences.

Run `python3 -B scripts/verify-game-guard-batch-3.py` to verify the 327 compact words, 15 relocations and 287 guest calls per image, including all 256 high bytes, both allocation outcomes and all eight depth ranges. Callbacks, allocation and projection are modeled. The native 32-bit fixture passed at O0, O2 and O3 with trapping undefined behavior checks, including all 65,536 signed lifetime values.

All five private padded objects and all 1,475 production object hashes matched the prior build. The ELF, binary, map and progress rows were unchanged. All 541 original assembly slots and 5,919 C matches passed. The US ROM comparison matched all 67,108,864 bytes with SHA-1 `4cbadd3c4e0729dec46af64ad018050eada4f47a`.
