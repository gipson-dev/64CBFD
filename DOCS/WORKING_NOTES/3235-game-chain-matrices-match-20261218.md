# 3235 - Four-segment matrix chain

Recovered `func_1503CB98` in `generated_68C70.c`. The routine builds matrices 24 through 27, inheriting the up vector from the initial orientation or the previous segment. In mode 2 it snapshots all four translations before overwriting any, extrapolates a fifth point and blends both endpoints. If X and Z coincide it offsets the starting X by one. Other modes set the byte at offset 0x4E to 30.

## Match evidence

- The linked 226-word slot includes 225 executable words and a zero alignment word. IDO emits the complete 376-byte frame and 157 matching instructions directly. The ledger checks 68 positions. The regression test reconstructs the compiler words and independently derives the scheduled output by register renaming and moving address calculations. It adjusts the branch to skip the translation snapshot after moving the sample address into the delay slot. All memory and floating-point operations retain their order.
- Five relocations, ten link checks and four unchanged neighbors passed. The sole caller `func_1503B9BC` remains unfinished. The simulation used its original call and delay slot at 0x1503CB70. All three helper slots matched retail.
- 128 MIPS simulations with modeled helpers covered the full executable body in retail, raw, compact, padded and linked variants. Native 32-bit C passed at -O0, -O2 and -O3. Six mutations were detected, covering the mode, timer, vertical fallback, normalization, endpoint extrapolation and scales.
- Private and production Make agreed with the predicted ELF across 1,455 objects. All 5,947 other functions and 189,088 protected bytes stayed fixed. Production ELF SHA-256 is `eb34d252241180e47c290a7c223c4e64b112c3bf8f840174ccba08d2a9e85657`.
- The sibling port already registers the 0x388-byte function in its generated overlay. No port changes or hardware or gameplay tests were made.

The recount gives 5,199 / 5,527 overall (94.07%) and 4,526 / 4,854 Game (93.24%). Another 52 matches reach 5,251.
