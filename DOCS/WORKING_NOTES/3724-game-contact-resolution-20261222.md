# Contact resolution - 2026-12-22

func_1505D408 records contact before comparing the actors' priorities. The contact bit therefore survives an early return. For a permitted response it scales the penetration by 0.4 or 0.8 and moves only the source. The branch at 0x1505D444 skips the replacement of a squared distance below 1 with 1.2. Its destination still tests both horizontal components. Even a purely vertical separation greater than one gets a positive X component.

All 114 instructions and 12 relocations match directly from C. The MIPS harness entered through the calls at 0x1505D6D8 and 0x1505D9C0 in func_1505D5D0 and func_1505D6F0. It checked both complete actor records and the eight bytes at D_800CC268 across 15,360 cases, including slot 31 and all priority pairs. Of these, 8,400 took the response path. Native 32-bit tests exercised 65,536 inputs at each of -O0 and -O2 and rejected eight mutations at both settings. The preceding part-overlap test was rerun with the updated owner.

The production build preserved all 1,475 object hashes, the ELF, map, guard CSV and 189,088 protected bytes. All 5,668 converted functions matched with zero address drift. Of these, 3,962 have no guard CSV entry. The complete 67,108,864-byte US ROM matched retail SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a. No gameplay or host-port test was run.
