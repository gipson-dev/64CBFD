# Game menu selection reset loop

Moving the index initialization into the for header in func_15007778
lets IDO schedule offsets 0x44 and 0x48 directly. The indirect buffer
pointer still reloads on all 27 iterations. Twelve guards remain for
the second cursor and the signed byte sentinel stores.

The regression checks the remaining offsets and injects the padding
mutation before the loop. It passed 512 guest cases, alias and fault
checks, and 3,072 caller cases including 24 calls to the reset routine.
Each native profile (-O0, -O2, -O3) passed 256 cases and detected eight
mutations. No gameplay test was run.

The private object, ELF and code image matched production. Targeted
Make preserved all 1,475 object hashes, ELF, map, binary and progress
CSV. All 5,919 linked functions match. The 67,108,864-byte US ROM
retains SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a.

Game has 4,537 guard-free functions and 60,537 guard rows.
The US ledger has 66,798 rows. Guard-free C remains at 5,166 / 5,919
(87.28%). Private evidence is in conker/build/asm-5383-private.
