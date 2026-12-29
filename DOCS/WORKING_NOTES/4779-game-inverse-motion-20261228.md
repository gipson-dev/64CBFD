# Game inverse motion - 2026-12-28

[spawnInverseMotionEffect](../../conker/src/game/generated_1D0840.c#L581)
(func_151A4638) now emits all 129 words and ten relocation sites directly.
This removes all 37 guards and one omission from
[Note 2503](2503-game-inverse-motion-effect-constructor-full-recovery-and-guarded-byte-match-20261116.md).

The packet shares one random value across two fields. Assigning secondValue
before the position, computing the velocity factor and then copying secondValue
to firstValue preserves the retail floating-point and store order. The two
volatile casts are gone. The 168-byte frame and the conditional 12-byte
parameter copy are unchanged.

## Verification

The [installed verifier](../../scripts/verify-inverse-motion.py) compares
fresh IDO output, fitted code, linked ELF and the US image. All four streams
passed 2,112 cases each with every word visited and identical floating-point
operation order. The connected factory passed 192 cases per stream and the
64-word caller window passed 576. The parent matches all 261 words. The
allocator was modeled and other factory modes remain outside this test.

Native SDK32 passed 2,112 cases each at O0 and O2. Eight mutations produced
the expected comparison failure. The 22 other raw functions retained their
instructions and relative bindings. Independent fitting and linking reproduced
the previous object and ELF. Production verified 1,475 objects, 20,292 symbols,
843 native names, 132 retained assembly entries and 5,919 linked matches.
The complete 67,108,864-byte US ROM matches SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a.
