# Joint point transform - 2026-12-22

## Game slice 12BD10

Slot 5 of D_8008FC70 points to func_150FEBC8 at table address 0x8008FC84. Both func_151D469C and func_151D4794 pass a signed halfword as the second argument. This callback ignores it. It uses the unsigned joint selector D_80088BA0 to index the actor's matrix bank with a 64-byte stride. It passes the local point (10, -102, 75) at D_800A2000 and the output pointer to func_15145EA4.

All 24 words match directly with five relocations and no guard. Declaring the matrix pointer first places the two pointer slots at stack offsets 0x20 and 0x1C. Guest tests entered through func_151D469C and stopped after dispatch, covering all 256 joint indices with four input points and the linked floating-point matrix helper. Two native builds checked 131,072 calls with a helper that validates the argument pointers, matrix and count. They rejected 12 mutations. A further 514 cases exercised slot 5 through func_151D4794 up to the post-dispatch flag update. The ROM contains no direct JAL to this callback.

Make preserved all 1,475 object hashes, the ELF, map, guard CSV and 189,088 protected bytes. All 5,633 converted functions matched with zero address drift. Of these, 3,927 have no guard CSV entry. The complete 67,108,864-byte US ROM matched retail SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a. No gameplay or host-port test was run.
