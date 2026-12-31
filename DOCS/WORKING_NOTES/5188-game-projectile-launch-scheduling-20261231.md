# Game projectile launch scheduling - 2026-12-31

[createAimedProjectile](../../conker/src/game_981E0.c#L753)
(func_1506C460) emits 376 of 643 words directly. Reordering the pitch,
velocity and target declarations changes IDO's register allocation.
The explicit five-projectile test, independent actor field stores and
an IDO-only label after the attachment loop recover more of the retail
schedule. The [previous 288 guards](4981-game-projectile-state-registers-20261229.md)
fall to 267. The frame remains 256 bytes.

## Verification

The [launch verifier](../../scripts/verify-1506c460-launch.py) checks
each remaining guard, all 95 relocation sites, the fitted code and all
33 table entries against the ELF and retail image. IDO puts the two
tables together. The linked model and effect tables start at 0x80099C4C
and 0x80099C98 respectively.

The verifier checks six call sites and compares snapshots of 26 actors
and modeled calls in 984 cases per stream for retail, raw IDO and the
production image. The private SDK32 replay reproduced 797,384 bytes
from 982 direct cases at -O0, -O2 and -O3. Each profile detected both
a changed reuse threshold and a changed target height. Allocation and
targeting were modeled. No live gameplay or hardware test was run.

The other 325 raw functions and read-only data were unchanged.
Production preserved all 1,475 object hashes, ELF, map, binary and
progress CSV. All 5,919 linked functions match without drift. The ledger
contains 66,469 modifying rows and 2,704 checks. The 67,108,864-byte
US ROM matched SHA-1 `4cbadd3c4e0729dec46af64ad018050eada4f47a`.
