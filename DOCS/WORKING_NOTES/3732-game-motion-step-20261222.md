# Motion step - 2026-12-22

func_151337C0 advances position using the current velocity and adds half the vertical acceleration times the squared frame interval. It then updates vertical velocity and all three angles. The typed Motion15F680 parameter lets IDO reuse the return register for the time-step address. All 53 instructions and both relocations match directly. The updated declaration in generated_113D60.c preserves the caller's compact text, function table and relocations.

The MIPS tests ran 3,584 cases from the start of func_150E971C and func_15133894 to the return from the motion step. They checked the complete motion record, frame interval, stack depth, return value and saved pre-step position in the second caller. Native 32-bit tests passed 65,536 cases at each of -O0 and -O2 and rejected eight mutations at both settings. The neighboring bounce and contact callback tests passed again.

The production build preserved all 1,475 object hashes, the ELF, map, guard CSV and 189,088 protected bytes. All 5,677 converted functions matched with zero address drift. Of these, 3,971 have no guard CSV entry. The complete 67,108,864-byte US ROM matched retail SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a. No gameplay or host-port test was run.
