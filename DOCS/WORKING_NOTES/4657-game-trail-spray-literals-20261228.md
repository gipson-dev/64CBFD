# Trail spray literals and packet stores - 2026-12-28

[emitStateZeroTrailSpray](../../conker/src/game/generated_100810.c#L723) (func_150D4D58) follows [Note 4348](4348-game-trail-spray-guard-reduction-20261226.md). IDO now emits 198 of 243 words directly after address binding. The remaining 45 guards cover instruction scheduling and temporary registers. All 17 retired guards were removed without adding new offsets. The 264-byte frame and 28 relocation sites remain intact.

The five literals begin at D_800A0A18 (US offset 0x2454D8). Keeping the last coefficient negative preserves the actual pool word BF4B4396. Subtracting a positive literal would change the pool. Make checks the five original words and zero padding before binding. Clearing packet byte 0x60 before 0x63 restores six consecutive stores at +0x1A4 through +0x1B8.

## Verification

- Run python3 -B scripts/verify-game-trail-spray.py to check the compact pool, raw addends and relocation names, guard coverage, fitted code and linked US slot. Both linked trail regression scripts passed 1,536 trail cases per image or native profile.
- The private spray harness compared 264 retail, raw and fitted cases, including 132 through the caller. All 3,960 packets (443,520 bytes) agreed. Native -O0, -O2 and -O3 reproduced the archived 983,136-byte trace and rejected the motion and yaw mutations. Helpers were simulated. No gameplay or hardware test.
- All 11 neighbors were unchanged. Production matched the predicted 1,475 objects and staged ELF. Only symbol ordering changed in the ELF (11 positions out of 20,292). The map, binary and progress CSV stayed identical. Existing duplicate Make recipes and the sqrtf intrinsic warning persist.
- All 5,919 linked functions matched without drift. The 132 assembly entries passed retention checks. Complete 67,108,864-byte US ROM SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a verified.

82,375 guard rows remain across 955 routines (899 Game, 55 Init and one Debugger). The guard-free count remains 4,964.
