# Camera mask - 2026-12-22

func_150ED578 selects the player index at actor offset 0x127 when D_800BE616 is nonzero and 0x124 otherwise. It checks the actor state, input bit 0x10, player state byte 0x197 and camera pointer. When all checks pass, it sets the bit selected by camera byte 0x23D in the actor mask at 0x2FC. Higher bits truncate on the byte store. The caller func_1504ADD0 invokes it for actor IDs 0x28 and 0x77.

All 48 instructions and six relocations match without guards. The MIPS harness exercised the call and delay slot at 0x1504AEB0 across 10,368 cases. It checked the complete actor record, including preservation of existing mask bits, and covered 432 cases passing the gates. The 32-bit native harness ran 65,536 inputs at each of -O0 and -O2 and rejected eight mutations at both settings.

The production build preserved all 1,475 object hashes, the ELF, map, guard CSV and 189,088 protected bytes. All 5,675 converted functions matched with zero address drift. Of these, 3,969 have no guard CSV entry. The complete 67,108,864-byte US ROM matched retail SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a. No gameplay or host-port test was run.
