# Scene lift and activation - 2026-12-22

[generated_142560.c](../../conker/src/game/generated_142560.c) now compiles the 127-word update func_151177C0 and the 26-word handler func_15117D3C directly from C. The update has a 48-byte frame and six relocations. The handler is a leaf without a frame. Neither uses word patches.

## Callback contracts

[Scene action 72](../../conker/asm/data/22D710.rodata.s) supplies the update at 0x80088FF0 and handler at 0x80088FF4. Action 1 shares the handler at 0x80088CA0. The [dispatchers](../../conker/src/game/generated_13D350.c) call the update at record+0x38 and the handler at record+0x78. The second argument to the handler is an actor. Its owner at +0x31C is consulted only if the parameter's low half is nonzero.

The handler consumes two arguments. IDO emitted an extra store of a2 when given the unused third parameter. The IDO declaration retains the two consumed arguments and native builds use the dispatcher's three-pointer prototype. Mode 2 lowers the record. At the lower limit, scene 52 invokes func_15104A80. Mode 3 holds the record until release conditions are met. Mode 1 returns it to the stored height. The saved low half must be sign-extended before comparing heights.

## Checks

The private and production checks passed 1,584 handler and 8,400 update cases through the real MIPS dispatchers. These include disabled owner reads with an unmapped pointer, negative heights, signed wrap, state flags and map-specific travel. Another five MIPS cases exercised the map callback with no command and selectors 0xF6 through 0xF9. Packet contents were checked at queue submission. Queue consumption and visual gameplay remain untested. Native runs at -O0 and -O2 passed 31,712 calls and rejected 16 mutations.

All 1,475 production objects, linked ELF, map, guard table and 189,088 protected bytes stayed identical. The prior scene tracking suites also passed. The linked recount found 5,546 exact C functions including 4,873 Game, with zero drift or differences. [Independent US ROM verification](../../scripts/verify-us-rom.py) matched 67,108,864 bytes with SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a.

## Next callback

Five assembly entries remain in this file. Action 63 points to the 58-word func_1511F3E8 at 0x80088F84. Check the two packed durations, initial timer and tick boundaries through func_15113E54.
