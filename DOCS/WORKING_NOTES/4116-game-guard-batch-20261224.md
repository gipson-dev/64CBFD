# Seven direct Game matches

Run `python3 -B scripts/count-unguarded.py` to join C progress rows to the patch CSV by owner and function. Count each guarded function once regardless of row count. The US build moved from 4,300 to 4,307 of 5,919 C functions without retail word guards (72.77%). Reaching 75% requires 4,440 at this denominator. Other object adjustments and alignment padding remain separate.

| Function | Raw words | Relocations | Guards removed | Source change |
| --- | ---: | ---: | ---: | --- |
| func_1516865C | 105 | 2 | 14 | Finish the low V coordinates before clearing the sprite halfword |
| func_150BDB3C | 11 | 0 | 4 | Multiply the signed halfword directly by eight, defined even for negative values |
| func_1508EF80 | 55 | 6 | 8 | Compute both pivot deltas before converting degrees |
| func_15043CA4 | 58 | 4 | 2 | Compare the write cursor with the read cursor |
| func_150C851C | 57 | 4 | 4 | Compute the random span before the base |
| func_150F02A0 | 8 | 0 | 4 | Index the owner word using the slot byte directly |
| func_151CD224 | 36 | 1 | 6 | Form the inline record address before sampling |

The private IDO screen compared candidate payloads and relocations. Each complete padded object matched the production baseline before installation. The focused Make rebuild preserved all 1,475 object hashes, ELF, map, binary and progress rows. The patch table now contains 96,764 rows for 1,612 C functions.

Run `python3 -B scripts/verify-game-guard-batch.py` for all 330 raw words, 17 relocations and 297 calls per image. The guest tests use the original ring helpers, Init copy code and Game trigonometry. They model the sampler, notification and RNG. A private freestanding 32-bit fixture tested the extracted C at O0, O2 and O3 with undefined behavior traps, modeled types and helper functions. It covered every signed halfword input to the scale operation and every byte index. These checks cover the changed functions in isolation.

All 541 original assembly slots and the retention table passed. The linked recount found 5,919 exact C matches. The independent US ROM rebuild matched 67,108,864 bytes with SHA-1 `4cbadd3c4e0729dec46af64ad018050eada4f47a`.
