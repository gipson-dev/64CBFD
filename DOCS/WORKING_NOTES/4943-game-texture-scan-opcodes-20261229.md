# Game texture scan opcodes

[findTextureTileRun](../../conker/src/game/generated_1C2C60.c#L113) uses signed bytes for G_SETTIMG and G_ENDDL. The scan reads the opcode at the current index and reloads it after each increment. Keeping the end-list constant in the loop test and the signed local for the exit test avoids a second constant load in the selected IDO profile.

The scanner now emits 69 of 71 words directly. Words 15, 23 and 27 no longer need guards. Only the end-list equality operands at words 17 and 25 are reversed. The eight-byte frame, both D_800B0E58 bindings and the -Wo,-nordstore profile from [Note 4710](4710-game-texture-tile-scan-scheduling-20261228.md) are unchanged.

## Verification

Run `python3 -B scripts/verify-texture-tile-scan.py` after building US. The verifier checks the complete raw digest, two operand swaps and linked slot. Separate negative trials rejected 2,272 single-bit changes and removal of either binding. All 78 instruction contexts converged in 78 transfers. Guest tests passed 636 cases per body, 145 fault prefixes, 144 cases per body across two original caller windows and 108 rebase cases per body. Native SDK32 passed 12,288 cases per profile and rejected all eight controls. No hardware or gameplay run was performed.

The default, scanner and actor preset profiles preserved all 68 neighboring functions and all relocation tables. The owner manifest updates only the default text and scanner digests. The private and production ELFs, 1,475 object hashes, map, binary and progress CSV stayed identical. The 67,108,864-byte US ROM matches SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a.

All 5,919 converted functions remain byte-exact. The 846 guarded functions account for 75,692 rows including 72,841 modifications and 2,851 checks.
