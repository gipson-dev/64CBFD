# Random state update - 2026-12-22

func_151EF610 advances D_80091970 and returns the new state. Unsigned arithmetic preserves the wrapped 32-bit product before the logical shift by two. Equivalently, the result is (4x^2 + 5x + 1) modulo 2^30. It fits the signed return type declared by the C callers.

The retail Game scan found 60 direct JALs across 22 functions, including the remaining assembly callers func_150538CC and func_150D8B88. Each call site was entered at its actual JAL with controlled registers for its delay instruction. The test returned to PC + 8 and checked the result, the state word and adjacent sentinels. These are call-site checks and do not execute entire callers.

The default IDO profile reused a global address. The object-specific -Wo,-no_const_in_reg,-nordstore flags recover the two HI16/LO16 pairs and the product register. Three guards rename the seed register, two put the store in the return delay slot, and one moves the compiler's trailing zero outside the 44-byte symbol. This preserves the entire 48-byte slot and the original relocation and symbol layout.

Raw and guarded MIPS each passed 8,192 cases. SDK32 at -O0 and -O2 with undefined behavior traps passed 1,048,576 cases each against the polynomial, including chained updates. Both profiles rejected mutations to the factor, shift and state write.

The frozen 541-slot inventory has 333 assembly entries covering 261,248 bytes with 195 frame candidates. Scoped Make ignored Makefile and CSV timestamps. The changed source forced the affected object to rebuild. The production build preserved all 1,475 object hashes, the ELF, map and 189,088 protected bytes. All 5,718 converted functions matched with zero address drift. Of these, 4,003 have no guard CSV entry. The complete 67,108,864-byte US ROM matched retail SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a. No gameplay or host-port test was run.
