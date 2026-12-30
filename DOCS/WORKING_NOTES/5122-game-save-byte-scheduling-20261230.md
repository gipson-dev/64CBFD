# EEPROM save writer byte scheduling

[writeEepromSaveSlot](../../conker/src/game_33990.c#L216)
(`func_15006BEC`) now initializes the copy index immediately before the
27-byte loop. Explicit casts and masks extract the two status bytes and
four time bytes in big-endian order at offsets 45 through 50. Both changes
affect IDO temporary allocation. Compared with
[Note 4997](4997-game-save-writer-scheduling-20261229.md), 31 offsets
no longer require guards and five now do. The net reduction is 26.
The compiler emits 167 of 292 words directly with matching bindings.
The 96-byte frame and 56 relocation sites are unchanged.

Run `python3 -B scripts/verify-eeprom-save-writer.py` after building US.
The verifier checks the caller, every changed word and binding, the
linked slot and the retail bytes at 0x3409C. Both raw and linked code
passed 192 simulations covering all slots, generation rollover, page
selection, cached and uncached widths, and enabled and skipped writes.
All EEPROM calls were simulated. No actual save file was opened.

A private native comparison used a non-PIE host executable with globals
below 4 GiB. It checked 768 cases per profile at -O0, -O2 and -O2 with
UBSan. Both versions produced identical 128-byte buffers and slot
metadata. Independent checks covered the checksum and all six status
and time bytes. Skipping the first copied byte or shifting the time
incorrectly failed at every profile.

Both IDO profiles preserved neighboring functions. The rebuilt object,
all 1,475 production object hashes, ELF, binary, map and progress CSV
matched the baseline. All 5,919 converted functions matched without drift.
The 67,108,864-byte US ROM retained SHA-1
`4cbadd3c4e0729dec46af64ad018050eada4f47a`.
