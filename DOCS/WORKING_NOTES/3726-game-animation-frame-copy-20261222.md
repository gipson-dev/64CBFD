# Animation frame copy - 2026-12-22

func_150649A0 looks up two animation records through the actor table. It leaves the destination alone if either record is missing. Otherwise it copies the frame and replaces any value at or beyond the destination limit with the limit minus one. Negative input frames below the limit pass through unchanged.

All 29 words and two relocations match directly from C. The object check included the existing separate high-Olimit build of func_15065A5C and the jump table binding for jtbl_800997A0.

The MIPS tests entered via 0x15056418, 0x15056488 and 0x15064B7C in func_150562FC and func_15064A14. The 2,916 cases included missing records, shared records, fractional and negative frames, equality at the limit and the one-based index adjustment in the last delay slot. Native 32-bit tests passed 65,536 inputs at each of -O0 and -O2 and rejected eight mutations at each setting.

The production build preserved all 1,475 object hashes, the ELF, map, guard CSV and 189,088 protected bytes. All 5,670 converted functions matched with zero address drift. Of these, 3,964 have no guard CSV entry. The complete 67,108,864-byte US ROM matched retail SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a. No gameplay or host-port test was run.
