# EEPROM erase block scheduling

[eraseEepromSaveSlot](../../conker/src/game_33990.c#L317)
(`func_1500707C`) clears the first eight scratch bytes to 0xFF and
flushes the cache. When storage is enabled it scans all four signed slot
IDs. Each match writes blocks 16i + 4 and 16i + 5. The second write
still runs if the first fails. The original caller ignores the return
register as documented in [Note 1908](1908-save-slot-eeprom-erase-guarded-match-20261031.md).

Using the queue helper's byte parameter conversion and incrementing the
block for the second call lets IDO emit the complete 59-word routine.
The previous 57-word build required three insertions and one omission.
The new build matches the retail 56-byte frame, saved-register set and
11 relocation sites. Ten guards swap the queue and buffer registers
and restore the scheduled move of the ignored first write result.
The other 49 words match directly.

Run `python3 -B scripts/verify-eeprom-erase.py` on Linux after building US.
The verifier independently derives the ten register changes and checks
the linked bytes against the US slot at 0x3452C. It exercises all 59
instructions across 9,216 guest cases, three address layouts and 192
caller cases. Additional checks cover 24 alias scenarios and 120 access
boundaries. Native tests exercise 594,432 cases per optimization level
at -O0, -O2 and -O3. The fixture now uses the full shared 128-byte buffer
and checks that bytes 8 through 127 remain intact. All eight negative
controls were detected. EEPROM writes were simulated.

The longer compact function shifted later definitions by eight bytes.
Both compiler profiles preserved the bodies and bindings of all 17
neighbors. Padding reproduced the complete owner object. All 1,475
production object hashes, the ELF, binary, map and progress CSV stayed
unchanged. The linked recount found no drift or mismatches. The
67,108,864-byte US ROM retained SHA-1
`4cbadd3c4e0729dec46af64ad018050eada4f47a`.
