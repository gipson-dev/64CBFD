# Live group actor walk directly from C

[Note 1728](1728-grouped-live-actor-walk-match-20261025.md) recorded the guarded match for `func_150228E4` (`processLiveGroupActors`). A counted loop now computes the current entry from the index. It reads the live group count and the next actor ID after callbacks. IDO emits the full 45-word routine with its 48-byte frame and seven relocation sites. All four scheduling guards are gone. The other 56 raw functions retained their bytes and relative relocations.

Run `python3 -B scripts/verify-game-live-actors.py` with Unicorn available. The guest tests exercised all 45 words across 1,968 cases against the model using raw, fitted and retail code. Another 180 cases exercised the nine-word window in func_1501EA18 around 0x1501EB60, including changes to the group argument before func_150227BC. The full 136-word caller was checked statically. Native tests passed 102,400 cases at each of -O0, -O2 and -O3 with UBSan and rejected six negative controls at -O2. No live gameplay was tested.

Focused Make preserved all 1,475 object hashes, ELF, map, binary and progress CSV. Existing duplicate recipe warnings remain. All 5,919 linked C functions match without drift and 132 assembly slots remain. Independent verification matched the complete 67,108,864-byte US ROM with SHA-1 `4cbadd3c4e0729dec46af64ad018050eada4f47a`.

91,495 guard rows remain across 1,217 functions, including 1,156 Game, 59 Init and two Debugger routines.
