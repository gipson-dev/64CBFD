# Scale matrix calling convention and return slot - 2026-12-27

[buildScaleMatrix](../../conker/src/game_D5160.c) (func_150A7CB0) writes a 4x4 scale matrix. The first three diagonal elements preserve the incoming float representations. The fourth is 1.0f and all off-diagonal entries are positive zero. With a leading pointer, o32 passes the scale words in a1 through a3. The IDO definition retains word parameters. Native callers and the definition use float arguments. The packed fields in func_1503E82C use memcpy to preserve their bits on native builds. The shared prototype now agrees with the float callers and game_44C40.c no longer needs a local renaming workaround.

## Compiler and image evidence

The isolated game_D5160 owner uses -O2 without -g3. IDO emits a 19-word leaf with jr ra at +0x44 and a filled delay slot. Two guards exchange the independent stores at +0x40 and +0x48. The return itself no longer needs a guard. The complete 20-word slot includes one alignment word at +0x4C. No instruction was inserted by the guards.

Focused Make rebuilt the scale owner and the two edited callers. The other 1,474 object hashes stayed unchanged. The predicted change to the scale object and the complete linked ELF was solely the symbol size from 80 to 76. The map, progress CSV and binary were identical. Existing unrelated pointer warnings and duplicate recipe warnings remain.

Run [verify-scale-matrix.py](../../scripts/verify-scale-matrix.py) in WSL with Unicorn. Fresh IDO output, the two guards, the linked slot and ten direct call windows were checked. For both raw and fitted MIPS, 512 input combinations passed with canaries, including signed zeros, subnormals, infinities and a quiet NaN. A separate native caller tested the packed conversion and public prototype against the real definition for 512 cases each at -O0, -O2 and -O3 with UBSan. No full gameplay or host-port run.

The historical actor world-matrix helper test used current guards on archived source. Tools 861f770f reads its own before-guards snapshot. A focused replay reproduced the stale +0x48 failure first, then verified 163 helper words against the current image using the source and guard rows from the parent of 1f226f062. The historical source hash matched and its three scale rows matched 682ab2db6. The complete historical ledger hash differed from the original private fixture, so this was not a full historical suite run.

The 132-entry assembly audit passed. All 5,919 linked C functions match with zero drift. The independent 67,108,864-byte US ROM check passed with SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a.

## Scheduling follow-up

[Note 4618](4618-game-scheduling-screen-20261227.md) identified 40 candidates for a profile check. Removing -g3 alone gave no complete new match. The sequence catch-up routine func_1501E2F8 improved from 17 to 13 differences privately. The 144 loop variants did not close the prologue. Keep its 57-function owner on the existing profile. The remaining five Debugger register guards also stayed unchanged.

The ledger now has 83,469 guard rows across 981 functions. Game remains at 4,321 of 5,246 without word guards and the overall count stays at 4,938 of 5,919.
