# Game projectile trace stack

[launchTracedProjectile](../../conker/src/game/generated_1ED0F0.c#L406)
names `func_151C0698`. See [Note 3981](3981-game-projectile-launch-20261224.md)
for the two action callers and the IDO random argument evaluation order.

Pass a named trace direction into `func_151C196C`. The alternate aim path
passes NULL for the ordinary direction and supplies the alternate origin
and direction as before. The normal path uses the actor direction. Declaring
the pointer beside the created object shifts 54 stack operands down four
bytes. Of those, 45 now match directly and nine still need scheduling guards.

The [projectile verifier](../../scripts/verify-151c0698-projectile.py)
reverses those 54 offsets and checks the previous 665-word IDO digest.
All 66 relocation sites and the 776-byte frame are unchanged. The remaining
98 rows include two omissions and six insertions for the 669-word retail slot.

All 768 unpatched MIPS comparisons passed, 256 direct and 256 through each
of the calls at 0x150701A0 and 0x150704CC. The private SDK32 fixture passed
four paths at both -O0 and -O2 and caught both the flag and threshold
mutations. Helpers used controlled responses. No gameplay test was run.

The private object and ELF matched production. The focused Make rebuild
preserved 1,475 object hashes, map, binary, ELF and progress. The US ROM
matched all 67,108,864 bytes with SHA-1
`4cbadd3c4e0729dec46af64ad018050eada4f47a`.
