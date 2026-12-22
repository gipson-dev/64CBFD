# Live list member removal - 2026-12-22

## List ownership and calls

func_1515F10C finds a live member of D_800DCD78, updates the predecessor or the global head, then releases the removed node through func_10004074. Retail assumes the member is present. An absent target would walk beyond the list. No extra failure branch was added.

Seven calls in six routines use the pointer in a0. The wrapper func_1514E87C now declares the void return. The generated_182C30 calls already used the one-pointer signature. game_18D770 now uses the same prototype for allocation rollback and both cleanup paths, eliminating a redundant second argument from func_15161804 and func_15161860. The owner also declares the pointer return of func_15105C24 used later in the file.

## Verification against 691b57ce

All 25 IDO words match with three relocations and zero guards. The owner keeps its existing no-unroll primary profile and two separate unrolled neighbors. Both caller objects and the owner matched before installation. The MIPS harness exercised every removal position in lists of lengths 1 through 32 directly and through the wrapper. All 1,056 cases showed the correct links at the free call and preserved payloads. The 32-bit native harness covered lengths through 128 at two optimization levels, passing 16,512 removals and rejecting six mutations.

Actual Make left all 1,475 object hashes, map, guard CSV and ELF unchanged. The ELF SHA-256 is 498bc97eb3e973532861791f9107993fb60d4d0a7d48d199c1e2eac0b20c2636. All 189,088 protected bytes match. Only the removal routine's language classification changed in the aggregate and Game CSVs. The linked recount gives 5,576/5,576 exact with no drift. The independent US ROM check reproduced 67,108,864 bytes with SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a. No PC port or runtime change was required.
