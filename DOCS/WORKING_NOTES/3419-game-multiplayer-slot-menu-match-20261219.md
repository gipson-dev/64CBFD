# Note 3419 - Multiplayer slot menu

## Behavior and reachability

The only aligned direct reference is the JAL at ROM 0x20C5B4 (VA 0x151DF104) in the retail func_151DE8F0 dispatcher. The callee takes no arguments and its caller ignores the return registers. The caller itself remains a placeholder in C.

The menu fades toward full opacity or hands off a pending page at zero. Each nonnegative player slot can adjust the extra slot count. The selected mode supplies the limit for one to four players. The total is at least two. New extra slots use -2 with cleared attributes, and unused slots use -1. At full opacity the confirm path chooses func_151E2834 or func_151E4314. Back queues page 4. The routine draws human and extra slots with different spacing.

## Byte comparison

IDO emitted all 332 words of ROM 0x20E6C4 through 0x20EBF3 with a 64-byte frame and no guards. The intermediate limit row and byte-address calculation preserve retail operand order. Keep the final slot clearing loop on one line. Splitting the store onto the following line changes the order of four unrolled stores under the current compiler flags.

Tools commit `a87bf155` checks 640 MIPS cases with controlled helper calls covering fades, player counts, input masks, callbacks, sound and draw order. The same cases passed in freestanding 32-bit GCC at -O0 and -O2. All 33 linked regression tests passed. Live gameplay and hardware remain untested.

The predicted, isolated Make and production ELF SHA-256 is `f21410f6af41e53022bfc3addc51641f3e11b5eb380084eadd4e5ddcc3703576`. The prediction accounts for the swap of D_800AB860 and D_8009D230. Checks preserved 5,925 other named functions and 189,088 protected bytes.

Total 5,371 / 5,513 (97.42%). Game 4,698 / 4,840 (97.07%). All 142 remaining differences are in Game with zero address drift.
