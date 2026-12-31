# Camera-facing ribbon wrap checks ? 2026-12-31

[drawCameraFacingRingRibbon](../../conker/src/game/generated_1D0840.c#L345)
(func_151A3BE4) tests the signed index explicitly when wrapping the
initial head and advancing the draw loop. The previous-sample check
uses the equivalent direct comparison. All three tests still wrap
negative indices to capacity minus one.

Compared with [Note 5212](5212-game-camera-ribbon-20261231.md),
IDO emits 406 of 619 words directly, up from 376. The combined change
recovers 31 words and adds one guard at word 187, the signed lifetime
load. It needs 213 guards. All 142 changed raw instructions differ only
in the t5 through t9 register fields. The operation, immediates, memory
offsets and relocation sites stayed fixed.

## Verification

- The 296-byte frame, 14 bindings, 22 neighboring functions and data
  sections are intact. The fitted object matches the baseline.
- The [camera ribbon check](../../scripts/verify-camera-ribbon.py)
  verifies the guard rows and raw digest. Nine proof stages and the
  composed control-flow check passed. A private negative test rejected
  12 instruction mutations, including a change to the lifetime load.
- Guest replays ran 1,052 cases per stream and covered 618 words without
  floating-point order differences. Connected dispatcher and allocator
  tests passed 2,048 cases per stream across both buffer pages. Native
  tests passed 992 cases each at -O0 and -O2 and detected 13 mutations.
  Graphics helpers are modeled. No live rendering or hardware test ran.
- Production Make preserved all 1,475 object hashes, ELF, map, binary
  and progress CSV. All 5,919 converted functions match without drift.
  Native names, guard counts, Debugger floating-point and assembly
  retention checks passed.
- scripts/verify-us-rom.py verified 67,108,864 bytes with SHA-1
  `4cbadd3c4e0729dec46af64ad018050eada4f47a`.

Game has 4,503 guard-free functions and 743 guarded functions,
with 58,954 modifying guards and 2,673 checks. The project has 5,129
guard-free functions and 790 guarded functions, with 65,598 modifying
guards and 2,704 checks. No assembly classification changed.
