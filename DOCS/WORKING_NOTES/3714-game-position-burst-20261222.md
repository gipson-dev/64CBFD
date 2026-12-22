# Position burst - 2026-12-22

func_151036B4 fills a 60-byte burst configuration at the supplied position. It passes local copies of the resource ID and scale to func_15152190 with one variant, zero radius, mode 1 and the caller's priority and context. The position uses a three-float struct for the compiler's block copy. The receiving routine reads those same offsets as a three-float array. The MIPS layout is verified. A shared C type would be preferable for a native port.

All 74 words match directly with 15 relocation bindings and no guard. The MIPS tests ran 3,072 calls from func_15137610, func_15138C80 and func_1513B0F8 at 0x151376B4, 0x15138D5C and 0x1513B15C. The controlled helper checked the packet and arguments. Native 32-bit tests ran 131,072 calls at two optimization levels and rejected 16 mutations.

The production build preserved all 1,475 object hashes, the ELF, map, guard CSV and 189,088 protected bytes. All 5,657 converted functions matched with zero address drift. Of these, 3,951 have no guard CSV entry. The complete 67,108,864-byte US ROM matched retail SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a. No gameplay or host-port test was run.
