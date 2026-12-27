# Radial effect packet stores

[emitRadialEffectAndResetTimer](../../conker/src/game_EF410.c#L504) (func_150C29F0) now emits 130 of 132 instructions directly. Placing the two constant code assignments on one source line allows IDO to schedule the halfword stores in retail order at +0x6C and +0x70. Splitting the line reverses those independent stores with this compiler profile. Both guards were removed.

## Remaining differences

The 136-byte frame and all 25 relocation sites match. The position pointer still spills and reloads at SP+0x84 instead of SP+0x20 at +0x9C and +0xD0. Moving the pointer declaration behind the direction and radius locals reached SP+0x24 but displaced the angle and floating-point homes. An extra local grew the frame to 144 bytes. Keep the two pointer guards until a candidate reproduces the other homes as well. No compiler-only function credit was added.

## Verification

Run PYTHONPATH=. python3 -B scripts/verify-game-radial-effect-guards.py from the repository root under WSL. The verifier requires precisely the two remaining differences and compares the fitted function with the linked ELF and US image.

- Retail, raw and fitted streams passed 512 finite cases and 114 exceptional cases each. Retail and fitted streams agreed at 195 access boundaries. The D_8008A4C0[5] dispatcher window passed 32 cases.
- Native SDK32 builds passed 512 cases and rejected eight mutations each at -O0, -O2 and -O3 with UBSan. These checks cover the 69 defined bytes of the packet. They exclude three padding bytes and raw private stack identity.
- The private link and targeted production rebuild preserved the ELF, map, progress CSV, decompressed image and all 1,475 object hashes. All 5,919 linked C functions match without drift. The assembly inventory retained 132 slots. The 67,108,864-byte US ROM matched SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a. Existing Make recipe warnings remain. No live gameplay or hardware tests ran.

88,844 guard rows remain across 1,051 Game functions, 57 Init functions and one Debugger function.
