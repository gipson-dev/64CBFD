# Channel definition and part mask - 2026-12-22

## Game slice AB760

The only direct call to func_1507E3C0 is at 0x1502EFF0 in func_1502EEF4. Types 0x0F, 0x46 and 0x4C update the mask at offset 0x94. The two input bytes each select one bit to clear after setting bits 1 through 6. Value 15 selects the first bit in its group, 0 and 11 select the second and the remaining values select the third. The loop and stack array preserve retail's intermediate values. A stack word keeps the array at SP + 0x14.

The calls to func_1507E5C8 come from func_1507E500 and func_1507E7E4. Missing channel definitions skip the operation. The animation callback runs before the actor's current selection is compared to the definition. When that selection changes, a zero amount takes the default and a nonzero amount supplies the low byte. The two selection bytes are biased by ten. Each of the final two bytes independently falls back to the actor archive when its definition byte is zero. The extracted image scan found no absolute pointers to either routine.

## Verification against 6ee76497

Both routines match directly without guards. The mask writer emits 80 words with no relocations. The definition helper emits 60 words with six relocations. MIPS tests checked all 812 actor bytes in 10,240 mask cases and 192 definition cases, including mutations by the animation callback. Native tests covered all combinations of two input bytes at two optimization levels, passing 262,144 direct calls and rejecting 16 mutations.

Make preserved all 1,475 production object hashes, the map, ELF, guard CSV and 189,088 protected bytes. Only two language classifications changed in aggregate and Game progress. The prior channel, angle, owner, cleanup, bone, effect and actor regressions passed. The linked recount reached 5,601/5,601 exact with zero address drift. Independent US ROM verification reproduced 67,108,864 bytes with SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a. No host build or gameplay claim.

## Remaining assembly

func_1507E2B0 is the last assembly routine in this owner. The private 68-word candidate still differs in the immediate used for the paired states and its scheduling relative to the timer comparison. The original uses A2 for the gate and A1 for the stores. No credit was taken.
