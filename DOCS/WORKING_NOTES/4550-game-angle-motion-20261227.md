# Game angle motion

[updateCommandedAngleMotion](../../conker/src/game/angle_motion.c#L30) (func_1511E780) now emits its own 14-entry switch table. The compiler uses offset zero in the dedicated object and the build binds that pool to jtbl_800A331C_game. This retires the two HI16/LO16 guards at +0x16C and +0x174. The callback registration remains at ROM 0x22DA8C. See [Note 3398](3398-game-angle-motion-match-20261219.md) for the command, sound and rotation behavior.

## Remaining register difference

302 of 308 instructions now match directly after normal relocation. The 48-byte frame and all 29 relocation sites match. The mode load, shift, copy, index calculation and two bounds checks still use v0 in place of v1. The six register corrections at +0xFC, +0x118, +0x11C, +0x124, +0x154 and +0x164 remain active. No compiler-only function credit was added.

## Verification

- The [build check](../../scripts/verify_angle_table.py) verifies all fourteen destinations against the US image and the associated relocation types. Changing each destination independently caused rejection in all fourteen trials.
- The [regression](../../scripts/verify-angle-motion.py) checks the 136-byte actor state and helper calls in 1,536 cases each for raw and fitted MIPS and for native SDK32 at -O0 and -O2 with UBSan. Sine, random draws and sound submission are modeled. Gameplay and hardware were not tested.
- The main unit and scene sound, wave surface and angle motion companions were rebuilt. All 84 fitted functions retained the same instructions and relocation targets. Only relocation and symbol metadata changed in the owner object. The other 1,474 objects kept their hashes. The production ELF matched the independently linked candidate and the prior ELF byte for byte. The map, binary and progress CSV stayed identical.

Existing duplicate Make recipe warnings remain. All 5,919 linked C functions match with zero drift. The audit retained 132 assembly entries. The reconstructed 67,108,864-byte US ROM matched SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a.

85,931 guard rows remain across 970 Game, 57 Init and one Debugger function. Direct matches total 4,276 Game, 435 Init and 180 Debugger.
