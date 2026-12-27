# Game camera radius follow

[updateCameraRadiusFollow](../../conker/src/game/generated_156160.c#L341) (`func_15129934`) now emits all 190 executable words and 18 relocations directly. The 191st word is alignment. Both frame guards from [Note 3206](3206-game-camera-radius-follow-match-20261217.md) are removed.

## Frame recovery

The squared differences use side-effect-free camera fields. The X and Y terms are still summed together before adding Z. Writing the expression with Z first and X last lets IDO schedule the retail loads without three explicit delta locals. Declaring distance before the direction vector and separating the first store in each chain of final scale assignments reduces the frame from 128 to 120 bytes. The direction vector stays at SP+0x68 and the surface result at SP+0x58.

## Verification

- [Regression](../../scripts/verify-camera-radius-follow.py) checks the mode 0x40 call and delay slot at 0x1512843C, absence of guards, direct IDO output, bindings, installed object, linked ELF and full retail slot.
- The private guest replay compared retail, compact and padded code across 2,048 cases with modeled helpers. It visited 189 executable words. Word 117 in a likely branch delay slot was not exercised.
- The 32-bit native replay passed the same fixtures at -O0, -O2 and -O3. Six mutations of the radius, clamp, spring parameters, flags and surface fallback were detected. Live camera behavior and hardware remain untested.

Focused Make preserved the complete three-function object, all 1,475 object hashes, ELF, map, binary and progress CSV. Existing duplicate recipe warnings remain. All 5,919 linked C functions match without drift. The assembly audit retained 132 entries. The reconstructed 67,108,864-byte US ROM matched SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a.

86,297 guard rows remain across 987 Game, 57 Init and one Debugger function.
