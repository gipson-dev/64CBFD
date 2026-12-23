# Trace impact - 2026-12-23

func_15081E78 consumes the RayTrace from Note 3882 and returns 0 on a miss, 1 on a world hit and 2 on an actor hit. The five JAL sites are in func_150538CC, func_150636F0 and func_150FF840. No aligned address literal was found. The first two callers inspect the result. The unused return declaration in generated_12C1E0.c was corrected from void to s32. Its object stayed identical.

World hits dispatch through a 17-entry table. Actor hits test immunity and stun before applying weapon and joint reactions. A dead target can still receive effects. The priority-10 reaction uses the byte at player state offset 0x1AD and the distance threshold for types 159 and 160. For host compilers an explicit range check preserves IDO's unsigned conversion result on negative damage angles.

## Verification

IDO generated 466 words, 36 relocations and the original 944-byte frame. The 62 guards on this routine insert a float load delay, remove the duplicate store from a branch-likely delay slot, adjust branches and preserve register allocation, scheduling and retail symbol bindings. The compiler now emits an extra 68 bytes of jump table data ahead of the previous constants. Six guards preserve data references in func_150825C0, func_150829D8 and func_15083384. The previous 412 meaningful data bytes remain identical. All 17 new table targets and 99 neighboring targets match after accounting for the respective instruction shifts. The ledger contains 94,124 rows. All 136 stale-input checks rejected altered words and relocations.

Retail, relocated raw and padded MIPS each passed 2,400 cases covering all five call sites with controlled inputs and 18 instrumented helpers. The raw run used the compiler's own jump targets. The checks included return codes, helper order, argument values, state, actor and trace buffers, and signed angle boundaries. Native 32-bit tests passed 4,864 cases each at -O0 and -O2 and rejected deliberate health threshold and damage changes. Live gameplay and visible effects remain untested.

All 1,475 production object hashes, the ELF, map, decompressed binary and 189,088 protected bytes stayed identical. Only this routine changed language in the progress data. All 5,827 converted functions match with zero drift. Independent US ROM verification matched 67,108,864 bytes with SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a.

All 541 original slots are accounted for. The 224 remaining assembly functions occupy 185,908 bytes with 85 frames for further review.
