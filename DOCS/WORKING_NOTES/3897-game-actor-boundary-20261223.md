# Actor boundary projection

In game_83300.c, func_15055E50 now takes a struct127 pointer and a group ID and returns void. Both direct calls (0x1504FD6C in func_1504CB98 and 0x150591B4 in func_15059140) load the second argument from actor byte 0x1E4 in the delay slot. No aligned address literal was found in the decompressed image.

Actor 58 first clamps X and Z to ?1200 even when lookup is disabled. D_800D18B0 points to eight-byte groups of ten-byte cylinder records. A null entries pointer ends the search. Within the inclusive height range, the high radius bit selects an exclusion. Exclusions project immediately. Ordinary cylinders choose the closest boundary by distance minus radius only if none contains the actor. Projection sets flag 0x2000. The squared distance includes a 0.1f bias, so even a point at the exact center avoids division by zero.

The retail path assumes that an eligible outside point produces a distance below the 1e9 sentinel. For invalid or extreme coordinates where this fails, non-IDO builds initialize the fallback to the clamped position to avoid uninitialized reads. The comparisons below cover finite game-scale coordinates.

## Verification

- Raw IDO emits 192 words, six relocations and an 88-byte frame. Two guards bind the bias to D_8009943C. Eighteen restore the repeated subtraction and floating register choices where IDO reused the difference. The new literal shifts two scale loads in func_1505A770 and one existing guarded load in func_150623F4. Two added guards and one revised expected addend preserve their retail offsets. Total guards rose by 22 to 94,346. The padder rejected both a stale instruction and a stale relocation.
- Through both real call delay slots with prepared registers, retail, raw and padded MIPS agreed across 2,304 cases. Checks covered the 1,024-byte actor fixture, saved registers, stack, empty and absent groups, mode cutoff, height limits, zero distance, overlapping cylinders and reversed order. Native 32-bit builds at -O0 and -O2 reproduced retail X, Z and flags bit for bit and detected changes to bias, mode cutoff and nearest selection. Gameplay was not tested.
- All 1,475 objects, ELF, map, decompressed image and 189,088 protected data bytes stayed identical. Only this slot changed language. All 5,843 converted functions match. Independent US ROM verification matched 67,108,864 bytes with SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a.
- The 541-slot inventory leaves 208 assembly functions totaling 168,852 bytes, with 72 frames for review.
