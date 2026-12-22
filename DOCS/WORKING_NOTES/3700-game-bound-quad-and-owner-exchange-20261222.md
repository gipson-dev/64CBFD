# Bound quad and owner exchange - 2026-12-22

## Game slice 1E73B0

func_1513DB00 selects func_151BE4B8 through D_80089E1C index 29 at 0x80089E90. A stale owner identity or inactive owner triggers release. With a live owner, bit zero of the flags at offset 0x168 enables rendering. The callback multiplies width and height by the shared scale and passes both results and the signed view to func_1513FAB4.

func_15131C2C selects func_151BE558 through D_80089878 index 7 at 0x80089894 when the effect has flag 0x4000. Command 0x2D exchanges either matching owner and its tag. Command zero releases a matching value or tag. Other commands leave the binding unchanged.

IDO emits all 40 and 43 instructions directly with two relocations and one relocation respectively. Neither function has a guard. The combined object and all 1,474 other object hashes stayed unchanged, as did the ELF, map, guard CSV and 189,088 protected bytes. Six pre-existing pointer and integer warnings remain in neighboring wrappers.

Guest tests entered through both dispatchers for 4,096 cases each. The quad tests checked the linked renderer arguments with a controlled allocation failure. The exchange tests compared 256 bytes of state and verified the release target. Native builds checked the return pointer, signed view, scales and binding updates across 262,144 calls and rejected 24 mutations.

All 5,638 converted functions matched with zero address drift. Of these, 3,932 have no guard CSV entry. The complete 67,108,864-byte US ROM matched retail SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a. No gameplay or host-port test was run.
