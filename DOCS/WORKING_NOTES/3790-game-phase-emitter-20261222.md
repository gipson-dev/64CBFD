# Phase particle emission - 2026-12-22

The only aligned retail pointer to func_151AA30C is D_80089A70[2] at 0x80089A78. No direct Game calls were found. The emitter loop in func_151342BC selects the callback using the byte at +0x3B and calls it at 0x151345FC. The first three arguments are the sampled position. Only the vertical component of the next three arguments contributes to this callback. The seventh argument is the emitter.

The callback skips positions above the threshold at owner +0x118. It clears the local surface pointer when func_1515A920 fails, then draws three floating values for vertical velocity, gravity and size, followed by two unsigned draws for lifetime and intensity. func_1515A238 receives zero horizontal velocity, decay 0.972683f, the optional surface and two emitter bytes. The order of draws matters because the generator is shared.

Reordering the stack locals reproduced all 96 words, the 104-byte frame and all 13 relocation bindings directly from C. The unchanged guard ledger has no entry for this callback.

Raw and padded MIPS each passed 2,048 direct cases and 2,048 cases through the argument setup at 0x15134584 and indirect call. The harness held the caller's position jitter at zero and controlled the surface query, random draws and particle creation. It checked the height boundary, failed lookup, point and velocity vectors, unsigned remainders and all eleven outgoing arguments. SDK32 native checks passed 65,536 cases at each of -O0 and -O2 and rejected changes to the threshold comparison, lifetime modulus and velocity factor. The full emitter loop and graphics were outside this test.

The frozen 541-slot inventory has 311 assembly entries covering 251,344 bytes with 176 frame candidates. Scoped Make ignored Makefile and CSV timestamps. The changed source forced the affected object to rebuild. The production build preserved all 1,475 object hashes, the ELF, map and 189,088 protected bytes. All 5,740 converted functions matched with zero address drift. Of these, 4,011 have no guard CSV entry. The complete 67,108,864-byte US ROM matched retail SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a. No gameplay or host-port test was run.
