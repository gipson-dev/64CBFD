# 3239 - Ribbon quad

Recovered `func_15102EB8` in `generated_12FDD0.c`. The table at 0x80089E74 registers this callback. The routine obtains a camera position for the signed view index before testing the enable flag. Fresh buffers receive two copies of the template.

The routine interpolates between the transformed points at offsets 0x128 and 0x134. It finds the closest point on that segment to the camera and uses a cross product to construct the ribbon's width. When the squared magnitude is zero, all three side components become zero. Otherwise the scale is the half width divided by the magnitude. The four positions follow the start, tip, tip, start order. Their flags are cleared and the original buffer pointer is returned.

## Match evidence

- IDO produces all 231 words and a 152-byte stack frame directly. Assigning zero from X through Y to Z in one chained expression reproduced the two moves around the branch. No guards or compiler profile changes were needed.
- The raw and processed objects, padded slot, five relocation sites and five pairs of links passed. The other five functions retained their code and relocations. The existing assembly processor still handles the neighboring assembly inclusions.
- The modeled MIPS tests reached all 231 instructions across 128 cases with disabled flags, allocation failure, fresh and reused buffers, zero-length segments and coincident camera and closest points. Retail, raw, processed, padded and linked versions agreed. The 32-bit native harness checked helper order, segment inputs, return pointers, coordinates, flags and retained buffer bytes at -O0, -O2 and -O3. It detected six mutations.
- Private and production Make agreed with the predicted ELF across 1,455 objects. All 5,947 other functions and 189,088 protected bytes stayed fixed. Production ELF SHA-256 is `1576fd3976e74e9e356028ee668429b59c0e1d02f5c1ed54fcc0f864f081729d`.
- The sibling port already registers the 0x39C-byte overlay slot. No port changes or gameplay or hardware tests were made.

The recount gives 5,203 / 5,527 overall (94.14%) and 4,530 / 4,854 Game (93.33%). Another 48 matches reach 5,251.
