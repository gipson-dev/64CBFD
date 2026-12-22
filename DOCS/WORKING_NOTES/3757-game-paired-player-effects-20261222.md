# Paired player effects - 2026-12-22

The two files now contain only C definitions. IDO reproduced all 583 words with 78 relocation bindings and no new guards.

| Function | Caller(s) | Words | Frame bytes | Relocations |
| --- | --- | ---: | ---: | ---: |
| func_150FE320 | func_15070830 | 95 | 184 | 8 |
| func_150FE49C | func_15070860, func_150FE320 | 90 | 72 | 11 |
| func_150FE604 | func_150FE49C | 100 | 104 | 16 |
| func_150FDDA0 | func_150707C8 | 102 | 192 | 12 |
| func_150FDF38 | func_150707F8, func_150FDDA0 | 96 | 80 | 13 |
| func_150FE0B8 | func_150FDF38 | 100 | 104 | 18 |

In generated_12B7D0.c the fallback raises both endpoints by 70 and the midpoint uses 35. In generated_12B250.c the fallback adds 56 and D_800BE9F0 selects the midpoint and main effect variants. Both launchers return the main allocation result. A missing matrix or state nibble 15 suppresses the burst. The camera and control flag can exclude one player. Explicit temporaries preserve random draw order.

The 4,096 linked MIPS cases exercised the four external calls and the internal chains with controlled transforms, draws and submissions. The checks covered missing actors, masks, arguments, timed requests and allocation failure. Native endpoint and burst tests passed 65,536 cases per file at each of -O0 and -O2, including omitted and aliased outputs. All 12 mutation runs failed as expected.

The original 541-slot inventory now has 348 assembly entries covering 273,104 bytes, including 209 frame candidates. Scoped Make excluded the unchanged Makefile and shared CSV timestamps. The production build preserved all 1,475 object hashes, the ELF, map, guard CSV and 189,088 protected bytes. All 5,703 converted functions matched with zero address drift. Of these, 3,998 have no guard CSV entry. The complete 67,108,864-byte US ROM matched retail SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a. No gameplay or host-port test was run.
