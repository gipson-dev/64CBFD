# Actor trail constructor - 2026-12-22

## Game slice 117490

func_150265CC calls func_150EA500 at 0x150281BC for event 0x51. The callback records the actor and its identity byte in a 48-byte descriptor, selects joint 1, clears the local position and supplies width 25 and the scale from D_800A1438. It passes fixed arguments 0, 255 and 0 to func_1513418C regardless of the incoming slot and context.

Duration -1 selects 300 with flags 0x0A. Other durations set flags 0x0E. func_151342BC checks bit 2 before reducing the timer. The constructor emits all 51 words with three relocations and no guard. The padded object preserves D_800A1460.

Guest tests covered 8,192 calls through the linked trail constructor with controlled allocation, copy, release and matrix helpers. Cases included inactive actors, missing matrices and joint selection. Native builds checked every signed duration across 131,072 calls and rejected 16 mutations. All 1,475 object hashes, the ELF, map, guard CSV and 189,088 protected bytes stayed unchanged.

All 5,643 converted functions matched with zero address drift. Of these, 3,937 have no guard CSV entry. The complete 67,108,864-byte US ROM matched retail SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a. No gameplay or host-port test was run.
