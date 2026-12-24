# Packed record factory matches directly in C - 2026-12-24

All 125 words of `func_1516D99C` match after the ordinary allocator call relocation. Assigning byte 0x3B before both arg31 stores and assigning byte 0x41 before clearing 0x42 gives IDO the original stack-load order. This removes all six scheduling corrections from [Note 1392](1392-packed-record-factory-widths-and-guarded-match-20261015.md). The 49 arguments, allocation size, alternate kind cap and null path are unchanged.

## Verification

- Run `python3 -B scripts/verify-record-factory.py` from the repository. The raw IDO body matches the linked ELF and retail image. The verifier checks the 15 direct Game calls across 13 functions and five objects, including each relocation and linked delay slot.
- The guest tests passed 2,048 field cases including 1,024 stack overlaps. All 672 injected access faults matched retail through the faulting access. Another 128 cases ran the wrapper, factory and allocator together with simulated heap and registration services.
- Native 32-bit tests checked 4,096 cases each at -O0 and -O2 and rejected six incorrect variants. The native fixture repeats the flag byte across the word for host endianness. Guest tests exercise independently varying upper bits.
- A separate screen of `func_1516E8CC` declaration orders and cursor expressions did not resolve the five register differences or produce the duplicate return. Its seven guards remain.
- The private padded object matched production. Make rebuilt only the affected C unit. All 1,475 object hashes, the linked ELF, map, extracted binary, progress files and 189,088 protected Game data bytes remained unchanged. A follow-up dry run was current.
- All 541 original slots were verified with 136 retained assembly slots. The 5,915 linked C functions remain exact. The 67,108,864-byte US ROM passed direct comparison and SHA-1 `4cbadd3c4e0729dec46af64ad018050eada4f47a`. There are 97,448 word guards across 1,752 functions and 4,163 guard-free functions (70.38% of 5,915).
