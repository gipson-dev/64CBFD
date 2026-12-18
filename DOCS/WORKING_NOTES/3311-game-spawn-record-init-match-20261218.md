# 3311 — Actor allocation and initialization

In `conker/src/game/generated_AEB40.c`, `func_15082A44` replaces a zero-return stub. Its five parameters describe the record, index, variant, context and requested slot. The local declaration and record cast in `func_150825C0` preserve the caller's machine code.

IDO emitted 538 words with a 104-byte frame. Of these, 460 matched directly. The remaining 78 expected-word guards cover register allocation, scheduling and equivalent operations, including four relocation sites. All 68 relocations passed nine link layouts. The other 30 functions in the object retained their bytes.

Across 256 cases, raw and padded MIPS agreed with retail on return values, callback traces and memory. The cases reached 534 of 538 instructions. Independent i386 GCC builds at -O0 and -O2 reproduced 346,312 bytes of expected output. Helpers were simulated. Gameplay and 64-bit portability remain unverified.

All eight direct callers and the targets of 24 outgoing calls matched retail, including call sites and delay slots. Private and production Make reproduced the predicted ELF SHA-256 `440a3c1135b4d17de29f965682bbbc40d0c61974b36c2b4ae4305fd196487157`. Seven symbol table positions moved. All 5,947 other named functions retained addresses and bytes. The other 1,454 objects and 189,088 protected data bytes were unchanged.
