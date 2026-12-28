# Game bone and owner direct matches - 2026-12-28

- [clearMaskedBoneMatrixBases](../../conker/src/game/generated_61490.c#L222) (func_15034728) initializes the row before computing the bone address and computes its byte offset separately. This preserves the live mask reload and clears only three floats per row. All 48 words match with a 32-byte frame and one call. Removed 18 guards.
- [updateLinkedOwnerEffect](../../conker/src/game/generated_1BA1D0.c#L2460) (func_151918BC) copies the lifetime before setting the payload flag. The callback retains the saved release decision across the factory call. All 49 words match with a 48-byte frame and two calls. Removed 11 guards including the redundant address calculation.

Both use a second IDO compile with -Wo,-nordstore. Only the named function from each second compile enters the fitted object. Both fitted objects match the preceding build byte for byte.

## Verification

[The regression](../../scripts/verify-bone-and-owner-callbacks.py) compares fresh raw slots and relocations to production and binds the code against the linked ELF and original US image.

- Bone clearing passed 4,320 guest cases, 24 aliases and 36 connected caller and count-provider cases. All 48 words executed. Native 32-bit C passed 16,384 cases per profile at -O0 and -O2. Both intentionally enlarged write ranges failed.
- The effect passed 1,572 guest cases, 144 dispatcher cases and 72 factory cases. The redundant identity load is unreachable. Native 32-bit C passed 262,144 cases per profile at -O0, -O2 and -O3 with nine negative controls. These checks cover bounded callbacks, not gameplay or hardware.
- All 1,475 production object hashes, the independently predicted and actual ELF including 20,292 symbols, map, binary and progress CSV stayed identical. Pre-existing duplicate Make recipe warnings remain.
- All 5,919 linked functions match without drift. The assembly audit retained 132 entries. The 67,108,864-byte US ROM verified against SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a.

4,972 of 5,919 functions (84.00%) are guard-free. The remaining 82,120 rows cover 947 functions (891 Game, 55 Init and one Debugger). The Init listener query from Note 4664 remains a private trial.
