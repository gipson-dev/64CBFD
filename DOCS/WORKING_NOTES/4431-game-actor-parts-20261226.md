# Actor part renderer

renderActorParts (func_1502CCFC) now emits all 532 words and 47 relocations directly with the original 336-byte frame. [Note 1226](1226-game-actor-color-provider-and-complete-renderer-byte-match-20261010.md) recorded the previous 531 guard rows. Those included unchanged dependencies as well as instruction changes.

Both visibility masks use the low five bits of the part index. IDO emits SLLV while portable builds explicitly mask the count. Continuing the loop immediately after the mode-three alternate list restores the distinct branch and delay slot for that path. This also recovers the original register assignments and lighting schedule.

## Verification

Run `python3 -B scripts/verify-actor-parts.py` under WSL. The [verifier](../../scripts/verify-actor-parts.py) compares fresh IDO output, production relocations, linked instructions and retail bytes. It requires execution of all 532 words.

- 273 guest cases covered rendering modes, visibility gates, callback mutations and lighting flags. Another 168 connected cases ran the dispatcher, color and matrix paths without translating any return addresses.
- Each SDK32 profile ran 330 cases at -O0, -O2 and -O3. The native fixture uses the current lighting pointer types and still records all fourteen arguments. The harness rejected four mutations affecting fog, primitive color, actor state and lighting arguments.
- The private 38-function object and independently linked ELF matched byte for byte. Focused production Make preserved all 1,475 object hashes, ELF, map, decompressed image and progress CSV. Existing duplicate recipe warnings remain.
- All 5,919 linked functions match without drift. The inventory retained 132 assembly slots. The 67,108,864-byte US ROM matched SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a. No gameplay or hardware tests ran.

The remaining 89,191 guard rows cover 1,069 Game, 57 Init and one Debugger function.
