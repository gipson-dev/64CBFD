# Game EEPROM page copy - 2026-12-28

[readEepromSavePage](../../conker/src/game_33990.c#L65) (func_15006590)
now emits 403 of 407 words and all 60 relocations directly. A for loop
copies the nine bytes following the 27-byte progress field. Initializing
the destination cursor in the loop header puts the limit and base address
instructions at +0x240 and +0x244 in retail order. This removes two guards
from [Note 4643](4643-game-eeprom-reader-20261228.md).

The four remaining guards at +0xCC, +0xE8, +0xEC and +0xF8 keep the
checksum accumulator in v0. IDO uses a0. The checksum algorithm is unchanged.

## Verification

The [installed verifier](../../scripts/verify-eeprom-reader.py) checks the
four remaining offsets, frame layout through the instruction comparison,
relocations and caller. Forty cases each passed for raw, retail and fitted
MIPS code. The SDK32 tests passed 40 cases per profile (O0, O2, O3) and
detected three mutations. These checks used synthetic EEPROM pages.

Both compiler profiles preserved the 17 neighboring definitions. The
independent fitted object and ELF matched the baseline. Production preserved
all 1,475 objects, 20,292 symbols, the map, binary and progress CSV.
All 837 native names, 132 retained assembly entries and 5,919 linked
matches passed verification. The complete US ROM matches SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a.
