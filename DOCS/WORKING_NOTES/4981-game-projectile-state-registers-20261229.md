# Game projectile state registers

[createAimedProjectile](../../conker/src/game_981E0.c#L750)
(`func_1506C460`) still counts state 4 across slots 0 through 24 and
reserves slot 25 for fallback. Making the Boolean result explicit
changes IDO register allocation across 250 words. The function retains
its 643 words, 256-byte frame and both switch tables. See
[Note 4862](4862-game-projectile-aim-20261229.md) for the prior schedule.

## Verification

Run `python3 scripts/verify-1506c460-launch.py` after linking.
The verifier now compares production snapshots to retail in addition
to checking raw IDO. It checks six caller sites and 984 launch cases
per stream. All 26 actor records and modeled helper calls matched.
Allocation and targeting use controlled results. No gameplay test ran.

The private native harness matched 797,384 bytes from 982 direct cases
at both O0 and O2. Both profiles detected changes to the actor reuse
threshold and target height.

The raw owner retained its symbols, relocation map and neighboring code.
The padded object and independent ELF matched the baseline. Production
preserved all 1,475 object hashes, ELF, map, binary and progress.
All 5,919 converted functions match without drift. The 845 guarded
functions use 72,006 modifying and 2,851 check-only rows. The
67,108,864-byte US ROM matches SHA-1
`4cbadd3c4e0729dec46af64ad018050eada4f47a`.
