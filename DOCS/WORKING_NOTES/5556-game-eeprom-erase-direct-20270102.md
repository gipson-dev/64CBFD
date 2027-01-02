# EEPROM slot erase direct match

In `eraseEepromSaveSlot` (`func_1500707C`), accumulate the two write
statuses with bitwise OR and continue scanning on error. This keeps the
first result in s1 before the second queue argument is loaded into a0.
The final continue documents that an error does not stop the scan.
Neither the second write nor later matching slots depend on success.
The source form reproduces the schedule. Retail does not establish what
the original author intended to do with the combined status.

Only compact words 40 and 41 changed in the 18-function owner. All 59
words now match directly, with 11 relocations and the 56-byte frame
preserved. The fitted object, linked ELF and binary stayed identical.
The verifier compares raw output directly without normalizing instructions.

Run `python3 -B scripts/verify-eeprom-erase.py` after the US build.
The harness covered every word in 9,216 guest cases, 192 caller cases,
and 594,432 native cases each at -O0, -O2 and -O3 with trapping UBSan.
Eight mutations failed as expected, including skipping the second block
on a first-write error. The modeled helpers exercise no physical EEPROM
or user save data.

The type 0x64 timer callback from [Note 5165](5165-game-type64-timer-schedule-20261231.md)
retains seven guards. The tested state temporaries and exit forms failed
to recover its 170-word schedule with both pointer reads before the write.

Direct C reaches 5,232 of 5,919. Game accounts for 4,597 direct matches.
There are 687 guarded functions and 64,799 guard rows left.
