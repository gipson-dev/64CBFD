# Game route record setup

In func_150870D0, keeping the final cursor store on the line with the
next neighbor call lets IDO emit the correct store at 0x148. The guard
at 0x14C now expects the displaced store. Keeping offset initialization
with the record loop header restores the address relocation at 0x1D4
and the zero initialization at 0x1D8. Splitting these lines again
changes IDO scheduling. The two neighbor fields retain their ordering.

The 160-word routine has 26 relocation sites and 12 remaining guards.
Regression coverage includes the caller, helpers, saved registers,
state comparisons, 1,286 cases per native profile and five native
mutation checks. Replaying the old expected words recovered the
previous raw digest before updating the test fixture. No gameplay test
was run.

The private object, ELF and code image matched production. Targeted
Make preserved all 1,475 object hashes, ELF, map, binary and progress
CSV. All 5,919 linked functions match. The 67,108,864-byte US ROM
retains SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a.

Game has 4,537 guard-free functions and 60,534 guard rows.
The US ledger has 66,795 rows. Guard-free C remains at 5,166 / 5,919
(87.28%). Private evidence is in conker/build/asm-5384-private.
