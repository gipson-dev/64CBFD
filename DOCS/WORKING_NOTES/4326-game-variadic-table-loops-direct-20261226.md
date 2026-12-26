# Direct variadic resource table loops

[Note 999](999-game-variadic-table-address-resolver-recovery-and-connected-init-caller-20261005.md) and [Note 998](998-game-variadic-table-range-wrapper-recovery-and-guarded-loop-stores-20261005.md) describe the address resolver and range wrapper. Both now compile directly under their existing IDO profile.

| Function | Native name | Words | Relocations | Removed guards |
| --- | --- | ---: | ---: | --- |
| func_1502B020 | resolveResourceTableAddress | 60 | 3 | 0x94, 0x9C |
| func_1502B110 | loadResourceTableRangeByPath | 69 | 4 | 0xAC, 0xB4 |

Each loop masks the descriptor in its body and decrements depth in the for-loop update. These operations affect distinct locals. IDO schedules the depth store before the branch and the masked descriptor store in its delay slot. Both frames remain 0x48 bytes. The resolver consumes all components. The range wrapper reserves the last component for the range loader and still reads one component at depth zero. No call signature or variadic argument position changed.

Run python3 -B scripts/verify-game-variadic-table-loops.py under WSL after linking. The verifier checks unpadded output and relocations, requires directly bound retail words before execution, and exercises the installed C through the existing guest and native harnesses. The historical guarded examples stay in the tools tests as controls.

Guest boundary cases covered all 60 and 69 words in 4,080 and 8,316 cases respectively. Connected checks included 84 lookup/cache cases, 400 hit/miss cases, 200 range cases and 24 Init sound caller cases reaching 42 of 43 caller words. No hardware or live gameplay run.

The independent padder and assembler produced the same fitted object. Both targets and the other 13 functions retained their production slots. Focused Make preserved all 1,475 object hashes, ELF, map, binary and progress CSV. Existing duplicate recipe warnings remain. All 5,919 linked C functions match without drift. The assembly audit passed for 132 slots. The complete 67,108,864-byte US ROM matched SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a.

91,448 guard rows remain across 1,209 functions, including 1,148 Game, 59 Init and two Debugger routines.
