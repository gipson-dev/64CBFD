# 3251 - Paired attachment effect

Recovered `func_150F03F8` in `generated_11C2B0.c`. The two calls from `func_150706F8` at 0x15070724 and 0x15070748 select sides 0 and 1. The routine returns null for missing actors, invalid sides, absent matrices or a signed value below 90 at offset 0x2EC.

The selected joint (22 or 26) transforms two points. Their difference supplies the direction. The routine saves the first effect handle, submits the integer coordinates and emits a second directional effect before returning that saved handle. The two intensity fields stay at 255 while the RNG still advances twice for them.

## Verification

- IDO emitted the 224-byte frame and all 251 words. After symbol binding 243 words match directly. Eight expected-word checks move the first float spill and the count spill, schedule the handle store before two independent loads of immediate values, and restore the discarded draw store in a delay slot. The count has moved from stack offset 0x94 to 0x88 before that store. The call reads the count from 0x88 and never reads the discarded value.
- Five pairs of links agreed across all 38 relocations. All 43 neighboring functions and the constant pools were unchanged. The Make recipe retains the existing D_800A1878 pool binding.
- The 128 modeled cases compared retail, raw C output, padded and linked code. Coverage was 249 of 251 instructions. Words 16 and 21 are duplicate loads skipped by both paths around early returns. The 32-bit native harness passed at -O0, -O2 and -O3 and rejected six mutations.
- Private and production Make matched the independent prediction across 1,455 objects. 37 symbol entries changed order. All 5,947 other slots and 189,088 protected bytes stayed fixed. Production ELF SHA-256 is `a810ffc44ef8b17b03208ae20c7b3f13e22d31601a37476b44ba0e9ddc83324b`.
- The sibling recompilation configuration lists this routine. No changes to the port or gameplay and hardware tests were made.

The recount gives 5,215 / 5,527 overall (94.35%) and 4,542 / 4,854 Game (93.57%). Another 36 matches reach 5,251.
