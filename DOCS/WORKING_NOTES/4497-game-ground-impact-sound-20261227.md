# Game ground impact sound

[probeGroundAndPlayImpactSound](../../conker/src/game/generated_1D92F0.c#L1085) (func_151AE6B0) compiles directly to 64 retail words with five relocations. This removes all 11 guards from [Note 2040](2040-game-owner-height-sound-probe-guarded-match-20261103.md).

The callback keeps the captured actor across both helper calls. Declaring the actor before the position vector restores its spill at sp+0x3C. Scoping the 300-unit depth to the probe recovers the opening load schedule, as in [Note 4254](4254-game-effect-scheduling-20261226.md). This variant still uses D_800A9D70, submits effect 5 with the owner's post-query metadata and plays sound 0x5208 only on a hit.

## Verification

- Run `python3 -B scripts/verify-ground-impact-sound.py` from the repository root after building. It checks the callback at ROM 0x22FAE8, threshold, absence of guards, raw bound words, linked slot and US reference.
- Both private and installed checks passed 1,728 guest cases covering the 63 reachable words. The duplicate low-route load at +0x58 is unreachable. Native 32-bit builds at -O0, -O2 and -O3 passed 864 cases each. Eleven deliberate changes failed at -O2.
- The entire 33-function object matched before installation. Focused Make retained all 1,475 object hashes and the ELF, map, binary and progress CSV. Existing duplicate recipe warnings remain. No live gameplay was tested.
- All 5,919 linked C functions match without drift. The audit retained 132 assembly slots. The 67,108,864-byte US ROM matched SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a.

87,811 guard rows remain across 1,016 Game, 57 Init and one Debugger function.
