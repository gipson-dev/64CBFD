# Burst motion and half-height

[Note 462](462-game-accelerated-motion-integrator-match-20260929.md) described an accumulation at 0x1C. The previous C did read that destination, but the linked code used the correct base via a guard. Retail instruction 0x1515B9F0 loads the original extent at 0x7C. Each tick sets half-height at 0x1C to that base plus the extent scale times the sum of the new and old velocities times 0.5. The previous half-height does not feed back into this calculation.

updateBurstMotionAndExtent (func_1515B994) uses the payload initialized by func_1515B674 and copied to offset 0x70. Loading old velocity, timestep and acceleration in that order and advancing velocity in place gives IDO the retail schedule. All 31 words and two relocations match directly. The 14 guards are gone.

## Verification

Run `python3 -B scripts/verify-burst-motion.py` under WSL.

- The [verifier](../../scripts/verify-burst-motion.py) checks fresh IDO output for the updater and func_15154C90. Retail table D_8008ACC8 entry 2 calls the updater. The dispatcher ran 1,944 MIPS ticks across 648 three-tick sequences with full 256-byte fixture comparisons.
- Native 32-bit tests ran 15,147 ticks per profile at -O0, -O2 and -O3. Restoring feedback from 0x1C, subtracting the old velocity or doubling the acceleration contribution failed as expected.
- The pre-padding pool check rejected the changed raw code. Recompiling the previous source proved that only the intended 124 bytes could differ within the 2,864-byte text. All 12 function boundaries, 94 relocation sites and the 64-byte pool stayed fixed. [Tools commit 7e8edc5c](https://github.com/gipson-dev/64CBFD-Tools/commit/7e8edc5c94f0063bb871ddcebdb7f182b6e5cd34) updates the body and text hashes. Crossed manifests and separate code and literal mutations were rejected.
- The private padded object and independently linked ELF matched byte for byte. Focused production Make preserved all 1,475 object hashes, ELF, map, decompressed image and progress CSV. Existing duplicate recipe warnings remain.
- All 5,919 linked functions match without drift. The inventory retained 132 assembly slots. The 67,108,864-byte US ROM matched SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a. No gameplay or hardware tests ran.

The remaining 89,001 guard rows cover 1,065 Game, 57 Init and one Debugger function.
