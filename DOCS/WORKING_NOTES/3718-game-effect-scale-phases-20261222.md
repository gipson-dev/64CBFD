# Effect scale phases - 2026-12-22

func_151D9450 returns 1 without writing the effect when bit zero at offset 0xC1 is set. Otherwise it advances the two phase bytes at offsets 0xAC and 0xAD using signed rates and D_800BE9E4. Each scale is the common base plus its own amplitude times the result of func_151423D8 for the phase minus 64, wrapped to a byte.

The compiler produced all 57 words and four relocations directly. MIPS tests ran 6,144 cases at the call sites in func_151B8BE0 and func_151D93F4 using the linked lookup routine and original table. They checked both axes across all 256 phases, positive and negative rates, four tick values, the freeze flag and an unrelated flag. Native 32-bit tests ran 131,072 calls at two optimization levels and rejected 16 mutations.

The production build preserved all 1,475 object hashes, the ELF, map, guard CSV and 189,088 protected bytes. All 5,661 converted functions matched with zero address drift. Of these, 3,955 have no guard CSV entry. The complete 67,108,864-byte US ROM matched retail SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a. No gameplay or host-port test was run.
