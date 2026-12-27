# Game vertex UV wave

[updateVertexUVWave](../../conker/src/game/generated_142560.c#L3419) (`func_1511D394`) now emits 260 of 266 retail words directly in the same 120-byte frame. All 11 relocation sites agree. This retires 41 of the 47 guards from [Note 3348](3348-game-uv-wave-guarded-match-20261219.md).

The callback extracts the low byte of the packed field as its state ID. Narrowing before passing that ID, chaining the allocation with the cache store and separating truncation from the base S addition recover the temporary register sequence and buffer lookup schedule. The active buffer still supplies the T wrap test and the other buffer supplies each T value.

Six guards remain. Words 4 and 6 select t6 instead of v0 for the packed load and mask. Words 76 and 77 select t6 instead of t5 for the phase shift and addition. Words 80 and 90 move the phase spill and reload from SP+0x20 to SP+0x24. All indices are zero-based. The routine remains guarded.

## Verification

- [Regression](../../scripts/verify-vertex-uv-wave.py) compares the raw object, installed slot, linked ELF and retail bytes. It checks all six guard pairs and runs 512 paired MIPS cases with controlled lookup, allocation and float helpers. Cases cover both early returns, new and cached coordinates, both buffers and presets, zero through nine vertices at selected counts, and T values 2048 and 2049. A seven-bit lookup mask fails the test.
- A private freestanding 32-bit GCC harness ran 256 allocation and reuse pairs each at -O0 and -O2. It checked lookup IDs, cache persistence, S truncation, T wrap and brightness phase with fixed trigonometric returns. Live rendering and hardware were not tested.

Focused Make preserved the complete 84-function object, all 1,475 object hashes, ELF, map, binary and progress CSV. Existing duplicate recipe warnings remain. All 5,919 linked C functions match without drift. The assembly audit retained 132 entries. The reconstructed 67,108,864-byte US ROM matched SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a.

86,325 guard rows remain across 988 Game, 57 Init and one Debugger function.
