# Game resource slot increments

[initializeResourceSlots](../../conker/src/game_36680.c#L608) advances the 16-byte slot pointer before the four-byte dimensions offset. Only words 76 and 77 changed. The 104-byte frame and all 11 raw relocation sites were preserved. A separate 52-guard variant moved the address clear after the state clear, changing observable store order, so it was rejected.

## Verification

- Run `python3 scripts/verify-resource-slot-initializer.py` in the US build environment to check all 92 words, 55 guards, the startup call and 32 ordered memory comparisons.
- Private MIPS tests visited every instruction across 384 normal cases and 150 zero-divisor cases. Both output stores preceded BREAK 7. The raw and retail versions agreed on 3,766 fault prefixes. The 84-word retail caller passed 256 fixtures with three return-register values on each version. Larger startup helpers were modeled.
- Native 32-bit O0, O2 and O3 builds passed 384 cases each and detected ten negative controls. Zero divisors were excluded from native C. A separate test linked the actual variadic loader definition for 17 cases and rejected an incompatible parameter type. The lower lookup was simulated.
- Sixteen GNU link rebases passed. All 81 neighboring functions and all 1,475 fitted objects stayed unchanged. Independent and production ELF files agreed byte for byte.
- The recount confirmed 5,919 converted matches with zero drift. The complete 67,108,864-byte US ROM retained SHA-1 `4cbadd3c4e0729dec46af64ad018050eada4f47a`.
