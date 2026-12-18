# 3227 - Quadratic fade creation

The retail caller `func_150265CC` supplies a position, scale, priority and zero context at 0x15029010 and 0x150290BC. It remains unmatched. The new routine chooses a duration and starting opacity, then divides that opacity by the squared duration to obtain the fade coefficient. It initializes independent flip flags and requests an effect with a 20-byte payload. On success it copies the five floats to offset 0xA8. The neighboring `func_15131DEC` uses those fields to update the scale and opacity over time.

## Match evidence

- IDO emitted 186 words in a 176-byte frame with 12 relocations and no word patches. The 187-word slot ends in a zero alignment word. Five link layouts matched independently assembled retail code. All 30 neighbors retained their compact and padded code and relocations.
- The Make checks compared the raw object before assembly processing, the processed object with its two assembly functions, the padded result and the predicted ELF. All 1,455 objects were checked. The 5,947 other functions and 189,088 protected data bytes stayed fixed. Production SHA-256 is `e6174cc89731714071567f8c31e1a45a3b1b9345acde0f01af298a7ac08f2683`.
- All four helper slots matched. With simulated helpers, 128 cases replayed both call sequences across retail, compact, padded and linked code. The 168 executed words cover both allocation outcomes and all flip combinations. The remaining 18 words handle exceptional unsigned conversions outside the generated opacity range.
- Native 32-bit C agreed at -O0, -O2 and -O3 and caught six mutations. No gameplay or hardware test was performed. The sibling port has generated references and received no edits.

The recount gives 5,191 / 5,527 overall (93.92%) and 4,518 / 4,854 Game (93.08%). Another 60 matches reach 5,251.
