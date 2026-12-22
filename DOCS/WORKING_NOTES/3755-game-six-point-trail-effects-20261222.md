# Six-point trail effects - 2026-12-22

func_150F9950, func_150FED30 and func_150FF084 call func_150FF474 at 0x150F99FC, 0x150FEFB4 and 0x150FF26C respectively. They pass the origin, six transformed points, slot and context. The effect shares a lifetime of three to six across the points. Each submission draws two dimensions, opacity and variant independently. Allocation failure does not terminate the loop.

The full 88-byte request matches the copy in func_1513D2F0. Keeping the variant in its own byte local recovers the 224-byte frame. IDO emits all 144 words with 14 relocations. Six CSV rows bind the first three compact float constants to D_800A2124 through D_800A212C. No instruction scheduling edits or insertions are needed.

The eight remaining compact floats at offsets 12 through 40 match D_800A217C through D_800A2198. Using the existing RETAIL_RODATA_SYMBOL setting with base D_800A2170 removes all 16 remaining guards on func_150FF840 and func_150FFD84. The net change is ten fewer rows, leaving 92,897 across 1,705 functions. Tests in tools commit 39b7bd4b check the constant bindings, offsets and full linked slots.

All three original caller setups ran with the linked allocator wrapper and controlled random draws, allocation, copy and initialization endpoints. The 768 MIPS cases made 4,608 submissions across every six-allocation outcome mask. The native harness passed 65,536 cases at both -O0 and -O2 and rejected eight mutations at each setting. The transform, fallback, trail dispatch and burst regressions passed, as did all seven burst unit tests.

Scoped Make excluded shared Makefile and ledger timestamps after checking the affected owner. Only generated_12C1E0 changed among 1,475 objects. Both object and ELF matched the independent prediction. The map and 189,088 protected bytes stayed fixed. Of 20,299 unchanged symbol records, 19 changed order. All bytes outside the symbol and string tables matched. All 5,696 converted functions matched with zero address drift. Of these, 3,991 have no guard CSV entry. The complete 67,108,864-byte US ROM matched retail SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a. No gameplay or host-port test was run.
