# Game effect contact - 2026-12-28

[queryEffectFloorAndEmitContact](../../conker/src/game/generated_185560.c#L1208)
(func_1515A78C) now matches all 101 words and 12 relocation sites directly.
This retires all 98 guards and three insertions from
[Note 2665](2665-game-effect-floor-query-byte-match-20261123.md).

Declaring the phase pointer first and scoping the selector to contact
submission places the result byte at sp+0x4B and the point at sp+0x3C
in the retail 80-byte frame. Using target address arithmetic keeps the
phase payload at record + 0xA8 live. Reading its rate directly and putting
the sentinel first restores the comparison order and return paths.

The compact routine grew from 392 to 404 bytes. The next three functions
moved by 12 bytes within the raw object, consuming the final alignment
space. All 35 neighboring bodies retained their bytes and relative bindings.
The pool checker accepted both profiles and rejected a one-byte mutation.

## Verification

The [installed verifier](../../scripts/verify-effect-contact.py) checks
fresh IDO output, fitted object, linked ELF and US image. It passed 804
guest cases per stream, 137 fault-prefix comparisons and 32 dispatcher
cases. The two unreachable duplicate loads at words 19 and 55 still match.
The SDK32 suite passed 804 cases per profile at O0, O2 and O3 with UBSan
and strict aliasing. All 14 negative controls reached a comparison failure.
The historical source passed its native suite as well. External services
were modeled. The dispatcher check covers a 17-word window.

The adjacent random lifetime effect suite passed. Independent fitting and
linking reproduced the previous object and ELF. Production verified 1,475
objects, 20,292 symbols, 842 native names, 132 retained assembly entries and
5,919 linked matches. The complete 67,108,864-byte US ROM matches SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a.
