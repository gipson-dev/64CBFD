# Init float formatter - 2026-12-31

[formatInitFloatingPoint](../../conker/src/init_1420.c#L54)
(func_10001550) now emits 221 of 296 words with their original
relocations, up from 193. An IDO-only label before the assignment
to one restores the 216-byte frame from 224 bytes. The format byte
still uses a different register and stack layout. The 75 remaining
guards cover 73 word differences and two relocation-only differences.

The [verifier](../../scripts/verify-init-float-formatter.py) checks
the frame, all 14 relocations, the caller at 0x10002BF0 and the
linked slot. Raw IDO and retail agreed on 2,040 cases. The 32-bit
native harness passed the same cases at -O0, -O2 and -O3.
The other six raw functions and the data and literal sections
were unchanged. Gameplay and hardware were not tested.

Production preserved all 1,475 object hashes, ELF, map, binary and
progress CSV. All 5,919 linked functions match without address drift.
The ledger contains 66,262 modifying rows and 2,704 checks. The US ROM
matched all 67,108,864 bytes and SHA-1
`4cbadd3c4e0729dec46af64ad018050eada4f47a`.
