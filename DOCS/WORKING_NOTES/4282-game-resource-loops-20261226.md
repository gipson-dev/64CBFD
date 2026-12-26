# Game resource loops

## Game

- [Two-slot cleanup](438-game-two-slot-resource-cleanup-match-20260929.md) `func_150F739C` (`releaseResourcePair`) now uses a signed loop index with explicit byte narrowing after each increment. All 28 words and two relocations match without the five guards. The six neighboring routines are unchanged.
- [Record relocation](2188-game-record-list-relocation-match-20261108.md) `func_1509CF28` (`loadAndRelocateRecordLists`) now initializes and advances the index, offset and cursor together. The inner loop still reloads the live table base for each pair. All 75 words and three relocations match without the 22 guards. The 18 neighbors are unchanged.

## Verification

- `scripts/verify-release-resource-pair.py` passed 96 guest cases covering direct calls and both wrappers, including mutation of the second slot and final handle. SDK32 passed 48 cases each at -O0 and -O2 and rejected both shortened-loop controls.
- `scripts/verify-record-list-relocation.py` passed 876 guest cases (867 returns and nine expected unmapped reads), 240 caller-window checks and 736 native cases per profile at -O0, -O2 and -O3 with trapping UBSan. All 16 negative controls were effective. Tools commit `66d9c3ea` keeps both initializer mutations effective inside a for loop. These tests model helpers and do not establish full gameplay behavior.
- Production Make preserved all 1,475 object hashes, ELF, map, binary and progress. Existing duplicate recipe warnings remain. All 5,919 linked C functions match without drift. The inventory retains 132 assembly slots. Independent US ROM verification matched all 67,108,864 bytes with SHA-1 `4cbadd3c4e0729dec46af64ad018050eada4f47a`.

The 1,255 guarded functions use 92,542 rows across 1,189 Game, 60 Init and six Debugger functions.
