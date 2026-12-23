# Actor respawn - 2026-12-23

func_1507D1D8 preserves actor and player fields across a respawn. The two direct calls are at 0x1507D5B0 in func_1507D4F8 and 0x1509998C in func_15097A8C. Both callers pass the actor in a0 and ignore the result. No aligned address literal was found in the decompressed image.

The routine captures the signed setup mode and saves values at state offsets 0x1AA, 0x1AF and 0x1B0 and actor offset 0x328. It reads the state pointer again after setup. The local state view extends the 0x1AC-byte struct126 prefix. The spawn record stride is 48 bytes. Its identity byte at +4 is consumed by func_15082A44.

In scene 0x2B, status values 17 through 32 allow a fresh selection. The value written to status field zero selects identity 0x9C below 29 or 0x9D otherwise. Local slots include the last index in D_80082FA0. The code restores the saved mode even if the multiplayer flag changes during setup, then reads the flag again for immunity and the scene 0x33 command.

## Verification

IDO emitted all 200 words and 42 relocations directly from C in the original 72-byte frame. The padded object matched all 16 routines. The guard ledger remained at 93,932 rows with none for this function.

Each of retail, resolved raw C and padded MIPS passed 1,536 cases through the two call sequences. Instrumented helpers exercised pointer replacement, selection thresholds, signed bytes, both view paths and changes to the multiplayer flag. The checks compared complete actor, state and spawn record buffers. Native 32-bit tests passed 2,048 cases each at -O0 and -O2 and rejected both threshold mutations. These checks do not verify gameplay or rendering.

All 1,475 production object hashes, the ELF, map, decompressed binary and 189,088 protected bytes stayed identical. Only this routine changed language in the progress data. All 5,822 converted functions match with zero drift. Independent US ROM verification matched 67,108,864 bytes with SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a.

All 541 original slots are accounted for. The 229 remaining assembly functions occupy 192,280 bytes with 90 frames for further review.
