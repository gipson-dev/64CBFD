# Position effect countdown - 2026-12-22

## Game slice 113D60

func_150E83AC snapshots a three-float position and appends a zero float before requesting a type 0x28 effect record. A duration of -1 initializes the timer to 300 with countdown disabled. Other signed durations enable countdown. func_15149264 tests bit zero before reducing the timer. A successful allocation receives the 16-byte payload at offset 0x28.

The ten direct callers are func_150D85AC, func_150DF334, func_150E0870, func_150EB8C4, func_150EBC80, func_150FD514, func_15103E40, func_15108120, func_151C0644 and func_151C9740. func_150FD514 remains in assembly.

The 49 instructions match directly with two relocations and no guard. Padding retains D_800A1350. All 1,475 object hashes, the ELF, map, guard CSV and 189,088 protected bytes stayed unchanged.

Guest tests ran 8,192 cases directly and through func_151C0644 with the linked record constructor, controlled random and allocation results, and emulated memory helpers. They checked all 64 destination bytes and the original position. Native builds exercised all 65,536 signed durations with both allocation outcomes across 262,144 calls and rejected 16 mutations.

All 5,642 converted functions matched with zero address drift. Of these, 3,936 have no guard CSV entry. The complete 67,108,864-byte US ROM matched retail SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a. No gameplay or host-port test was run.
