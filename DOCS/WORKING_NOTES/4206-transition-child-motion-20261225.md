# Transition child motion

`updateTransitionChildMotion` (`func_150CFC60`) now emits all 48 words and six relocations without the ten guards from [Note 1486](1486-transition-child-motion-guarded-match-20261017.md). Updating the velocity field in place lets IDO keep the incoming velocity and acceleration in retail registers. The addition now also selects the retail operand order when both inputs are NaNs.

## Verification

- `scripts/verify-transition-child-motion.py` checks the unpadded IDO slot, linked Game text and data, and kind-13 table entry. Retail and linked MIPS each passed 389 motion cases and 16 callback-window cases. These include the two distinct NaN payloads that distinguished the previous raw build, clock aliases, floor crossings and equality.
- The SDK32 harness passed 360 cases at each of -O0, -O2 and -O3, plus two 360-case linker alias sets at -O0. Optimized native builds with a global clock overlapping a record remain outside the supported contract described in Note 1486. Gameplay was not tested.
- Both owner compiler recipes ran. The private padded object, all 1,475 production object hashes, ELF, map, extracted image and progress rows were unchanged. The retention audit preserved 132 assembly slots. All 5,919 linked C functions match. The independent 67,108,864-byte US ROM rebuild matched SHA-1 `4cbadd3c4e0729dec46af64ad018050eada4f47a`.

Game reaches 3,953 of 5,246 direct matches. Across all sections 4,552 of 5,919 (76.90%) match without word guards. The other 1,367 C functions use 93,794 guard rows.
