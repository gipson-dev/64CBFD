# Game attachment subtype exits

[updateAttachmentPoints](../../conker/src/game/generated_1B74A0.c#L34) now emits 90 of 96 words directly, up from 77 in [Note 4989](4989-game-attachment-points-scheduling-20261229.md). The callback failure returns zero. A successful callback with the enabled byte clear returns one without transforming either point. Otherwise the updater rereads the resource because the callback can replace it.

The selected matrix is now a float pointer shared by both transforms. The named boundary after the flags update lets IDO fold the jump into the success return. The matrix address addition, subtype branches and return schedule now match directly.

The six remaining guards move three saves and three reloads of v1 from sp+0x38 to sp+0x3C. The verifier checks the exact instructions at zero-based word indices 10, 11, 35, 37, 58 and 63. The frame remains 80 bytes with five original relocations.

## Verification

Run python3 scripts/verify-game-attachment-points.py against the US build.

- Both raw IDO and retail passed 2,048 guest fixtures and 1,024 dispatcher-window cases each. The dispatcher check covers the removal decision at 0x1513D038. Helpers are modeled.
- Native SDK32 passed 1,536 cases and eight negative controls per profile at -O0, -O2 and -O3 with UBSan. Negative indices other than the -1 sentinel are excluded from native execution.
- All five raw neighbors matched. The private fitted object and independent ELF matched the baseline. Production preserved 1,475 object hashes, ELF, map, binary and progress CSV. All 5,919 converted functions matched without drift. The 67,108,864-byte ROM matched SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a.

Private evidence lives in conker/build/asm-5051-private. No host code or assembly changed.
