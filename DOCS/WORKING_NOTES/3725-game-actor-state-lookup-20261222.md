# Actor state lookup - 2026-12-22

func_1505EEB0 walks D_800CC2D0 in 0x32C-byte steps, returns the first actor with the requested interaction state and writes its index. A miss returns the reserved entry at index 25. Testing the bound first keeps the loop from reading that entry.

The previous comment suspected handwritten assembly because a do-while reconstruction merged two address calculations and changed the return delay slot. The bounded while loop reproduces all 17 words and four relocations under the existing IDO profile, including both address loads and the empty return delay slot. No guard or layout edit was needed.

The MIPS harness ran 780 cases through the calls at 0x1506C4C0, 0x1506C518 and 0x150B17F4. It checked the exact sequence of table reads, both outputs, adjacent stack words and the unchanged table across first hits, duplicates and misses. Native 32-bit tests passed 65,536 inputs at each of -O0 and -O2 and rejected eight mutations at each setting. The part-overlap and collision-response tests ran again against the updated owner.

The production build preserved all 1,475 object hashes, the ELF, map, guard CSV and 189,088 protected bytes. All 5,669 converted functions matched with zero address drift. Of these, 3,963 have no guard CSV entry. The complete 67,108,864-byte US ROM matched retail SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a. No gameplay or host-port test was run.
