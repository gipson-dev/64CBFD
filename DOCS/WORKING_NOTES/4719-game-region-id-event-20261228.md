# Game region ID event - 2026-12-28

[handleRegionIdEvent](../../conker/src/game/generated_1D2B10.c#L276) (func_151A5F70) now compiles directly across all 62 words, including the call relocation at +0xC8. This retires all seven guards from [Note 3782](3782-game-region-event-20261222.md).

Form the embedded link at +0x28 before scanning the event IDs. The typed ID field replaces the literal +0x2C access. Read both header bytes from the original record. Removing a redundant source temporary moves the link save and reload to +0x2C in the 64-byte frame. A successful callback can change the linked source and event value, so both are read again on return.

[Verification](../../scripts/verify-region-id-event.py) compares fresh IDO output and relocations with the fitted object, binds the call and checks the linked Game code and data against retail. Guest tests passed 4,096 direct cases and 4,096 through func_15149434 and table slot 44. The fixture checks all six helper arguments and simulates source and value changes. It does not execute the effect helper. SDK32 passed 65,536 cases per profile with the project struct260 at -O0, -O2 and -O3. Command, mask and disabled-state mutations were detected at each level. The native name audit verified 796 symbols.

Against 4f7333cfa the independent link and production rebuild preserved all 1,475 fitted object hashes, the ELF including 20,292 symbols, map, binary, progress CSV and full build plan. The assembly inventory retained 132 entries. All 5,919 linked functions match without drift. The 67,108,864-byte US ROM verified against SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a.
