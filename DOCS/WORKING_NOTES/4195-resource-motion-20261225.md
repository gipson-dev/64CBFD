# Resource motion integration

The unguarded count advanced to 4,535 of 5,919 (76.62%). The remaining 94,210 guard rows cover 1,384 C functions.

| Function | Raw words | Relocations | Removed | Native name |
| --- | ---: | ---: | ---: | --- |
| func_15157AA8 | 184 | 10 | 16 | integrateResourceMotion |

This supersedes the sixteen guards in [Note 2320](2320-game-resource-motion-callback-guarded-match-20261112.md). Direct access through ResourceMotionView removes a pointer local. Declaring the velocity snapshot immediately after the parameters pointer places it at sp+0x20 in the original 48-byte frame. Updating vertical velocity before capturing the acceleration for position integration recovers the floating-point schedule. The native name describes both the position and angle updates.

scripts/verify-resource-motion.py checks the compiler output and exercises func_151572D0 through slot zero of D_8008AD90 at ROM 0x22F850. All 7,488 finite cases on each image passed against the independent reference, visiting all 184 callback words. The linked-object update is modeled. scripts/verify-native-resource-motion.py checks 1,728 SDK32 cases and detects five mutations at each of -O0, -O2 and -O3 with UBSan. Guest tick counts run from 0 through 12. Large unsigned counts, hardware floating-point exceptions and live gameplay remain untested.

Private padded objects, all 1,475 production object hashes, linked ELF, map, extracted image and progress rows were unchanged. The assembly inventory and README counts passed. The linked recount returned 5,919 exact C slots. The independent US rebuild matched all 67,108,864 bytes, SHA-1 `4cbadd3c4e0729dec46af64ad018050eada4f47a`.
