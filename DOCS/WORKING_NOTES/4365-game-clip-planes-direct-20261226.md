# Pending clip planes directly from C

[Note 1378](1378-view-clipping-command-and-queue-reconstruction-20261014.md) documented the original queue and command. func_1510B51C now has the native alias applyPendingClipPlanes.

The scan reads the near and far planes directly from the indexed pair instead of keeping a second cursor and a far-plane temporary. It still passes the current field of view and scale, marks a submitted row consumed through its near plane and clears the dirty flag even for an empty queue. All 55 words and 11 relocation sites match with the seven floating-point register guards removed. The other 12 functions kept their bytes and relocations.

Run `python3 -B scripts/verify-game-clip-planes.py` under WSL. It checks the raw queue against the fitted slot, ELF and retail, plus the caller at 0x150188EC. The command and queue passed 3,080 and 1,800 guest cases respectively. The tests also covered 1,600 access interruptions and 180 connections to the matrix child. Native32 passed 180 cases per profile at -O2 and -O0. Nine negative controls failed as expected per profile. The SDK providers are modeled. No live rendering or hardware test was performed.

Independent padding and assembly reproduced the full fitted object. Focused Make preserved all 1,475 object hashes, ELF, map, binary and progress CSV. Existing duplicate Make recipe warnings remain. All 5,919 linked C functions match without drift. The retention audit passed for 132 assembly slots. The complete 67,108,864-byte US ROM matched SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a.

91,040 guard rows remain across 1,179 functions, including 1,121 Game, 57 Init and one Debugger function.
