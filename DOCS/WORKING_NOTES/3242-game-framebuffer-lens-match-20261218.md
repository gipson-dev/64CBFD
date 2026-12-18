# 3242 - Framebuffer lens

Recovered `func_151CB110` in `generated_1F4650.c`. The draw loop in `func_1515FDA0` passes the effect node and framebuffer through slot 1 of `D_8008B0D8` at 0x8008B0DC. The three global flags bypass the effect. Otherwise the callback copies 24 rows into a separate tile before sampling, so earlier writes cannot affect later reads.

The two calls to `func_15145A0C` use a 101-entry circle table. The outer call sets the scan width. The inner call controls the sampling scale. Keeping the nested subtractions preserves single-precision rounding.

## Verification

- IDO emitted 227 words with a 176-byte frame. After resolving references, 200 words agreed directly. Of 33 checked ledger entries, six bind the three floating constants. The other 27 cover registers, coordinate spills, instruction order and an equivalent taken loop delay slot. The latter supplies the reciprocal in the delay slot instead of branching back one instruction to load it.
- The padded object matched all 908 bytes with 17 relocations. Five pairs of links agreed. All 45 neighbors stayed fixed. The preprocessor input and processed objects changed only the target function among their respective 63 and 46 function identities.
- Across 128 guest cases, retail, raw, processed, padded and linked variants agreed on helper arguments and framebuffer stores. The harness entered through the JALR at 0x1515FEF0, modeled memcpy and the table lookup, and reached 226 of 227 instructions. Word 57 is the annulled delay slot of the initial loop exit because -1.0f is always less than zero.
- Native 32-bit C passed the same cases at -O0, -O2 and -O3 using helper traces and buffer checksums. Six deliberate mutations failed.
- Private and production Make agreed with the predicted ELF across 1,455 objects. All 5,947 other function slots and 189,088 protected bytes stayed fixed. Production ELF SHA-256 is `07ddc3c78e9bd95a49429dd8a375d55fcd6cab160ec8cda642636886aa316681`.
- The sibling port already registers the 0x38C-byte slot. No port changes or gameplay or hardware tests were made.

The recount gives 5,206 / 5,527 overall (94.19%) and 4,533 / 4,854 Game (93.39%). Another 45 matches reach 5,251.
