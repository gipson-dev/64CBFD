# Owner descriptor preset scheduling

[submitOwnerDescriptorPreset](../../conker/src/game/generated_1D0840.c#L533) (func_151A4590) now emits 31 of 42 words directly. Clearing the word at +4 immediately before submitting the descriptor lets IDO place the D_800A8D5C low relocation at +0x3C without intervention. All three bindings match directly. The 72-byte frame, two volatile owner loads and 48-byte descriptor layout are unchanged.

The new schedule retires 12 guarded offsets and adds five. Six offsets remain in both sets. Run `python3 -B scripts/verify-150c01dc-impact.py` after building to compare both sides of all 11 guards, the instruction and binding multiset and all 168 bound bytes against the US image.

## Verification and limits

The [Note 1671](1671-owner-descriptor-preset-match-20261022.md) fixture was adapted privately to the current owner. Raw and padded code agreed with retail on packets, calls and public memory for 1,024 disjoint or null cases covering every variant byte. All 42 words ran. The five-instruction caller window passed 16 cases and the original constructor passed 64 bounded phases with the padded code. The native harness passed 4,096 cases at each of -O0, -O2 and -O3 and detected nine incorrect source variants.

The guarded code matched retail at 112 simulated access faults and all four tested private aliases. In an artificial overlap where owner+0x3B points inside the callee's own descriptor, raw packets differed at selector source offsets +4 and +12. The +4 difference follows from the later clear. The +12 difference predates this change. Raw equivalence requires a separate owner and ordinary global storage. No hardware or gameplay test was performed.

The 23-function owner object, all 1,475 production object hashes, ELF, map, binary and progress CSV matched the previous build. Existing duplicate Make recipe warnings remain. The assembly audit retained 132 slots. The 67,108,864-byte US ROM matched byte for byte with SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a.

The 87,930 remaining guard rows cover 1,019 Game, 57 Init and one Debugger function.
