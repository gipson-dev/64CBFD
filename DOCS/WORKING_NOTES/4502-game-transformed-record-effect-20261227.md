# Game transformed record effect

[initializeTransformedRecordEffect](../../conker/src/game_40490.c#L746) (func_150144B8) now compiles directly to all 165 retail words with 13 relocation sites. This removes all six guards from [Note 2768](2768-game-record-transformed-effect-initializer-guarded-byte-match-20261129.md).

Reading D_80096688 into angleScale after the direction helper captures the common factor for yaw and pitch. Declaring it between the packet and the matrix places the transformed point at sp+0x38 and the matrix at sp+0x44 in the same 192-byte frame. The second coefficient D_8009668C is still read after the angle calculation.

## Verification

Run `python3 -B scripts/verify-transformed-record-effect.py` after building. It checks the absence of guards, the raw compiler bytes and relocations against the production object, and the bound compiler and linked streams against the US image. Both coefficients are checked against the ROM.

- The private and installed checks each passed 2,258 guest cases per stream, including aliases and memory faults. The independent model checked public memory, helper calls, observed data, failures and the successful return value.
- The direct native call and existing C dispatcher each passed 2,025 cases per profile at -O0, -O2 and -O3, for 12,150 executions. All six mutations were rejected, including a premature read of the second coefficient. Native coverage excludes literal guest-address aliases, access faults and NaN payload comparisons.
- The entire 32-function object stayed identical. Focused Make retained all 1,475 object hashes, the ELF, map, binary and progress CSV. Duplicate recipe warnings remain. No gameplay was tested.
- All 5,919 linked C functions match without drift. The audit retained 132 assembly slots. The 67,108,864-byte US ROM matched SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a.

87,495 guard rows remain across 1,013 Game, 57 Init and one Debugger function.
