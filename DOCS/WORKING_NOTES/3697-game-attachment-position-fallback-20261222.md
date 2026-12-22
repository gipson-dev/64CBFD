# Attachment position fallback - 2026-12-22

## Game slice 12C1E0

Slot 6 of D_8008FC70 points to func_150FEFD0 at table address 0x8008FC88. Both func_151D469C and func_151D4794 pass a signed halfword key. A key of -1 bypasses lookup and copies the actor position. For any other key the callback requests the first matching descriptor from func_1503195C. A missing descriptor also copies the position. With a descriptor it passes D_800A2050 and the destination to func_1514654C. A failed transform does not trigger another position copy.

All 45 words match directly, including the two separate position copies. There are four relocations and no guards. The ROM contains no direct JAL to this callback. Guest tests entered through func_151D469C for 2,048 cases with present and absent descriptors. The linked matrix path covered all 256 indices with four input points including the retail vector. Another 514 cases entered through func_151D4794 for this slot and 514 for slot 5, checking the destination and flag after dispatch. Two 32-bit native builds used instrumented lookup and transform helpers to check all signed keys in 131,072 calls and rejected 12 mutations.

Make preserved all 1,475 object hashes, the ELF, map, guard CSV and 189,088 protected bytes. All 5,634 converted functions matched with zero address drift. Of these, 3,928 have no guard CSV entry. The complete 67,108,864-byte US ROM matched retail SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a. No gameplay or host-port test was run.
