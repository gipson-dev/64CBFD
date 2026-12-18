# 3234 - Side effect emitter

Recovered `func_150F16DC` in `generated_11C2B0.c`. The routine rejects invalid sides and variants. Owner type 0x23 selects the second table and bypasses the normal side masks. Both paths require a matrix array. The transformed point feeds a truncated integer position and a second effect that also receives the original offset pair and two floating parameters.

- IDO emits the 144-byte frame and all 201 instructions. 187 words match directly. Four checked adjustments schedule the mask copy and its address relocations. Ten preserve the origin and joint registers, spill slots and store order. No instruction was added. All 34 relocation sites and ten link checks passed. The other 43 functions in the object stayed fixed.
- The call at 0x150744B8 is in the exact assembly routine `func_15073FA0`. The site at 0x15028F40 is retail-only because `func_150265CC` remains unfinished. Neither caller gains credit.
- In 128 MIPS simulations with modeled helpers the original, raw, compact, padded and linked routines agreed on all call arguments and random draws. Together they covered all 201 words. Native 32-bit C passed at -O0, -O2 and -O3 and detected six mutations, including removal of the discarded draw.
- Private and production Make agreed with the predicted ELF across 1,455 objects. All 5,947 other function bodies and 189,088 protected bytes stayed fixed. Production ELF SHA-256 is `9b215c0c35e32083991b2232e8bd8882be1d89bc103a3462eb09bddea784e415`.
- The sibling port already registers this address in its generated overlay. No port changes or gameplay or hardware tests were made.

The recount gives 5,198 / 5,527 overall (94.05%) and 4,525 / 4,854 Game (93.22%). Another 53 matches reach 5,251.
