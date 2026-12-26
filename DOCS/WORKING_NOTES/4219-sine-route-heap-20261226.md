# Byte sine, route lookup and heap tag

A review of 21 guarded slots whose function symbols ended before a zero return delay word found three direct matches. The prior comparisons stopped at the object symbol size. Checking the full retail slot exposed a final word that the original compiled symbol did not own.

| Native name | Retail name | Section | Words | Relocations | Guards removed |
| --- | --- | --- | ---: | ---: | ---: |
| lookupSineByByteAngle | func_15048A40 | Game | 12 | 1 | 7 |
| findRouteNodeByKey | func_15086D48 | Game | 19 | 4 | 6 |
| setHeapBlockTag | func_100043B4 | Init | 22 | 2 | 6 |

The sine wrapper subtracts a quarter turn in a signed local and passes the resulting byte to the cosine table. Phase 192 returns negative zero, which matters for the bit comparison. The route search uses an unsigned byte offset calculation with a signed count comparison. Empty and negative counts skip the table. The first matching key wins.

The allocator stores a tag above the low 24 size bits in the word at header+8. Recovering the block at payload minus 12 bytes explains the pointer adjustment in the delay slot noted in [Note 182](182-init-header-tag-update-match-20260926.md). The update saves and restores the interrupt mask around the read and write.

## Verification

- `scripts/verify-sine-route-heap.py` checks the raw IDO slots and bindings. It executes the retail and linked images separately. Each passed all 256 sine inputs, 1,806 route cases directly and again through the lookup in the route builder, and 1,536 heap cases plus the expired-record path in `func_15044A28`. The interrupt service is modeled and observes both the incoming and updated block words. This does not test hardware interrupts or gameplay.
- Native SDK32 tests at -O0, -O2 and -O3 covered all 256 angles, 512 route calls and 256 tag updates per profile. Three negative controls caught an incorrect phase, key offset and tag shift.
- The [overlap regression](4215-oriented-player-overlap-20261226.md) passed 4,096 connected cases per image, 22 native tests and all 65,536 signed scales per profile. Tools commit `40a2e8fc` allows a named byte parameter in the wrapper fixture while requiring its original signature.
- Each private object differed only in the four-byte increase to its function size. The production builds matched those predictions exactly. The ELF differed only at those three symbol-size bytes. The other 1,472 objects, map, binary and progress rows were unchanged. The audit retained 132 assembly slots and all 5,919 linked C functions match. The independently rebuilt 67,108,864-byte US ROM matched SHA-1 `4cbadd3c4e0729dec46af64ad018050eada4f47a`.

Direct matches now total 4,568 of 5,919 (77.18%). The remaining 1,351 guarded functions use 93,700 rows.
