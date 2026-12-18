# 3228 - Segment speed callback

The retail dispatcher `func_15134E48` reads a signed selector at offset 0x47. Selector 3 selects `D_80089B38[3]` at 0x80089B44. The indirect call at 0x15135178 passes the endpoints, two unused step-vector pointers, a fraction and the effect pointer. The dispatcher remains unmatched. The linked nine-entry callback table matches retail.

The callback returns early when the vector lookup fails, when the parent byte at 0xAD is set or when the vector length is below 8.1. Otherwise it scales the endpoint difference by the effect factor and moves the start point by the resulting displacement times the fraction. The fourth floating random draw advances the random stream even though the size is fixed.

`func_15157898` copies 0x38 bytes from the payload address. The local block places the 0x34-byte payload directly before the request so the copy includes the first four request bytes. The replay checks their value and position. Uninitialized padding is outside the field comparison.

## Match evidence

- IDO emitted 232 words in a 224-byte frame with 27 relocations and no word patches. The 233-word slot includes one zero alignment word. Five link layouts agreed with independently assembled retail code. All three neighbors retained identical compact and padded code and relocations.
- All four helper slots and eight float constants matched. With helpers simulated, 128 guest cases executed the original dispatch sequence and reached all 232 instructions across retail, compact, padded and linked code.
- Native 32-bit C agreed at -O0, -O2 and -O3 and rejected six mutations, including a changed threshold comparison and a missing random draw. No gameplay or hardware test was performed.
- Private and production Make matched the predicted ELF across 1,455 objects. All 5,947 other functions and 189,088 protected data bytes stayed fixed. Production SHA-256 is `d6db4f7149f4b9ffe38e29fcdbd05a1fabb3154931b5a45050b1b4e675803644`.
- The sibling port has generated references to this callback and received no edits.

The recount gives 5,192 / 5,527 overall (93.94%) and 4,519 / 4,854 Game (93.10%). Another 59 matches reach 5,251.
