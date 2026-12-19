# Note 3384 - Script command dispatcher

## Recovery

Replaced the zero-return placeholder in `conker/src/game/generated_CB3D0.c`. The type 14 callback pointer at 0x8008850C (ROM 0x22CFCC) selects the dispatcher. Table 0x8009F304 maps 27 commands. Command 24 looks up an actor by low byte. Commands 25 and 26 update paired float arrays from 16.16 arguments.

Commands 10 and 11 call void helpers. IDO preserves the observed residual v0 through a bare return. Native C returns zero on these paths. No meaningful status is established for either helper.

## Verification

IDO emitted 260 words. The 73 checked rows bind the immutable switch, reorder independent instructions in the two fixed-point blocks, insert one delay nop per block and adjust branch distances. The neighboring query table moved by 0x6C in compact rodata. Its low relocation guard now expects that addend and binds the same retail table. Both tables and the complete query slot remain byte-exact.

ROM [0xCB474, 0xCB88C) matches all 262 words. Isolated and production Make matched predicted ELF `bce083b8bef63c42928da7f707bdae641c474444e12317db8c337f45a7b11079`. Two symbol entries exchanged order. The audit preserved 5,925 other functions, 1,454 other objects and 189,088 protected bytes.

Tools commit `b5e2a615` verifies dispatch and both tables. All 404 cases passed on raw and final MIPS and native 32-bit -O0 and -O2 builds with the void convention above. Every instruction was reached in each MIPS version. The neighboring query passed 2,264 reference cases. Helpers were modeled. Gameplay and hardware remain untested.

Total 5,338 / 5,515 (96.79%). Game 4,665 / 4,842 (96.34%). All 177 remaining differences are in Game.
