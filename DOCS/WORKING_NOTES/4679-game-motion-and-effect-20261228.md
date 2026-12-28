# Game damped motion and attached effect - 2026-12-28

[integrateDampedActorMotion](../../conker/src/game/generated_176A00.c#L434) (func_1514A4EC) now uses struct17 for position and velocity. The adjacent 12-byte snapshot and position fields are disjoint. Copying the vector before applying damping and keeping each live timestep read emits 42 words and two relocations directly. This removes seven guards from [Note 1669](1669-damped-motion-snapshot-match-20261022.md).

[advanceAttachedEffect](../../conker/src/game/generated_108E90.c#L76) (func_150DB9E0) explicitly masks the channel for the two word-sized preset calls. Initializing four independent halfwords before the next coefficient load recovers the original schedule. All 160 words and 25 relocations match directly, removing seven guards from [Note 2716](2716-game-effect-transition-match-20261126.md).

## Verification

- [The regression](../../scripts/verify-motion-and-effect.py) checks the raw IDO and fitted slots, linked instructions, caller windows, callback pointer and nine effect coefficients. The original motion model passed 2,304 guest cases including timestep aliases and ten separate callback cases. The effect model passed 640 guest cases and 576 bounded caller cases. Effect helpers use modeled side effects.
- Native 32-bit builds passed 96 motion and 4,096 effect cases per profile at -O0, -O2 and -O3 with UBSan traps. The suite rejected seven altered motion implementations and eight altered effects. Motion uses the existing no-strict-aliasing harness. No gameplay or hardware tests ran.
- The tools checker accepts both the previous and direct motion SHA-256 values with unchanged relocations. Recompiling the previous owner confirmed the other 35 raw functions and the literal pool were unchanged. Separate corruptions of the motion body and the pool both failed verification.
- The independently predicted object and ELF were identical to production. All 1,475 object hashes, 20,292 ELF symbols, map, binary and progress CSV stayed unchanged. Existing duplicate Make recipe warnings remain.
- All 5,919 linked functions match without drift and the inventory retained 132 assembly entries. The 67,108,864-byte US ROM verified against SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a.
