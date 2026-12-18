# 3224 - Height sample strength

The retail loop in `func_151827D0` passes the current player record, sample index and channel at 0x151828A8. That caller remains unmatched. The replay used its retail argument setup and call instruction.

`func_15182FDC` rejects values above 3 at player offset 0x28 and positions more than 300 units above or below the adjusted mesh height. It rotates the horizontal displacement into mesh coordinates, checks the inclusive bounds, then truncates local Z before calling `func_15182F58`. The selected sample receives the signed strength. Either neighbor receives four sevenths of it, truncated toward zero. Other samples receive zero.

## Match evidence

- IDO produced all 170 words in a 176-byte frame with 15 relocations and no word patches. Five link layouts matched independently assembled retail code. The full 173-word slot includes three zero alignment words. All three neighbors retained identical code and relocations in compact and padded objects.
- The linked image matched all three helper slots. With simulated helpers, 256 cases agreed across retail, compact, padded and linked instructions. The replay reached 168 instructions. Taken branch-likely paths execute a load and a conversion in delay slots, bypassing their duplicates at word indices 71 and 135.
- Native 32-bit C agreed at -O0, -O2 and -O3 and detected all six mutations. No gameplay or hardware test was performed. The sibling port references this address in generated output and received no edits.
- Private and production Make matched the predicted ELF across 1,455 object checks. All 5,947 other functions and 189,088 protected data bytes stayed fixed. Production SHA-256 is `c7de8c33c8a129f033cf08dc7be6c105635bf848db382b9fdda2d9590614e55e`.

The recount gives 5,188 / 5,527 overall (93.87%) and 4,515 / 4,854 Game (93.02%). Another 63 matches reach 5,251.
