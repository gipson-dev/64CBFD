# Game owner descriptor preset

[submitOwnerDescriptorPreset](../../conker/src/game/generated_1D0840.c#L534) (func_151A4590) now emits 33 of 42 words directly. Clearing Z before X and Y lets IDO place the X and Y stores at offsets +0x80 and +0x84. The remaining nine scheduling guards keep the same offsets. The expected store at +0x7C now writes Z. All three relocations, the 72-byte frame, the selector read and the two volatile owner reads remain unchanged.

## Verification

- The [schedule check](../../scripts/verify-150c01dc-impact.py) checks both sides of the remaining guards, excludes the two recovered offsets and compares the bound object against US Game text.
- The [owner preset regression](../../scripts/verify-owner-preset.py) compares raw IDO, padded and retail behavior in 1,024 modeled cases covering every variant byte, null and disjoint owners, two stack phases and all 42 instructions. It checks the linked caller against retail through the call delay slot and exercises 64 original constructor cases with modeled services.
- Native 32-bit C passed 4,096 cases per profile at -O0, -O2 and -O3. Nine incorrect variants were detected. The private stack alias limitations in [Note 4487](4487-game-owner-preset-schedule-20261227.md) still apply. This check does not cover arbitrary aliasing, matrix construction, general FCSR behavior, hardware or gameplay.
- All 1,475 production object hashes, ELF bytes and 20,292 symbols, map, binary and progress CSV stayed identical. The assembly audit retained 132 entries. All 5,919 linked functions match with zero drift. The 67,108,864-byte US ROM matched SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a. Existing duplicate Make recipe warnings remain.

85,005 guard rows remain across 950 Game, 56 Init and one Debugger function. The compiler-only counts are 4,296 Game, 436 Init and 180 Debugger.
