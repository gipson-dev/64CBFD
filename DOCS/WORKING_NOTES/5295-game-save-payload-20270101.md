# Game save payload scheduling

[writeEepromSaveSlot](../../conker/src/game_33990.c#L216) now emits 168 of
292 words directly, up from 167 in [Note 5122](5122-game-save-byte-scheduling-20261230.md).
The IDO-only label separates the five header bytes and cursor advance from
the 27-byte payload copy. The D_800D2E4C high relocation moves from +0x180
to +0x198, where it now matches directly. The 96-byte frame, 56 binding
sites and 17 neighbors in both compiler profiles are preserved.

The [save verifier](../../scripts/verify-eeprom-save-writer.py) checks all
124 remaining rows, the caller and linked slot. It exercises 192 simulated
cases each for raw and linked code. A private native comparison checked
768 cases each at -O0, -O2 and -O2 with UBSan. All 128 output bytes and
slot metadata agreed. Advancing the cursor one extra byte failed in all
three profiles. No real saves or EEPROM devices were used.

All 1,475 production objects, ELF, binary, map and progress matched f7944b3c7.
The 67,108,864-byte US ROM retained SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a.
