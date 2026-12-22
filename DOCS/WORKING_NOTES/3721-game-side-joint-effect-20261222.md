# Side-dependent joint effect - 2026-12-22

func_151C6D70 uses the side byte to select both endpoints and converts the matrix offset in D_800AAB00 to a joint index. It samples the two scale components in reverse array order, consumes both integer draws and uses the first to select a value from 6 through 9. Separating the multiplication by 270 from the final addition recovers the compiler stack layout. The signed halfword argument is forwarded to func_15102B38.

All 76 words and 22 relocations match without guards. The MIPS harness ran 4,096 calls at 0x151C67F0 and 0x151C6B98 from func_151C62D0 and func_151C6A28. It checked both sides, signed arguments, all five random draws and the 14 arguments at the receiver using controlled random and submission routines. The 32-bit native harness ran 131,072 cases at two optimization levels and rejected 16 mutations. The neighboring point transform also passed six linked cases on the new object.

The production build preserved all 1,475 object hashes, the ELF, map, guard CSV and 189,088 protected bytes. All 5,665 converted functions matched with zero address drift. Of these, 3,959 have no guard CSV entry. The complete 67,108,864-byte US ROM matched retail SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a. No gameplay or host-port test was run.
