# Game wave surface literals

[updateWaveSurface](../../conker/src/game/wave_surface.c#L36) (func_1511CB44) now compiles in its own translation unit. The 532-word routine retains its 168-byte frame and all 31 relocation sites. The compiler emits 0.81f and 12000.0f together at offsets 0 and 4. Binding this pool at D_800A3200 lets the second load reach D_800A3204 through its original addend. All four HI16/LO16 guard rows from [Note 4535](4535-game-wave-surface-20261227.md) are gone.

## Neighboring code

Removing eight bytes from the original compact pool moves the fourteen-entry jump table for func_1511E780 from 0x12C to 0x124. Its existing check at +0x174 now expects that compact offset. All fourteen targets retained their function-relative offsets. The fitted table binding remains jtbl_800A331C_game. The other 83 assembled functions in generated_142560 retained their bytes and relocations.

## Verification

The [regression](../../scripts/verify-wave-surface.py) recompiles the companion with the Make flags and compares the complete raw payload and relocations with the installed object. The [tools change](https://github.com/gipson-dev/64CBFD-Tools/commit/d8057af3154d31fee08790d2933c626b8a7d1917) checks both legacy and standalone builds.

- Both original dispatch sites participated in 1,248 paired MIPS cases. The allocation mutation was rejected. Native checks passed at -O0 and -O2. Gameplay and hardware were not tested.
- Separate corruptions of either constant failed the build-time pool check. The linked routine matched all 2,128 retail bytes.
- The focused build compiled generated_142560, scene_sound and wave_surface. Only the expected owner changed among 1,475 object hashes. The production ELF matched both the private prediction and the previous ELF byte for byte. The map, binary and progress CSV stayed identical.

Existing duplicate Make recipe warnings remain. All 5,919 linked C functions match with zero drift. The audit retained 132 assembly entries. The reconstructed 67,108,864-byte US ROM matched SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a.

85,933 guard rows remain across 970 Game, 57 Init and one Debugger function. Direct matches total 4,276 Game, 435 Init and 180 Debugger.
