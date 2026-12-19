# Note 3350 - Angular motion callback

The table at `0x8008905C` references `func_15118F24`. No direct Game JAL was found. Phases 0 and 3 hold the angle at zero and the signed extent respectively. Phases 1 and 2 drive it toward those endpoints. Crossing the target reverses and damps velocity. Small rebounds settle at the endpoint. A changed angle or forced refresh updates the selected channel when both its one-based ID and extent are nonzero.

## Match

Reading the phase before the extent and reusing its local after storing the flags let IDO emit all 290 words directly with a 104-byte frame. The native path reads the channel byte at offset 0x3C independently of the halfword at 0x3E. All 19 relocations passed seven link placements. The other 83 functions retained their code and bindings.

## Verification

Retail and candidate MIPS agreed on 2,048 cases. The angle difference helper ran 991 times. Hooks recorded 122 start sounds, two end sounds, 92 effects and 1,051 channel update pairs. Native 32-bit GCC at O0 and O2 reproduced the actor fields and call arguments with the C angle helper. Four mutations changed the results. External effects were simulated and gameplay was not tested.

The independent image prediction includes the target slot, symbol size and eight reordered symbol and string entries. It agrees with the isolated and production Make builds on ELF SHA-256 `42538f2d041274921941fe2a1adb9ebbe3dee6cc6d2d6570b8bad18c4f33d64b`. All 5,947 unrelated functions and 189,088 protected bytes stayed fixed.

Total 5,312 / 5,526 (96.13%). Game 4,639 / 4,853 (95.59%).
