# Actor effect packet - 2026-12-22

func_151D469C creates an effect with a 32-byte payload at offset 0x28. It copies the actor pointer, actor byte 0x3B and selector. The parameter is -1 except for selector 6, which uses 0x82. When the pointer at actor offset 0x1D4 is present and the low nibble of byte 0x74 differs from 15, D_8008FC70 selects a position callback. Bit 0 marks the resulting vector as valid. Otherwise the vector and packet padding retain their stack contents, as in retail.

The seventh argument of func_15149130 is declared as a pointer in this codebase. Its implementation adds 0x28 to that argument for the allocation size. Passing sizeof(packet) in that slot reserves 0x48 bytes. The copy runs only on successful allocation.

| Caller | Game JAL site | Selector | Lifetime |
| --- | --- | ---: | ---: |
| func_15065A5C | 15067470 | 5 | 120 |
| func_15071544 | 15071574 | 4 | 120 |
| func_1507158C | 150715BC | 2 | 120 |
| func_150715D4 | 15071604 | 3 | 120 |
| func_151D4D58 | 151D4D78 and 151D4D94 | 0 and 1 | 80 |

All 62 instructions and four relocation bindings match directly. The padded object is identical. The MIPS harness exercised 140 cases using the six linked argument setup sequences and a direct selector 6 test. It checked callback targets, argument registers, stack words, copy boundaries, allocation failure and untouched bytes with controlled callback, allocation and memcpy endpoints. Native 32-bit tests passed 65,536 cases at each of -O0 and -O2 and rejected eight mutations at both settings.

The production build preserved all 1,475 object hashes, the ELF, map, guard CSV and 189,088 protected bytes. All 5,679 converted functions matched with zero address drift. Of these, 3,973 have no guard CSV entry. The complete 67,108,864-byte US ROM matched retail SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a. No gameplay or host-port test was run.
