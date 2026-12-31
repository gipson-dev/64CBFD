# Aim camera stick scheduling - 2026-12-31

[updateAimCamera](../../conker/src/game_14FF90.c#L1584)
(func_15126378) reads the signed Y stick byte before X. The sign tests,
quadratic sensitivity, clamps and yaw and pitch updates are unchanged.
This scheduling change does not adjust dead zones or drift handling.

Compared with e1afbd7ac, 884 of 1,130 words now match after symbol
binding, up from 868. The ledger shrank from 277 to 261 rows. Of those,
250 change instruction words and 11 only change relocation records.
The 208-byte frame, 62 raw relocations, 43 neighboring functions and
data sections were preserved. [Note 3609](3609-game-aim-camera-match-20261221.md)
covers the original recovery.

Tools commit 26bf29b3 independently follows each stick axis through
the reordered loads and register assignments. Run
`python3 -B -m unittest -v tools.tests.test_game_aim_camera_15126378`
in WSL with the built US image. The test checks the actual ledger,
literal pool, caller, raw and fitted code. All 16,384 MIPS comparisons
passed, exercising every direct call site. Native replay matched the
first 1,024 cases at -O0, -O2 and -O3. No live controller test was run.

All 1,475 object hashes, ELF, map, binary and progress CSV were
preserved. The complete US ROM matches SHA-1
4cbadd3c4e0729dec46af64ad018050eada4f47a.
