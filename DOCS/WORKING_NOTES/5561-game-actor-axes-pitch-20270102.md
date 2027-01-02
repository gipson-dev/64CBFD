# Actor axes pitch reload

The forward helper in `func_15145740` (`buildActorAxes`) is followed
by a pitch reload even when the caller requested only the forward vector.
Reading the volatile pitch into the axis angle before testing the optional
up vector reproduces the load, branch and delay slot. The same local later
holds the offset pitch for the third vector.

The raw 140-word routine changed only at +0x114, +0x118 and +0x11c.
The early inserted distance word shifts these instructions four bytes in
the 141-word retail slot. All 13 relocation sites were preserved. The
fitted object, linked ELF, binary, map and progress were unchanged.
50 replacements and one insertion remain. The function receives no new
guard-free credit.

Run `python3 -B scripts/verify-15145740-axes.py --check-installed` after
a US build. The verifier checks the raw schedule against the fitted slot,
absence of these three guards and raw execution against retail output.
The private compact and fitted objects each passed 660 cases using the
11 caller configurations in [Note 3922](3922-game-actor-axes-20261223.md).
The 32-bit native harness passed 660 cases each at -O0, -O2 and -O3.
Maximum absolute deviation was 0.000428 or less. Both pitch mutations
exceeded the 0.003 tolerance on each profile. No full caller or gameplay
execution is claimed.

A separate volatile-local screen found no direct matches among the four
shortlisted Game routines. In the axes routine, removing the horizontal
qualifier reduced the positional difference count but enlarged the frame
and disrupted the saved registers. That change was discarded.

Overall, 5,233 functions remain direct and 686 guarded. The ledger drops
from 64,797 to 64,794 rows.
