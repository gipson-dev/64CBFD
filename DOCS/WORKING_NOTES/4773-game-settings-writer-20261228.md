# Game settings writer - 2026-12-28

[writeEepromSettingsPacket](../../conker/src/game_33990.c#L456)
(func_15007558) now emits 57 of 59 words with all 15 relocation sites
in retail order. Keeping the two initializers on the copy loop header
line removes the address scheduling difference from
[Note 1909](1909-settings-packet-writer-and-storage-extents-20261031.md).

The two remaining guards form a pair. At +0x1C the compiler starts the
destination cursor two bytes into the packet. At +0x34 it stores one byte
behind the incremented cursor. Retail starts at the header and stores
one byte ahead. Both copy bytes 2 through 29 and preserve bytes 30 and 31.

## Verification

Run [verify-eeprom-settings-writer.py](../../scripts/verify-eeprom-settings-writer.py)
in WSL against the US build. The check compiles the installed owner, verifies
the guard pair, compares the ELF and ROM including the caller window, and
uses the tools oracle with fresh GNU links. Synthetic tests passed 1,296
guest cases over three layouts, 48 alias cases, 266 access cuts and 96
caller scenarios. Native checks passed 688,128 cases each at O0, O2 and O3
and detected nine mutations. The EEPROM service is modeled.

The reader regression also passed. Both owner profiles preserved the other
17 functions. Independent fitting and linking preserved the object and ELF.
Production verified 1,475 objects, 20,292 symbols, 838 native aliases, 132
retained assembly entries and 5,919 linked matches. The complete US ROM
matches SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a.
