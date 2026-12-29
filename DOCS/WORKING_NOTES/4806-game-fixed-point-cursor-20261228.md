# Game fixed-point cursor

[advanceFixedPointCursor](../../conker/src/game_16EE20.c#L1096) (func_1514401C) advances a 16.16 cursor by velocity times elapsed ticks. The command bits select the boundary behavior. The [timed packet caller](../../conker/src/game/generated_188F90.c#L110) uses its return value to decide whether to remove the record. See [Note 1078](1078-game-cursor-updater-match-20261007.md) for the full contract.

Keep the table count in an unsigned byte before computing the inclusive limit. Adding the unsigned tick product to the old position in that order lets IDO emit the retail addition and recover the initial register allocation. All four relocations and the frameless ABI are unchanged. IDO now matches 75 of 98 words directly. The remaining 23 guards check updated register choices and retain their previous replacements. They cover the wrapping loops and scratch registers on the lower-bound path.

## Verification

After a US build in WSL, run `python3 -B scripts/verify-fixed-point-cursor.py --behavior`. The [verifier](../../scripts/verify-fixed-point-cursor.py) checks raw differences, fitted bindings, ELF and prepared image, then supplies current code to the original test oracles.

- 18,944 guest cases covered every flag and index byte, both stack phases, memory access order and 95 reachable words.
- 3,500 arithmetic and alias cases covered shared pointers, tick storage and caller stack locations. Separate checks exercised zero-count traps and unmapped inputs.
- 192 cases covered the nine-word caller fragment including argument setup, the delay slot and result mask. Earlier caller state was seeded.
- 20,182 native 32-bit cases passed at -O2. The native harness excludes invalid division. Gameplay was not tested.

Private fitting reproduced the complete 89-function object and ELF. Production Make preserved all 1,475 object hashes, the ELF with 20,292 symbols, map, binary and progress. The existing incompatible pointer assignment warning involving func_15144B34 remains. All 5,919 converted functions match with zero drift. The inventory retained 132 assembly entries. The 67,108,864-byte US ROM matched SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a.
