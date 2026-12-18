# 3226 - Directional particle burst

The retail caller `func_150B4294` passes the owner in the delay slot at 0x150B43E4. The caller remains unmatched. Its burst state comes from owner offset 0x98. Each iteration chooses a speed and two byte angles, computes the three velocity components, then draws a count, lifetime, size and rate. The loop always emits once when entered and repeats while the decremented floating counter exceeds 1.

## Match evidence

- IDO emits all 193 words in a 288-byte frame with 14 relocations and no word patches. Five link layouts matched independently assembled retail code. All nine neighbors retained identical compact and padded code and relocations.
- The linked image matched all four helpers, the 36-byte preset and the cosine table. With simulated helpers and the retail call pair, 128 cases agreed across retail, compact, padded and linked code. Only the two divide-by-zero traps at word indices 113 and 125 were unreachable with the retail preset.
- Native 32-bit C agreed at -O0, -O2 and -O3 and rejected six mutations. The checks cover the initialized request, payload and render fields, argument order and remaining counter. Unassigned padding is outside the field comparison. No gameplay or hardware test was performed.
- Private and production Make matched the predicted ELF across 1,455 objects. All 5,947 other functions and 189,088 protected data bytes stayed fixed. Production SHA-256 is `cb6e4654b605c8b841ad56008ec1030dcca131b41ce3b64eab80ec27df4228ba`.
- The sibling port contains generated references to this function and received no edits.

The recount gives 5,190 / 5,527 overall (93.90%) and 4,517 / 4,854 Game (93.06%). Another 61 matches reach 5,251.
