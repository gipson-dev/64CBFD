# Level light record dispatch

Recovered func_15009334 in game_36680.c. The only direct Game call is at 0x15009304 in func_150092DC. The loop passes an unsigned index and ignores the result. D_800D3098 holds the base pointer for 0x34-byte records. The upper six bits at +0x15 select the operation.

| Kind | Action |
| --- | --- |
| 9 | Create a light from signed XYZ and packed color, mode and flags. Run the low-half callback only for a non-null light and nonzero selector. |
| 10 | Pass RGB to func_1515D4D4 and reread the record action before optional dispatch. |
| 16 | Publish both color triples and the high bytes of the parameter and color words. |
| 15 and 24 | Allocate an eight-byte link and prepend it to D_800DCD80 or D_800DCD84 respectively. |
| Other | Leave the record and lists alone. |

Kinds 9, 10 and 16 set bit 2 at +0x16. The sole direct call to func_1515D5AC at 0x1500949C uses its returned pointer. The wrapper now forwards the return value from func_1515D5F8 and still consumes a byte for argument ten. Its 76 bytes are unchanged.

## Match and evidence

IDO emitted 168 words with a 120-byte frame and 28 relocations. All 16 compiler table entries correspond to the retail targets after accounting for one extra retail instruction. Two guards bind jtbl_80095B78_game. Eight adjust epilogue displacements. Two reschedule the list-head store and branch and restore the duplicated return-address load in the delay slot. The resulting 169 words match. This adds 12 guards for a total of 94,673.

Private WSL checks under conker/build/asm-3907-private compared 768 raw MIPS executions using the compiler table against retail. A native harness checked 768 cases using the same three variants per selector byte. Fixtures covered null results, zero callbacks and changes to the record base during external calls. The wrapper ran through to a simulated light constructor. These are isolated tests, not gameplay observations.

The production build preserved all 1,475 objects, the linker map, ELF and 189,088 Game data bytes. The recount found 5,852 exact converted functions. The independent US ROM check reproduced 67,108,864 bytes with SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a. Of 541 original slots, 199 remain in assembly totaling 159,740 bytes with 62 frames for review.
