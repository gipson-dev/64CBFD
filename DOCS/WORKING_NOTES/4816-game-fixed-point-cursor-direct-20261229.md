# Game fixed-point cursor

[advanceFixedPointCursor](../../conker/src/game_16EE20.c#L1096) (func_1514401C) advances a 16.16 cursor by velocity times elapsed ticks. The command bits select the boundary behavior. The [timed packet caller](../../conker/src/game/generated_188F90.c#L110) uses its return value to decide whether to remove the record. See [Note 1078](1078-game-cursor-updater-match-20261007.md) for the full contract.

Both wrapping loops now store the unsigned sum or difference through a u32 pointer and read the resulting position as s32 for the boundary test. The signed read matters when a negative position wraps toward zero. IDO emits the original temporary registers for both loops and the lower-bound path. This removes the last 23 guards from [Note 4806](4806-game-fixed-point-cursor-20261228.md). All 98 words and four relocations match directly, with no stack frame.

## Verification

After a US build in WSL, run `python3 -B scripts/verify-fixed-point-cursor.py --behavior`. The [verifier](../../scripts/verify-fixed-point-cursor.py) rejects any guard for this function and checks raw code and bindings against the fitted object, ELF and prepared image, then supplies current code to the original test oracles.

- 18,944 guest cases covered every flag and index byte, both stack phases, memory access order and 95 reachable words.
- 3,500 arithmetic and alias cases covered shared pointers, tick storage and caller stack locations. Separate checks exercised zero-count traps and unmapped inputs.
- 192 cases covered the nine-word caller fragment including argument setup, the delay slot and result mask. Earlier caller state was seeded.
- 20,182 native 32-bit cases passed at -O2. The native harness excludes invalid division. Gameplay was not tested.

Private fitting reproduced the complete 89-function object and ELF. Production Make preserved all 1,475 object hashes, the ELF with 20,292 symbols, map, binary and progress. The existing incompatible pointer assignment warning involving func_15144B34 remains. All 5,919 converted functions match with zero drift. The inventory retained 132 assembly entries. The 67,108,864-byte US ROM matched SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a.
