# Burst scale guard reduction - 2026-12-22

The scale calculations in func_150FF840 now use the retail symbols D_800A2170, D_800A2174 and D_800A2178 directly. They hold 3400.0f, 0.001f and 0.1f. This removes six relocation guards from the fourteen recorded in Note 3250. The four remaining local constants and four in func_150FFD84 move twelve bytes earlier in the compiler pool. Their eight low-half input checks follow that shift. The retail addresses and constant bytes are unchanged.

The raw object resolves to the original burst code with the compact constant pool based at 0x800A217C. The padded object matches in full. The updated tools test at 38c29c45 checks all fourteen relocation sites in the object and the eight expected guarded sites in the CSV. All six burst and directional burst tests passed.

The MIPS harness ran 2,304 cases using all three caller sites with controlled helper results. It checked scale values, matrix and state gates, and ordered effect calls. The 32-bit native harness ran 65,536 cases at each of -O0 and -O2 and rejected six mutations at each. The descriptor fallback regression passed again.

After checking that other owners kept identical CSV rows, scoped Make rebuilt the affected object with -o retail_word_patches.us.csv. All 1,475 object hashes, the ELF, map, progress files and 189,088 protected bytes stayed fixed. The 67,108,864-byte US ROM matched retail SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a. The ledger now contains 92,907 guards across 1,706 functions. This step earns no additional conversion credit. No gameplay or host-port test was run.
