# Game scaled vertex radius

[updateScaledVertexRadius](../../conker/src/game_30E90.c#L454) (func_15004AAC) now emits all 81 instructions and six relocation entries directly. This retires the 27 word guards from [Note 2271](2271-game-scaled-vertex-radius-initializer-match-20261111.md).

The local square macro exposes repeated scaled coordinate expressions to IDO. Its arguments are side-effect-free loads. Grouping X and Y before adding Z and reusing the maximum for the final radius recover the load order, floating-point registers and integer counter updates. The existing compiler profile stays in place.

For each vertex the routine truncates the squared distance before comparing it to the running maximum. A zero maximum leaves the fields and counters untouched. Otherwise a zero radius initializes both fields. An existing pair is counted as too small if either field is below the measured radius.

## Verification

- The [regression](../../scripts/verify-scaled-vertex-radius.py) compares the compiler output and bindings with the installed object, linked ELF and retail bytes. The aligned image scan found one direct call at ROM 0x31664 and no literal entry pointer.
- All 81 instructions were visited over 248 MIPS cases. The original scene loader call window passed the same cases, including its delay-slot argument and return boundary. This check covers only that window of the caller.
- Native 32-bit builds with undefined behavior checks passed 248 cases each at -O0, -O2 and -O3. Tests include counter wraparound, signed coordinate extremes, zero vertices, and nonuniform scales. At -O3 the harness rejected three deliberate errors in Z scaling, radius comparison and counter increment.
- Cases use finite inputs, nonoverlapping buffers and squared distances within signed conversion range. Gameplay and hardware were not tested.

Focused Make preserved the entire nine-function object, all 1,475 object hashes, ELF, map, binary and progress CSV. Existing duplicate Make recipe warnings remain. All 5,919 linked C functions match with zero drift. The audit retained 132 assembly entries. The reconstructed 67,108,864-byte US ROM matched SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a.

86,068 guard rows remain across 976 Game, 57 Init and one Debugger function. Direct matches total 4,270 Game, 435 Init and 180 Debugger.
