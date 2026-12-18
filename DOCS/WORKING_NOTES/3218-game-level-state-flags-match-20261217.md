# 3218 - Level-specific actor flags

`func_15130230` selects `func_150E0D90` through slot 12 of `D_80089670` at 0x800896A0. The callback checks the actor byte at 0x23E and requests or releases state 8. In the request path, the four float defaults still apply if the request fails. Only a successful request sets the two halfwords and calls `func_15124B18`.

Level 30 submits script 0x4044 and queries 0x4042 and 0x4044. Level 47 clears bit 31. The independent level 27 check queries 0x406E and 0x406F. The replay includes changing the level during the 0x4044 query to verify the later reload.

## Match evidence

- IDO emits the full 180-word function and 40-byte frame. Sixteen guards change only the level ID register from v0 to v1 in six address pairs and four comparisons. All branch displacements, call results and 23 relocations are preserved. Five link layouts passed.
- The original dispatcher and all five helper slots match retail. The replay used simulated helper responses for 1,568 cases including selector zero, state gates, script results and level changes. Retail, raw C, padded and linked code agreed on call order and public writes. Coverage reached 177 of 180 words. The three skipped words follow unconditional branches and their delay slots.
- Native 32-bit C passed at -O0, -O2 and -O3 and rejected all six mutations. Hardware and gameplay remain untested.
- Private and production Make matched the independent image prediction. The audit checked 1,455 objects, 5,947 unchanged neighboring functions and 189,088 protected bytes. All three functions in `generated_10E240.c` match. Production ELF SHA-256 is `3b64328f0b4d87f6c7e688e54cb7ce654107f906a669e127d09793d93c4d05d8`.

The recount gives 5,182 / 5,527 overall (93.76%) and 4,509 / 4,854 Game (92.89%). Another 69 matches reach 5,251.
