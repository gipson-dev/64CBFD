# 3314 — Animation loading and blending

The recovered void routine in `conker/src/game_83300.c` accepts either an actor with a table entry or a standalone animation node. It distinguishes a forced load from a rate or flag update, preserves the outgoing clip when appropriate, and reverses a live blend when switching back. Transfers use the size rounded up to 16 bytes and select the short loader below 200 bytes.

The retail code expects a valid resource path. A descriptor with size zero calls `func_1505DFDC`. A null descriptor bypasses the assignments to the size and address stack slots. The recovered C retains that precondition. Invalid paths can therefore use indeterminate values and are outside the verified cases. Actor calls also require a valid entry when reloading.

IDO emitted 355 words with a 152-byte frame. Of these, 345 matched directly. Ten expected-word guards move the destination calculation into the transfer branch delay slot, shift the zero-size cleanup call and adjust the branch to the epilogue. All 21 relocations passed five paired link layouts. The other 88 functions in the object retained their bytes.

Both incoming callers (`func_1503F5B8` and `func_1505E650`) and all seven outgoing calls matched retail. The wrapper in generated_6C960 and declarations in generated_183640 and generated_215960 now use void. IDO consequently allocated the count in v0 in `func_151ED90C`. Five former v1-to-v0 guards became direct matches and were removed. All three complete dependent objects retained their original hashes.

The 1,024 cases reached 341 of 355 retail words. Raw IDO, padded MIPS and native i386 GCC at -O0 and -O2 agreed on callback arguments and state. The native output covered 1,142,784 bytes. Transfer and lookup helpers were simulated. Gameplay, invalid resource paths and 64-bit portability remain unverified.

The predicted, private and production ELF SHA-256 is `f4e93e5434ed837bb12e9f64435a51ef9e403d43cde18fb4864ec4d80e03c420`. Four symbol table positions moved. The other 5,947 routine slots, 1,454 objects and 189,088 protected bytes were unchanged.
