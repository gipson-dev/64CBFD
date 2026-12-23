# Two-resource burst - 2026-12-22

func_1513A5E0 builds a 60-byte Configuration161520 on the stack and passes the two resource and scale tables to func_15152190. It copies the three input coordinates, sets count and range to 7, pitch to -50 with range 27, both speeds to 4, and lifetime to 25 with range 40. The channel byte and context word pass through unchanged.

The original placeholder declared an integer input and result. The position is a pointer, the submission helper returns void and none of the five callers use a result. The C wrapper func_1513A594 still receives a 32-bit guest address and casts it at the call. The other callers are func_15138E98, func_15139D74, func_1513A6E0 and func_1513ABB8.

IDO emits the 104-byte frame and all 64 instructions with 13 relocation bindings. Repeating 0.0201f for scale and range produced the shared floating-point load. The four literal bytes at compact .rodata + 0x260 were checked against D_800A4960 in the retail image. Two guards preserve the original HI16 and LO16 symbol pair and remove the section addend. Raw and padded code resolve to the same bytes. The object retains the actor point effects translation unit for func_15138BC0.

The guest test ran 5,120 cases through the five retail JALs with controlled inputs. It checked every packet byte, all arguments, unchanged position storage and stack restoration. SDK32 passed 65,536 cases at each of -O0 and -O2 with undefined behavior traps and detected changes to scale, pitch and resource count. These tests intercepted submission and did not execute the full surrounding routines or render the effect.

The frozen 541-slot inventory has 326 assembly entries covering 255,640 bytes with 191 frame candidates. Scoped Make ignored Makefile and CSV timestamps. The changed source forced the affected object to rebuild. The production build preserved all 1,475 object hashes, the ELF, map and 189,088 protected bytes. All 5,725 converted functions matched with zero address drift. Of these, 4,005 have no guard CSV entry. The complete 67,108,864-byte US ROM matched retail SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a. No gameplay or host-port test was run.
