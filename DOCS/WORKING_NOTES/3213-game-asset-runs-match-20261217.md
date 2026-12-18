# 3213 - Asset run decoder

The walker `func_15015920` calls `func_15015A38` at 0x150159BC with the cursor in a0, the index in a1 and the signed selector in a2. The selector is set in the delay slot. The only direct call found in the US image is inside the walker. Both routines now match. See [Note 2124](2124-game-asset-block-walker-match-and-startup-selector-abi-20261106.md) for the allocation and copy.

The decoder adds one to both dimensions, copies two metadata bytes and rounds the output stride up to eight. It clears only the declared width in the first row. For each subsequent row it writes a zero at logical column zero, expands the low nibble plus one copies of the high nibble and clears any remaining padding. Odd rows exchange four-byte halves within each eight-byte group. The bottom row clears the full stride.

## PC port implications

Selector zero uses US ROM offsets 0x40F10 through 0x42450 exclusive. Its 95 records account for 5,427 of 5,440 copied bytes. The pixel array at 0x800C68B0 ends at 0x800CBBD0, exactly 95 slots of 224 bytes before the metadata.

The length field tells the walker how far to advance. The decoder reads past that boundary on every record. It consumes one extra byte on 76 records, two on 18 records and nine on the final record. The last nine reads stay inside the 13 trailing bytes. In 81 cases the last run extends beyond the declared row width. The decoder finishes the run before clearing padding and the bottom row.

Keep the entire copied range accessible for these reads, including the trailing bytes. A separate allocation of exactly the declared length would truncate the input. Preserve write order and check bounds against the actual allocations. This check covers the retail US range and does not establish safety for malformed input. The sibling port has not been changed or tested.

## Match evidence

- All 273 instructions emit directly from C with a 40-byte frame. One trailing zero word completes the 274-word slot. All eight relocation sites match at five link layouts. No word guards were added.
- A MIPS replay started at the caller's argument setup and exercised 259 of 273 instructions. All 95 retail and 417 synthetic cases agreed across the original, raw, padded and linked forms and an independent row decoder. Checks included every public write in order and the final metadata and pixel bytes. The simulator did not execute the allocator or DMA.
- Native 32-bit C at -O0, -O2 and -O3 reproduced the outputs and preserved adjacent records. Six deliberate changes were detected. No hardware or gameplay validation was performed.
- Both Make builds agreed with the predicted ELF. Two neighboring functions, 1,454 other objects, 5,947 other named functions and 189,088 protected bytes stayed unchanged.
- Production ELF SHA-256 is `37a2a9b69469ba1760a2d25fe3d474971d2e9c00136706fa364a461c65c08350`. The private archive `runs-qualified.zip` has SHA-256 `e4212a2fa5f518e54a87d066834d80809f5990b02cf1e10e672c95a4ad329ce4`.

The production recount gives 5,177 / 5,527 overall (93.67%) and 4,504 / 4,854 Game (92.79%). Another 74 matches reach 5,251.
