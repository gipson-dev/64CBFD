# Pending view settings directly from C

[Note 1377](1377-pending-view-queue-reconstruction-20261014.md) documented the guarded queue. func_1510B3B0 now has the native alias applyPendingViewSettings.

Use the declared three-float rows directly. The signed loop checks the inclusive last view on each iteration, passes X, Y and scale in that order, then marks the submitted scale consumed. The dirty flag clears even for an empty queue. Indexing the rows removes three argument-load and temporary-register guards. The raw slot matches all 42 words and nine relocation sites. All 12 other functions kept their bytes and relocations.

Run `python3 -B scripts/verify-game-pending-views.py` under WSL. The verifier compares the fresh object, fitted slot, ELF, retail and the six-word caller window starting at 0x150188C4. The installed queue passed 4,704 guest cases, 2,052 memory access interruption comparisons and 96 cases connected to the projection and matrix routines. Native32 passed 2,352 cases per profile at -O2 and -O0, rejecting six controls per profile. The SDK and trig helpers are modeled. No live rendering or hardware test was performed.

Independent padding and assembly reproduced the full fitted object. Focused Make preserved all 1,475 object hashes, ELF, map, binary and progress CSV. Existing duplicate Make recipe warnings remain. All 5,919 linked C functions match without drift. The retention audit passed for 132 assembly slots. The complete 67,108,864-byte US ROM matched SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a.

91,047 guard rows remain across 1,180 functions, including 1,122 Game, 57 Init and one Debugger function.
