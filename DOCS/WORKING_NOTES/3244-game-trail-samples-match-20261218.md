# 3244 - Trail samples

Recovered `func_150F81BC` in `generated_124920.c`. The lifetime dispatcher `func_151321D0` calls slot 20 of `D_800898B0` through the JALR at 0x15132264. The callback returns 1 even when the source has not moved or allocation fails.

The callback copies six source floats, accumulates age and normalizes the displacement from the previous sample. It advances by 20 units while the remaining distance is greater than 20. A distance of 20 emits nothing, 20.25 emits one sample and 40 emits one sample. Each successful child receives a 44-byte payload at offset 0x110. A failed allocation still consumes a step and its share of the accumulated age.

## Verification

- IDO emitted 249 words, 225 matching directly after symbol resolution. Twenty guards reorder the initial loads and delta setup. Four adjust the frame from 344 to 336 bytes and move the age step spill. Twelve more bind six verified floating constants. All 22 relocations and 16 padded neighbors passed. Five pairs of links matched.
- The 128 guest cases entered at the dispatcher call and compared retail, raw, processed, padded and linked variants. Cases covered zero movement, threshold distances, both directions, failed allocations and opacity conversion outside the unsigned range. Coverage reached 248 of 249 instructions. Word 188 is skipped by the preceding unconditional branch and delay slot.
- The native 32-bit harness passed at -O0, -O2 and -O3 and detected six mutations. Tests used modeled helpers and checked sample positions, payloads, return values and remaining age. The native conversion handles invalid unsigned input explicitly.
- Private and production Make agreed with the predicted ELF across 1,455 objects. Six symbol table entries changed order. All 5,947 other function addresses and bodies and 189,088 protected bytes stayed fixed. Production ELF SHA-256 is `170850c75eeac0a2e89b1d28aa675873542d931799abb7a539e219dc9e1c60c7`.
- The sibling port already registers the 0x3E4-byte slot. No port changes or gameplay or hardware tests were made.

The recount gives 5,208 / 5,527 overall (94.23%) and 4,535 / 4,854 Game (93.43%). Another 43 matches reach 5,251.
