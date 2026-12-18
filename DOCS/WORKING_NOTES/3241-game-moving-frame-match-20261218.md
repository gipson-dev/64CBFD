# 3241 - Moving frame

Recovered `func_15114348` in `generated_13D350.c`. The caller `func_1511473C` supplies an index and three pointers to actor coordinates at offsets 0x14, 0x18 and 0x1C.

The routine subtracts the pivot in the indexed 0xA0-byte record. It initializes three local axes and applies the nonzero orientation angles in X, Z, Y order, rotating the two remaining axes after each step. It then composes the three incremental rotations in that same order. The position update adds the signed translation and the difference between the rotated and original offsets.

## Match evidence

- IDO produces all 253 words with a 256-byte frame and no guards. Writing the first X-axis arguments as integer constants under the SDK's floating-point prototype reproduced the original load sequence.
- The raw and processed objects, padded slot, 29 relocation sites and five pairs of links passed. All 33 neighboring functions and the existing constant pool stayed unchanged. The caller and all three helpers match their retail slots.
- Across 128 cases the MIPS tests covered all 253 instructions. They entered through the caller's JAL and delay slot and checked all eight combinations of optional rotations. Retail, raw, processed, padded and linked code agreed. The 32-bit native harness used independent quarter-turn matrix calculations at -O0, -O2 and -O3 and detected six mutations. These cases exercise the caller and the coordinate math with modeled helpers. They do not measure trigonometric precision at arbitrary angles.
- Private and production Make agreed with the predicted ELF across 1,455 objects. All 5,947 other function slots and 189,088 protected bytes stayed fixed. Production ELF SHA-256 is `7fb682a148a9701581ee861ecccb0bd9712acf54cfae63a6b00b2ca981a1aadc`.
- The sibling port already registers the 0x3F4-byte overlay slot. No port changes or gameplay or hardware tests were made.

The recount gives 5,205 / 5,527 overall (94.17%) and 4,532 / 4,854 Game (93.37%). Another 46 matches reach 5,251.
