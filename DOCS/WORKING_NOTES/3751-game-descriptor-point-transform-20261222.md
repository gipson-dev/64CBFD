# Descriptor point transform - 2026-12-22

func_150F9950 at 0x150F9994 and func_150FF2D4 at 0x150FF320 call func_150FF6E0. Both pass a six-point buffer, four vector outputs, an actor and a descriptor. The delay slots supply the actor and descriptor respectively.

The low bit of func_150ADA20 selects a 72-byte bank at D_800A2080. The first four inputs are D_800A2050, D_800A2068, D_800A2074 and D_800A205C in that order. The six selected points follow. When func_1514654C succeeds, the third vector becomes relative to the second. On failure the function returns zero without performing the subtraction.

The byte-sized bank index and two ten-pointer arrays recover the 136-byte frame. Returning success after the failure block reproduces the branch at 0x150FF824. All 88 words and 12 relocation bindings match directly without guards.

The MIPS harness ran both original calls and delay slots with linked func_1514654C across 128 RNG results and five states per site. The 1,280 cases covered successful dispatch, missing actor, descriptor or matrix bank, and an inactive attachment. The harness controlled RNG and the matrix calculation, checked the ten input and output addresses, and verified stack, saved registers and output boundaries. The 32-bit native harness passed 65,536 cases each at -O0 and -O2 with zero, positive and negative transform results. Eight mutations failed at both settings.

The production build preserved all 1,475 object hashes, the ELF, map, guard CSV and 189,088 protected bytes. All 5,693 converted functions matched with zero address drift. Of these, 3,988 have no guard CSV entry. The complete 67,108,864-byte US ROM matched retail SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a. No gameplay or host-port test was run.
