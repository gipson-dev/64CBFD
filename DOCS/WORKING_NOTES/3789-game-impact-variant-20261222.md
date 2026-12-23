# Impact variant selection - 2026-12-22

The only aligned retail pointer to func_151DA938 is D_8008A430[7] at 0x8008A44C. There are no direct Game calls. func_15148BA4 dispatches through this table with the actor, three previous coordinates, contact height and contact pointer. This entry ignores the previous coordinates.

The signed sample index at actor +0x2D selects X and Z from the 20-byte records at actor +0x94. The effect origin is two units above contact height. The low bit of func_150ADA20 selects func_151D9B8C with the contact and a factor of 3, or func_151DAB58 with the factor stored at D_800AB49C. Both use the variant scale at impact +0x48 and mode at +0x50. The neighboring func_151DAA88 uses the separate multiplier at +0x4C. The callback sets state 4 after emission and returns 1.

Computing the variant pointer before the random selection lets IDO emit all 84 words directly, including the 96-byte frame, three JAL bindings and HI16/LO16 constant pair. The entire owner object still matches after naming the shared fields and typing the effect prototype. The guard ledger is unchanged.

Raw and padded MIPS each passed 2,048 direct and 2,048 indirect invocations starting at the selector load in func_15148BA4. Controlled RNG and emission endpoints checked both argument lists, stack point, signed indexing and state order. Native SDK32 tests passed 65,536 cases at each of -O0 and -O2 and caught mutations to the height offset, random bit and state. The tests exclude the full caller and rendered effects.

The frozen 541-slot inventory has 312 assembly entries covering 251,728 bytes with 177 frame candidates. Scoped Make ignored Makefile and CSV timestamps. The changed source forced the affected object to rebuild. The production build preserved all 1,475 object hashes, the ELF, map and 189,088 protected bytes. All 5,739 converted functions matched with zero address drift. Of these, 4,010 have no guard CSV entry. The complete 67,108,864-byte US ROM matched retail SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a. No gameplay or host-port test was run.
