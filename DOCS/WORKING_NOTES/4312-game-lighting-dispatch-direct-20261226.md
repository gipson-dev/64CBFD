# Lighting dispatcher directly from C

[Note 1102](1102-game-lighting-dispatcher-match-20261007.md) recorded the guarded match for `func_151462C8` (`dispatchDisplayListLighting`). In the position path, bit zero contributes 2 and bit one contributes 16 to the mandatory 8. Computing the second contribution at the call and keeping the direction assignment with the opening of the call lets IDO load the index before clearing the temporary. The guards at 0x138 and 0x13C are gone. Actor selection, global fallback and resource checks are unchanged.

Run `python3 -B scripts/verify-game-lighting-dispatch.py`. The 124 words, 72-byte frame and 13 relocation sites match. The other 83 raw functions preserved their bytes and relative relocations. The fitted object was identical. Bound bytes agree with the linked ELF and US reference. All six direct call sites and delay slots were compared statically.

The live dispatcher passed 32,768 native 32-bit cases. Guest replay covered 30,722 mode, actor, index and flag cases, 872 coordinate and slot cases, 436 lazy resource cases, seven required-storage checks and four signed-index cases. The tests reached 122 executable words. They model the helper calls and do not establish live rendering behavior.

Focused Make preserved all 1,475 object hashes, ELF, map, binary and progress CSV. Existing duplicate recipe and pointer type warnings remain. All 5,919 linked C functions match without drift and 132 assembly slots remain. Independent verification matched the complete 67,108,864-byte US ROM with SHA-1 `4cbadd3c4e0729dec46af64ad018050eada4f47a`.

91,659 guard rows remain across 1,218 functions, including 1,157 Game, 59 Init and two Debugger routines.
