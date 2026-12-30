# Game save writer scheduling

[writeEepromSaveSlot](../../conker/src/game_33990.c#L213) now explicitly
tests the results of the four-page search and 27-byte copy loop conditions.
Both comparisons still use the same bounds and increments. The change
affects IDO temporary registers while preserving the 96-byte frame, all
56 relocation sites and the neighboring functions in both compiler profiles.

Compared with [Note 4953](4953-game-save-writer-checksum-20261229.md),
18 more words match directly. The loop comparison and branch pairs at
word indices 46?47 and 110?111 now need guards, for a net reduction of
14 rows. The compiler matches 141 of 292 words directly.

The [writer check](../../scripts/verify-eeprom-save-writer.py) compares
the caller, guard rows and retail slot. The raw and retail routines each
passed 192 simulations. EEPROM writes were simulated. A private native
comparison checked the complete 128-byte buffer, slot metadata and an
independently calculated checksum across 768 cases each at -O0, -O2 and
-O2 with UBSan. Shortening either loop was detected.

The private and production builds preserved all 1,475 object hashes and
the ELF, map, binary and progress CSV. The linked recount remains 5,919
matches with no address drift. The 67,108,864-byte US ROM passed verification
with SHA-1 `4cbadd3c4e0729dec46af64ad018050eada4f47a`.
