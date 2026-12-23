# Actor callback argument in func_15022998

The only aligned pointer to func_150538CC in the decompressed US image is at 0x22AAE4, corresponding to D_80086014[4] at 0x80086024. The actor state dispatcher also selects func_15054A0C for state 0x1B.

Two retail call paths supply the actor in a0.

- func_1504A730 at 0x1504AB2C copies s0 to a0 in the JALR delay slot. Actor flag 0x200 at +0x25C suppresses this dispatch.
- func_15022998 at 0x150229CC leaves its incoming a0 untouched and uses a NOP delay slot. Its previous C code called the table entry with no argument. The corrected source explicitly passes the actor using the same 32-bit guest address convention as variables.h and func_1504A730. A native 64-bit implementation would need a pointer-width interface.

## Verification

IDO reproduced the 19-word dispatcher without guards. The full padded generated_49D30 object matched its baseline, including the two separately compiled unrolled functions. The scoped production rebuild preserved all 1,475 object hashes, all progress files, 189,088 protected bytes, map, ELF and decompressed image. The complete 67,108,864-byte US ROM retained SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a.

The retail and rebuilt dispatcher passed 6,760 cases each across all 26 actor slots, states -1 through 63, and four callback availability masks. The linked main-pass dispatch window passed 416 additional cases including suppression by flag 0x200. Native 32-bit tests passed the 6,760 cases at both -O0 and -O2 and caught a wrong argument and wrong selector. Callback bodies were intercepted to check the incoming actor address. These checks establish the call interface only.

The 4,108-byte func_150538CC remains in assembly. Its conversion still needs internal branch and side-effect tests. Conversion credit remains 5,804 of 6,051, with 247 routines in assembly and no change to the guard manifest.
