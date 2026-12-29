# Game fixed-span points

[initializeFixedSpanPoints](../../conker/src/game/fixed_span_points.c#L4) (func_151B4B78) now emits 27 of 41 words directly. Naming the current point lets IDO store Y and Z before stepping X at +0x44 through +0x4C. The 14 remaining guards at +0x50 through +0x80 and +0x88 cover the scheduling of independent stores, the cursor advance and the final addition in the loop delay slot. The build checks the complete raw loop digest and both literal relocations before applying these guards. See [Note 4449](4449-game-fixed-span-points-20261227.md) for the previous schedule.

## Verification

Run `python3 -B scripts/verify-fixed-span-points.py` under WSL after building US. Both MIPS streams passed 256 flag cases including 60 literal aliases. The new write trace checks that each of the 30 position components is stored exactly once and that the flag byte is written last. The native harness checked the entire 312-byte owner in 256 cases per profile at O0, O2 and O3 and rejected three mutations.

The independent 17-function object and ELF matched the baseline. Production preserved all 1,475 object hashes, ELF, map, binary and progress. All 5,919 converted functions match without drift. The math pool replay passed 912 retail cases under each native profile. The assembly inventory and Debugger float regression passed. The US ROM matched all 67,108,864 bytes with SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a. No gameplay testing ran.

## Other trials

The two-difference resetParallelContextArrays candidate exchanged the destinations of two cursor moves at +0x74 and +0x78. This changes the order of the F70 and 10F0 writes. The original five guards and source remain. Direct shifts in drawDebuggerFloat also changed the earlier register allocation, leaving five differences. Both existing Debugger guards remain.
