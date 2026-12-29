# Game tile stack and opcodes

[updateActivityTileOrigins](../../conker/src/game/generated_10CD70.c#L36) now emits the retail 112-byte frame and saves and reloads the command pointer at sp+0x48 and the fade cursor at sp+0x38. Declaration order and the signed SDK opcode locals account for these changes. No padding variables or compiler flag changes were needed.

G_SETTIMG, G_ENDDL and G_SETTILESIZE are read as signed command bytes. The scan compares against the cast G_ENDDL constant, while the final test uses a signed local. Using one local for both checks increased the routine's size. Keeping these uses separate recovers the retail instruction count and the register order at words 94, 102 and 106.

Nine of the 22 guards from [Note 4937](4937-game-tile-coordinate-registers-20261229.md) are gone. Thirteen remain for two address setup instructions, two equality comparisons and nine packing instructions. No new offsets are guarded.

## Verification

Run `python3 -B scripts/verify-activity-tile-origins.py` after building US. The schedule verifier checks the frame and both spill pairs directly. Separate negative trials rejected all 5,504 single-bit changes and removal of each of the 12 relocations.

The replay passed 305 guest cases across four rounding modes and 192 caller cases. Two unreachable signed division correction words match statically. Fitted and retail comparisons covered 121 access cuts, 121 sparse cases and 24 invalid pointer or stack pairs. The SDK32 suite passed 8,192 executions at O0, O2, O3 and LTO. No hardware or gameplay run was performed.

Both raw compiler profiles preserved the 12 neighboring functions and bindings. The independent and production ELFs, all 1,475 object hashes, map, binary and progress CSV were unchanged. The 67,108,864-byte US ROM matches SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a. The project has 75,695 guard rows including 72,844 modifications and 2,851 checks.
