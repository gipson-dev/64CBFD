# Game alternate rotation matrix direct match - 2026-12-28

[buildAlternateRotationMatrix](../../conker/src/game/alternate_rotation.c#L6) (func_15187D6C) now emits all 83 words directly. The degree-to-radian literal restores the opening load schedule. Declaring sz before sy places the saved sine of Z at sp + 0x3C. This removes the ten guards from [Note 2322](2322-game-rotation-matrix-guarded-match-20261112.md) and keeps the 72-byte frame.

The additional compilation unit isolates the literal from the existing D_800A7354 pool. Make checks the 0x3C8EFA35 bits and the HI16/LO16 sites at +12 and +28 before binding to D_8008D578. This costs one additional compiler invocation on an owner rebuild. All 31 neighboring functions retained their instructions and relocation bindings.

## Verification

Run [verify-alternate-rotation.py](../../scripts/verify-alternate-rotation.py) in WSL after building the US image.

- Fresh IDO code and nine bindings match the fitted body after resolving the pool name. The full 85-word slot including two alignment words, the caller window and the constant match the US image.
- Guest testing reached all 83 instructions over 686 finite-angle cases. The connected caller window passed 250 cases through the call to the following matrix-combination helper. Native SDK32 testing passed 343 cases and rejected five mutations at each of -O0, -O2 and -O3. Trigonometry and identity initialization were modeled. No hardware or gameplay test ran.
- The private fitted object was byte-identical to the previous object. Focused Make preserved all 1,475 production object hashes, the ELF and its 20,292 symbols, map, binary and progress CSV. Existing duplicate Make recipe warnings remain.
- All 5,919 linked C functions matched with zero drift. The assembly audit retained 132 entries. The independent 67,108,864-byte US ROM check passed with SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a.

## Counts

The ledger falls from 83,199 to 83,189 rows across 975 guarded functions (919 Game, 55 Init and one Debugger). Functions without guards rise to 4,327 of 5,246 Game (82.48%) and 4,944 of 5,919 overall (83.53%).
