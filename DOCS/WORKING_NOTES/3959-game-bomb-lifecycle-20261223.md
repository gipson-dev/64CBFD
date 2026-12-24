# Bomb lifecycle conversion - 2026-12-23

Replaced the final GLOBAL_ASM in game_EF410.c with func_150C3230. The 836-byte routine restores the previous position after release, updates motion, selects animation from the holder type and advances the fuse. The state 5 path clears the holder index but retains the pointer for cleanup. The event payload at sp+0x3C carries the one-based owner's pointer, three coordinates and the post-release holder index. D_800CC028[i] resolves to the halfword at D_800CC2D0[i-1]+0x84 for nonzero i, with stride 0x32C.

[Note 3958](3958-game-actor-dispatch-20261223.md) records the actor dispatch tests. This conversion retains the pointer at 0x800860AC. The test enters through the interaction dispatch block with state 38. The nine service calls are hooked. These tests establish callback behavior under controlled inputs and do not verify live gameplay.

Run `python3 -B scripts/verify-150c3230-bomb.py` in the project WSL environment with IDO and Unicorn. The verifier binds all 25 raw relocations before comparing the 209 words. All 400 cases agreed across retail, raw C and linked builds. Five instruction mutations failed. The private 32-bit native harness checked 100 cases at each of -O0, -O2 and -O3 and rejected changes to the timeout comparison, health clamp and event ID.

IDO reproduces the 96-byte frame and 206 words directly. Three expected-word guards at +0x13C, +0x148 and +0x14C schedule the default animation in a branch delay slot and mask the argument in the next delay slot. The default path then skips the shared mask. This is a guarded match. There are 95,766 guard rows and 4,106 converted functions without rows.

The private padded object and 80-byte literal pool passed. Targeted production Make rebuilt the owner. All 1,475 objects, ELF, map, binaries and 189,088 protected data bytes remain identical. Only the bomb language changed in progress. The recount found 5,894 of 5,894 exact, 157 assembly slots (116,976 bytes) and 22 frames for review. Independent US ROM verification reproduced 67,108,864 bytes at SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a. No sibling port change.
