# Camera flash and raised effect - 2026-12-22

## Game slice 1C1150

func_1505B9C4 and func_1505C1E4 dispatch through D_80086694 with a context pointer, actor and stack byte address. Both recovered callbacks ignore that last argument.

Slot 23 at 0x800866F0 selects func_15194EA8. With a camera it consumes two random draws. The first result is stored in a volatile local to preserve the retail stack write. The second sets the white flash duration from 35 to 45. The player byte comes from camera offset 0x23D. With or without a camera it calls func_15194BF0 with a separate zero byte.

Slot 24 at 0x800866F4 selects func_15194F48. It emits an effect at the actor position plus 50 on the Y axis, calls func_15136C3C and func_15145A50, then requests state 6 through func_1507CD64.

The 40 and 43 words match directly with four relocations each and no guards. The existing jump table symbol jtbl_800A8258_game is required when padding this object. All 1,475 production object hashes, the ELF, map, guard CSV and 189,088 protected bytes stayed unchanged. An existing pointer-to-integer warning remains in func_15194DC8.

Guest tests entered at the two indirect dispatch blocks for 4,096 cases using controlled callees to check arguments and order. Native tests at two optimization levels covered 262,144 calls and rejected 16 mutations.

All 5,640 converted functions matched with zero address drift. Of these, 3,934 have no guard CSV entry. The complete 67,108,864-byte US ROM matched retail SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a. No gameplay or host-port test was run.
