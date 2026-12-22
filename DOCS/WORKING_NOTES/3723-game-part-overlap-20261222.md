# Part overlap - 2026-12-22

func_1505D5D0 rotates the part offset through func_1505D34C, scales the vertical separation by the average of the two radius-to-height ratios and passes the displacement to func_1505D408 only when the squared distance is strictly below the squared combined radius. The typed resolver prototype prevents implicit double promotion. Keeping the combined radius separate from the input radius recovers all 72 instructions and both call relocations without guards.

The MIPS harness exercised both calls from func_1505D6F0 at 0x1505DA30 and 0x1505DA8C, including their distinct delay slots. With controlled rotation and resolution helpers, 768 of 1,920 cases reached the resolver. Tangency did not trigger a call. The 32-bit native harness ran 65,536 cases at each of -O0 and -O2 and rejected eight mutations at both settings.

The production build preserved all 1,475 object hashes, the ELF, map, guard CSV and 189,088 protected bytes. All 5,667 converted functions matched with zero address drift. Of these, 3,961 have no guard CSV entry. The complete 67,108,864-byte US ROM matched retail SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a. No gameplay or host-port test was run.
