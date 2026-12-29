# Game state tile size direct match

[updateStateTileSize](../../conker/src/game/generated_1228D0.c#L204) initializes the one-command counter just before the fixed-coordinate flag. Both locals are now live across the state switch. IDO places the counter in a2 and emits its initialization before the source-pointer branch. All 109 words match retail directly, with a 24-byte frame and no relocations. All 55 guards from the [original match](2753-game-state-tile-size-command-guarded-byte-match-20261128.md) are gone.

The missing-source return and first signed G_SETTILESIZE scan remain unchanged. The callback still requires a terminating opcode for valid input. The native tests use defined states 0, 1 and 2 and finite values. They do not claim defined C behavior for malformed display lists or an uninitialized factor.

## Verification

- [The verifier](../../scripts/verify-state-tile-size.py) compiles the owner using the current Make recipe. Raw, fitted, linked and retail bytes agree across the full 436-byte slot. The 27-entry dispatch table agrees with retail and slot 21 points to this callback.
- The guest checks covered 663 cases per stream and all 104 reachable words, plus 138 access cuts, 12 sparse runs and ten storage fault groups. The 17-word caller window exercised 133 cases per stream with the callback return in s2. The full parent was not executed.
- SDK32 native checks passed 769 cases per profile at -O0, -O2 and -O3 with LTO and rejected ten faulty variants. The fixture uses N64 opcode byte order and checks the resulting native command word numerically.
- All 23 fitted neighbors, both compile recipes' other functions and literal pools, and the complete fitted object stayed unchanged. Focused Make preserved all 1,475 object hashes, ELF, map, binary and progress. The 67,108,864-byte US ROM matched SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a.
- Game has 795 guarded functions and 68,534 rows. Overall 845 functions retain 75,579 rows. All 5,919 linked functions match with zero drift.
