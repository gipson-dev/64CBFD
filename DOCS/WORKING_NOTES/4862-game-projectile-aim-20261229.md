# Game projectile aim

[createAimedProjectile](../../conker/src/game_981E0.c#L751)
(func_1506C460) computes the Y displacement before Z for predictive aim.
The 643-word routine retains its 256-byte frame. IDO now matches words
443, 444, 446, 447 and 449 directly. The guard count falls from 305 to
300 with no new offsets. See [the original constructor recovery](3929-game-projectile-constructor-20261223.md).

Run `python3 scripts/verify-1506c460-launch.py` after linking. The verifier
now compiles the owner and binds both raw switch tables for the emulator.
It checks six retail call sites and runs 984 cases against retail, raw IDO
and production. The raw and retail runs agree on all 26 actor records
and modeled helper call sequences. The private native harness compared
797,384 bytes across 982 direct cases at each of -O0 and -O2 and rejected
both reuse and height mutations. Helpers including allocation and target
search are modeled.

The private object and ELF matched the baseline. Production Make preserved
all 1,475 object hashes, the ELF, map, linked binary and progress CSV.
All 5,919 converted routines match. The independent US ROM check passed
with SHA-1 `4cbadd3c4e0729dec46af64ad018050eada4f47a`.
The assembly retention audit and Debugger float regression also passed.
No host-port or gameplay change was tested.
