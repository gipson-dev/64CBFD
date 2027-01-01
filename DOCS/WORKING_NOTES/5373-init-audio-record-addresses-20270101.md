# Init audio record addresses

In cleanAndDispatchAudioRecords (func_1000E17C), placing the first
record pointer assignment and do-loop header on one line lets IDO
finish the end address at 0x30 and the start address at 0x38. The
definition table now resolves at 0x34 with one register adjustment.
The verifier pins both recovered low halves in raw and fitted code.

The 94-word routine retains 18 guards, including four relocation-only
changes. Its 15 binding positions and the fitted object were checked
through the production assembly processor and compiler. A separate
192-variant mask and constant trial did not improve that result.
A Game expression line-break screen reproduced 91 of 96 control
counts and found no improvement among those 91 routines.

Both guest streams exercised all 94 words in 120 cases each. The
native checks covered 16 flag combinations and three negative controls
per profile at -O0, -O2 and -O3. Services were modeled. Audio playback
was not tested. The private ELF and code image matched production.
Targeted Make preserved 1,475 object hashes, ELF, map, binary and
progress CSV. All 5,919 linked functions match. The 67,108,864-byte
US ROM retains SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a.

Init has 6,261 guard rows. The US ledger has 66,820 rows.
Guard-free C remains 5,164 / 5,919 (87.24%).
Private evidence is in conker/build/asm-5378-private.
