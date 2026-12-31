# Init distance volume - 2026-12-31

[updateChannel62DistanceVolume](../../conker/src/init_B1B0.c#L647)
(func_1000C7E8) emits 63 of 83 words directly, up from 61. An IDO-only
label before the distance calculation keeps Z in a floating-point register
across the state checks. IDO uses f12 where retail uses f14. The remaining
20 guards cover register selection, scheduling and the clamp branches.

The [verifier](../../scripts/verify-spatial-volume.py) checks all 11
relocations, the callback pointer at ROM offset 0x2B45C and the linked
slot. Raw IDO, retail and 32-bit native builds at -O0, -O2 and -O3
each passed 1,728 cases. The other 49 raw functions and the data and
literal sections stayed unchanged. Gameplay and hardware were not tested.

Production preserved all 1,475 object hashes, ELF, map, binary and
progress CSV. All 5,919 linked functions match without address drift.
The ledger contains 66,260 modifying rows and 2,704 checks. The US ROM
matched all 67,108,864 bytes and SHA-1
`4cbadd3c4e0729dec46af64ad018050eada4f47a`.

## Follow-up for func_1000CEAC

Retail word 61 uses sra by five to decode a message. Raw IDO uses srl.
The results differ for messages with bit 31 set. Check queue producers
and exercise high-bit inputs before adopting a signed decode. Retail
loads s0 from sp+0x8C at word 46 before any observed store to that slot.
Selectors 0 and 1 initialize the period at word 63. Check whether another
selector can consume the period first. A private signed-shift probe with
a label before the first timer subtraction needed 225 of 275 guards,
down from 230. This routine remains unchanged and receives no credit.
