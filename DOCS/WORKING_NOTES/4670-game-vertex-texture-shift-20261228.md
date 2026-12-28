# Game vertex texture shift - 2026-12-28

[shiftVertexTextureCoordinates](../../conker/src/game/generated_142560.c#L458) (func_15116058) now emits 39 of 46 words directly under the existing IDO -O2 -g3 profile. The 40 guards from [Note 1745](1745-vertex-texcoord-shift-match-20261027.md) fall to seven. Both selector relocations now match at offsets 0x24 and 0x28.

The vertex index supplies the 16-byte stride. The source and destination buffer lookups remain separate for S and T. The packed high half is shifted arithmetically. For the low half, zero extension and sign extension differ by either zero or 65,536. The halfword store therefore produces the same 16 bits. The seven guards at word indices 0, 2 through 6 and 8 preserve the original signed extraction and index initialization. The entire loop and return from word 9 onward are compiler output.

## Verification

- [The regression](../../scripts/verify-vertex-texture-shift.py) rebuilds the raw slot, checks both bindings, verifies every guard input and compares the fitted object, linked ELF and US bytes. The US image contains no literal entry pointer or direct J or JAL reference. No live caller was established.
- Raw and fitted MIPS passed 356 boundary and selector cases plus 48 alias cases. All 46 words executed. The fitted and retail streams agreed through 76 injected access faults and three large-count prefixes. Out-of-range selectors and overlap with record fields were guest-only checks.
- Native SDK32 tests passed 540 cases per profile at -O0, -O2 and -O3 with UBSan traps. These included direct and indirect calls, overlapping vertex arrays, counts through 65,535 and eight negative controls. No hardware or gameplay test was run.
- The predicted object and ELF matched production. All 1,475 object hashes, 20,292 ELF symbols, map, binary and progress CSV stayed unchanged. Existing duplicate Make recipe warnings remain.
- All 5,919 linked functions match without drift. The inventory retains 132 assembly entries. The 67,108,864-byte US ROM verified against SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a.

Private Debugger trials using a separate exponent mask and reloading the float bits for the signed-zero check still left five register differences in func_16000F8C.
