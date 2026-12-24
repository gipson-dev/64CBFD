# Random effect router matches directly in C - 2026-12-24

The random effect router `func_151AE890` matches all 61 words after nine normal relocations. Assigning the simple effect flag to a local before calling `func_151AEAB4` sequences the second random draw before the actor byte read. IDO now places the initial flag value before the actor pointer load at offsets 0x64 and 0x68. Both guards from [Note 2007](2007-game-random-effect-router-guarded-match-20261102.md) are gone.

## Verification

- Run `python3 -B scripts/verify-random-effect-router.py`. The raw IDO body matches the linked ELF and retail bytes. The callback registration at ROM 0x22E548 and both thresholds at 0x800A9D84 and 0x800A9D88 were checked against the protected data.
- Guest tests passed 240 synthetic cases and 224 cases using retail thresholds, including adjacent single-precision values, signed zero and NaNs. Random draws and constructor calls were simulated.
- Native 32-bit tests exercised 14,336 cases at each of -O0, -O2 and -O3 with UBSan traps. The simulated second draw changes the actor byte to detect stale reads. Both incorrect comparison variants failed.
- The private padded object matched production. Make ran both compiler profiles for generated_1D92F0.c, including the separate profile for func_151AECA0. All 1,475 object hashes, the linked ELF, map, extracted binary, progress files and 189,088 protected Game data bytes remained unchanged. A follow-up dry run was current.
- All 541 original slots were verified with 136 retained assembly slots. The 5,915 linked C functions remain exact. The 67,108,864-byte US ROM passed direct comparison and SHA-1 `4cbadd3c4e0729dec46af64ad018050eada4f47a`. There are 97,446 word guards across 1,751 functions and 4,164 guard-free functions (70.40% of 5,915).
