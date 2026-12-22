# Motion vector lookup and attachment position - 2026-12-22

## Recovered paths

- func_1515C0F8 in generated_188F90.c returns false for a null owner or a missing key. Only a successful lookup of key 0x16 through func_1514ECE0 writes the motion pointer at record + 0x38 to the output. Four C callers and three retained assembly callers use this interface.
- func_151D3E04 in generated_200930.c transforms the input point through a 64-byte matrix selected by the low byte of the index. Without a palette it copies the actor position and adds height to Y. Both C callers, func_150FE248 and func_150FE794, now declare the pointer and byte arguments consistently. Their public signatures are unchanged.

## Verification against 7a198b21

The two IDO bodies match 24 and 26 words with one call relocation each and zero guards. All four padded objects match their predecessors. The MIPS tests cover five lookups including a second-node hit, both palette paths for every byte index with upper bits set, and both caller wrappers. The lookup runs the linked search. The transform hook checks arguments. Native 32-bit tests passed 262,144 calls across two optimization levels and rejected eight mutations.

Actual Make left all 1,475 object hashes, map, guard CSV and ELF unchanged. The ELF SHA-256 is 498bc97eb3e973532861791f9107993fb60d4d0a7d48d199c1e2eac0b20c2636. All 189,088 protected bytes match. Only these two language classifications changed in the aggregate and Game CSVs. The linked recount gives 5,573/5,573 exact with no drift. The independent US ROM check reproduced 67,108,864 bytes with SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a. No PC port or runtime change was required.
