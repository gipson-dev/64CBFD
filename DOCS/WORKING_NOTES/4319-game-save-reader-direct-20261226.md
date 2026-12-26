# Save block reader directly from C

[Note 1882](1882-save-checksum-load-match-20261030.md) recovered `func_1500727C` (`loadAndValidateSaveBlock`). The reader now uses the same single-line seed update and checksum loop as [the writer](4318-game-save-checksum-direct-20261226.md). Comparing the stored checksum first gives IDO the retail equality branch operand order. All 57 words match after linking, removing ten guards.

The other 17 raw functions stayed fixed. The fitted object addresses D_800BE2F0 plus four instead of D_800BE2F4 at the HI16 and LO16 sites +0x48 and +0x4C. Only text byte +0x4F changed. The symbol and string tables dropped the unused undefined reference to D_800BE2F4. Production matched the independent padder output. The other 1,474 object hashes, ELF, map, binary and progress CSV stayed fixed.

Run `python3 -B scripts/verify-game-save-reader.py` in WSL. The guest oracle ran 1,698 cases across assembly, raw and fitted code. It reached all 57 reader, 45 transfer and 69 defaults words. Checks included 210 access cuts, 36 cases at three alternate link layouts and 74 caller windows at 0x1501C6B4. Native SDK32 passed 524,288 cases per optimization profile (-O0, -O2, -O3) with UBSan and rejected 13 negative controls. The native harness models the helpers. The caller check covers four words. No hardware, live gameplay or real saves were exercised.

Existing duplicate Make recipe warnings remain. All 5,919 linked C functions match without drift and 132 assembly slots remain. Independent verification matched the complete 67,108,864-byte US ROM with SHA-1 `4cbadd3c4e0729dec46af64ad018050eada4f47a`.

91,474 guard rows remain across 1,214 functions, including 1,153 Game, 59 Init and two Debugger routines.
