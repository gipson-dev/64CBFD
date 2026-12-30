# Game projectile lifetime scheduling

[advanceProjectileLifetime](../../conker/src/game/generated_1ED0F0.c#L615)
(`func_151C1180`) is slot 10 of the actor lifetime callback table
`D_800898B0`. The dispatcher checks the return value to decide
whether to expire the actor. [Note 3636](3636-game-projectile-lifetime-20261222.md)
describes the original guarded recovery.

The jump to the next label inside the nonzero-length branch keeps
trace arguments out of the zero-length path during IDO scheduling.
The compiler now emits all 252 words with the original 232-byte frame
and 21 relocation sites. This removes the exit displacement correction,
18 trace scheduling rows and the three insertions within those rows.

Only the attachment pointer uses a different register. At offsets
0x2D8 and 0x360, change the load destination from v0 to v1. At 0x364,
0x370, 0x388 and 0x3A0, change the corresponding branch and address
operands. The follower still uses v0. The six offsets moved forward
12 bytes because the raw code now includes the three missing words.

Run `python3 scripts/verify-projectile-lifetime.py` after building.
The [verifier](../../scripts/verify-projectile-lifetime.py) recompiles
the owner using Make's IDO command and independently predicts the six
register fields, checks every other byte and binding, and compares the
fitted code to the linked slot and retail image. The padder rejected
each of six individually corrupted guard inputs.

The privately bound raw routine and retail agreed in 2,304 paired
MIPS cases covering the optional callback, trace, expiration, timer
and attachment combinations. The native harness used the current
filter and effect structure addresses. It passed 4,608 calls across
-O0 and -O2 and rejected ten mutations across those profiles. These
tests use controlled helper calls. Gameplay was not exercised.

The 24 neighboring functions retained their raw code and bindings.
All 1,475 production object hashes, the linked ELF, map, extracted
image and progress CSV stayed unchanged. All 5,919 linked matches
remain exact. The 67,108,864-byte US ROM matches SHA-1
`4cbadd3c4e0729dec46af64ad018050eada4f47a`.
