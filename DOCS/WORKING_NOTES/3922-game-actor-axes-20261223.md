# Actor axes in C

Recovered func_15145740 in game_16EE20.c. This closes the assembly handoff in [Note 3854](3854-game-actor-axes-20261223.md). The aligned US image contains no literal pointer to the routine. The Game scan verifies all eleven direct calls and their delay slots, including the assembly caller at 0x151C08FC. Callers use the same o32 layout with different source-level pointer views. Native port integration still needs consistent types across translation units.

## Calculation and matching

Matrix physics on actor 0x96 selects the signed yaw adjustment and adds 1024 to matrix pitch. Otherwise the routine subtracts the optional state adjustment from facing and scales signed tilt by 200. It narrows the angles before converting pitch to degrees. The forward helper takes X, Z, Y pointers in that order. Only a supplied up vector enables the optional third vector, which uses a pitch offset in radians.

Single-precision stack temporaries preserve the retail frame and avoid the extra saved floating register from the earlier attempt. Pitch degrees are at sp + 0x38, horizontal magnitude at +0x30, yaw radians at +0x24 and pitch radians at +0x20. The owner retains its standard compiler profile. IDO emits 140 words and all 13 relocations. The 54 guard rows move the distance load earlier, reproduce a multiply delay and reconcile floating register allocation and scheduling. One insertion and no omissions produce the 141-word slot. The fixed-offset verifier reports 133 differing or missing words before normalization because the later distance load shifts the opening instruction sequence. It reports zero after padding. The project now has 95,536 guard rows.

## Evidence

Run scripts/verify-15145740-axes.py with Unicorn for the linked comparison. Its --object option also tested the compact and padded objects under conker/build/asm-3922-private. Each matched retail output bytes across 660 cases using the actual forward helper and trigonometric routines. The cases cover missing and present ordinary state, matrix physics off and on, signed angle limits and all observed output combinations.

Private 32-bit native tests used the recovered forward helper with x87 sine and cosine. At -O0 and -O2 the maximum absolute deviation was 0.000428 or less against a tolerance of 0.003. Both caught mutations to the matrix pitch adjustment and third-axis offset sign. No visual gameplay test was performed.

All 1,475 production objects, ELF, map, decompressed image and 189,088 protected Game bytes stayed identical. All 5,868 converted functions match. Independent US ROM verification passed for 67,108,864 bytes with SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a. Of the original 541 slots, 183 remain in assembly totaling 142,408 bytes with 46 frames for review.
