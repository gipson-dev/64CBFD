# Game list sort - 2026-12-28

[sortGridListByKey](../../conker/src/game_169510.c#L1450)
(func_151406AC) now emits all 72 words directly under the existing IDO
O2/g3 profile. The 312-byte frame, two relocation sites and trailing
zero word match retail. All 18 guards from
[Note 1051](1051-game-list-key-sort-match-20261006.md) are retired.

The sorter saves the original successor to advance through the input.
During relinking it uses current->next directly to repair each back link.
Removing the shared temporary restores the original register allocation.
Stopping at an equal key preserves input order. The callback returns the
incoming token and bypasses the table for any nonzero low halfword.

The active path still assumes a nonempty list and nonnegative combined
keys. Retail writes through the head before checking it and can walk past
the dummy on a negative key. The verifier exercises those faults only in
the guest model.

## Verification

Run `PYTHONPATH=. python3 -B scripts/verify-list-sort-direct.py` from the
repository root. Both table pointers, the complete 292-byte linked slot
and the raw compiler output were checked. The behavior tests passed
5,760 list cases, every nonzero bypass halfword and 132,031 native
32-bit cases at -O2. These checks do not cover live gameplay or hardware.

The 58 neighboring definitions retained their raw bytes and bindings under
both compiler profiles. Existing IDO warnings elsewhere in the unit remain.
The native inventory verified 831 names. Independent and production links
preserved the ELF, all 1,475 object hashes, 20,292 symbols, map, binary,
progress CSV and Make plan. All 5,919 linked functions match without drift.
The assembly audit retained 132 entries. The 67,108,864-byte US ROM matched
SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a.
