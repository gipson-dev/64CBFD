# Game camera floor

[updateCameraFloorTarget](../../conker/src/game/generated_157840.c#L42) (`func_1512A390`) now emits 529 of 538 retail words directly in its 128-byte frame. Nine of the 18 guards from [Note 3200](3200-game-camera-floor-match-20261217.md) are removed.

## Compiler scheduling

When the alternate surface at +0x360 lies above the current floor and below camera Y, store it as the floor and then copy the floor to the vertical target. This preserves the store order. IDO now uses f0 directly for the surface comparisons, both stores and the later 50-unit offset.

Two guards still move the tracked actor pointer from SP+0x64 to SP+0x58. Seven adjust the register choices for the final mode and tracked actor flag checks. All 35 relocations agree. The routine remains guarded.

## Verification

- The [verifier](../../scripts/verify-camera-floor.py) checks the IDO object against the installed function and requires all differences to equal the nine remaining ledger entries. The [tools test](https://github.com/gipson-dev/64CBFD-Tools/commit/77405c98ad0e91d42b1cb059b5828e5bfacc2c04) checks the retail caller sites, helper targets, constants, linked words and permitted register changes.
- The private MIPS replay compared 4,096 cases across seven caller contexts. Calls and observable writes agreed with retail. It visited 503 of 538 word positions with modeled helpers.
- Native 32-bit GCC replay passed the same fixtures at -O0, -O2 and -O3 and detected seven deliberate mutations. Live camera behavior and hardware were not tested.

Focused Make preserved the complete 15-function object, all 1,475 object hashes, ELF, map, binary and progress CSV. Existing duplicate recipe warnings remain. All 5,919 linked C functions match without drift. The assembly audit retained 132 entries. The reconstructed 67,108,864-byte US ROM matched SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a.

86,288 guard rows remain across 987 Game, 57 Init and one Debugger function.
