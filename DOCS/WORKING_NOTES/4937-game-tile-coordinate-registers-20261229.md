# Game tile coordinate registers

[updateActivityTileOrigins](../../conker/src/game/generated_10CD70.c#L36) (func_150DF920) now emits 150 of 172 words directly. This brings the 43 guards from [Note 4936](4936-game-activity-tile-origins-20261229.md) down to 22.

## Compiler result

The second display-list scan keeps the signed command byte in the existing opcode local. After testing activity, the lower tile coordinate reuses the activity word. The unsigned addition preserves wrapping before the final 12-bit mask. The inactive path initializes both coordinates to two. These changes remove 21 guards without introducing new sites. Nine existing checks follow different raw temporary registers with their original replacements.

The [regression](../../scripts/verify-activity-tile-origins.py) derives the remaining differences independently of the CSV. It checks the 72-byte versus 112-byte frame, two private pointer spill locations, exchanged address setup with both relocations, five equality comparisons and the temporary registers in the final packed command. The derived code and bindings must equal the production object. Separate negative trials rejected a bit flip in each of 172 words and removal of each of 12 relocations.

## Verification

The live model passed 305 cases at four rounding modes and 192 caller cases including table slot seven. The fitted and retail streams agreed across 121 access cuts, 121 sparse memory tests and 24 invalid pointer or stack pairs. These comparisons do not establish hardware trap behavior or identical raw private frames. The two unreachable signed division correction words are covered by byte comparison. SDK32 passed 8,192 executions across -O0, -O2, -O3 and LTO. Seven altered controls were rejected.

All 1,475 production object hashes, the isolated and production ELFs, map, binary and progress CSV stayed identical. The 67,108,864-byte US ROM matches SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a. The ledger contains 75,764 rows comprising 72,913 modifications and 2,851 checks. Assembly retention and conversion counts remain unchanged.
