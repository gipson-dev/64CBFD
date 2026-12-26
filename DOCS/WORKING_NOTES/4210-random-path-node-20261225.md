# Random path node selection

`chooseRandomPathNode` (`func_150793D8`) now emits all 102 words and ten relocations directly with the original 56-byte frame. Declaring the player pointer and 16-bit yaw before X and Z puts both coordinate spills at the retail offsets SP+0x24 and SP+0x22. This removes the five guards from [Note 2331](2331-game-random-path-node-guarded-match-20261112.md). The forward declaration now specifies the no-argument interface used by dispatcher slot 180.

## Verification

- `scripts/verify-random-path-node.py` checks the unpadded IDO slot and bindings, linked Game text and data, and the dispatcher window in `func_1507BC14`. Retail and linked MIPS each passed 3,600 handler and 288 dispatcher cases. Access interruption tests also agreed on memory, helper calls and fault locations.
- The installed C passed 9,800 SDK32 cases at each of -O0, -O2 and -O3. Inputs cover fractional coordinates and offsets, resetting both axes when either exceeds ?1180, clamping to ?1200 and reloading the actor and command after the vector helper. The harness checks neighboring nodes and untouched halfwords. Both helpers are modeled. Gameplay remains untested.
- The private padded object, all 1,475 production object hashes, ELF, map, extracted image and progress rows were unchanged. The assembly audit retained 132 slots. All 5,919 linked C functions match. The independent 67,108,864-byte US ROM rebuild matched SHA-1 `4cbadd3c4e0729dec46af64ad018050eada4f47a`.

Game reaches 3,958 of 5,246 direct matches. Across all sections 4,557 of 5,919 (76.99%) match without word guards. The other 1,362 C functions use 93,761 guard rows.
