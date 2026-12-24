# Packed scalers match directly in C - 2026-12-24

The shared caller `func_1516F94C` passes the same byte pointer and unsigned scale to `func_1516F8EC` and `func_1516F91C`. They read signed big-endian values at +0x26 and +0x28 respectively, multiply by the scale, then store product bits 8 through 23. The separate calls in `func_151707E0` can scale each field independently.

Multiplying the signed high byte by 256 avoids shifting a negative value left. Separating the low-byte addition, product, shift and masked store lets IDO emit all 12 words of each leaf without the six register corrections per leaf. Neither leaf has relocations.

## Verification

- Run `python3 -B scripts/verify-packed-scalers.py` with Unicorn installed. It checks raw IDO output against the ELF and ROM, verifies direct calls to all three functions and tests both leaves and the shared caller on an unaligned record in 1,440 guest cases.
- Each native 32-bit profile (-O0, -O2 and -O3 with UBSan traps) exercised 65,536 inputs across 13 factors. Both the wrong shift and wrong source byte failed as expected.
- The private padded object matched production. Make rebuilt only the affected C unit. All 1,475 object hashes, the linked ELF, map, extracted binary, progress files and 189,088 protected Game data bytes remained unchanged. A follow-up dry run was current.
- All 541 original slots were verified with 136 retained assembly slots. The 5,915 linked C functions remain exact. The 67,108,864-byte US ROM passed direct comparison and SHA-1 `4cbadd3c4e0729dec46af64ad018050eada4f47a`. There are 97,492 word guards across 1,756 functions and 4,159 guard-free functions (70.31% of 5,915).
