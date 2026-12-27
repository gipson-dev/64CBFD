# Descriptor subtype appearance guard reduction

applyDescriptorSubtypeAppearance (func_1518A214) now emits all 53 words in generated_1B74A0.c. Advancing the attributes pointer within each active switch arm recovers the three object + 0x110 calculations missing in [Note 1835](1835-descriptor-subtype-appearance-match-20261029.md). The two explicit active subtypes write red first, while the default writes it last. The scale loads retain their six relocation sites and all three distinct symbols.

Five guards remain at offsets 0x04 through 0x14. IDO compares the original subtype with 15 and subtracts 15 in the delay slot. Retail subtracts first, branches on zero and loads the flags only in the taken delay slot. The other 48 words match directly. No instructions are inserted or omitted. This remains a guarded function.

## Verification

Run python3 -B scripts/verify-game-subtype-appearance.py under WSL. The verifier adds symbol size metadata only to a temporary assembly copy and compares it to production, the five checked substitutions, the ELF and retail at ROM offset 0x1B76C4.

- 61,440 guest cases exercised all subtypes, output aliases, flags, float patterns and both stack phases. The duplicate flag load at 0x1518A270 is unreachable and checked statically.
- The suite also checked scale aliases, rebased symbols, access faults and 1,024 caller windows from func_1518A094. The windows assume the earlier parent gates passed.
- Native SDK32 UBSan checked 92,160 cases and eight negative controls per profile at -O0, -O2 and -O3. No hardware or gameplay testing was performed.

The private padded object and independently linked ELF matched the baseline byte for byte. Focused production Make preserved all 1,475 object hashes, ELF, map, decompressed image and progress CSV. Existing duplicate Make recipe warnings remain.

All 5,919 linked functions match without drift. The audit retained 132 assembly slots. The full 67,108,864-byte US ROM matched SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a. The 90,245 remaining guards cover 1,079 Game, 57 Init and one Debugger function.
