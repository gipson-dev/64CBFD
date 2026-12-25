# Contact record disable flag and actor masks

The unguarded count advanced to 4,398 of 5,919 (74.30%). The remaining 95,908 guard rows cover 1,521 C functions. At this denominator 42 more functions reach the 75% threshold.

| Function | Raw words | Relocations | Removed | Native name |
| --- | ---: | ---: | ---: | --- |
| func_150A2864 | 55 | 9 | 10 | setContactRecordDisabled |

The setter masks the identity to 12 bits. It writes the disabled byte at offset 0x14 only within the current record count. Independently, a full status value of 1 clears that identity in each of 16 actor contact rows. Each row contains three 64-bit words. The callers must supply a valid bit index for this path. Status 257 stores 1 without clearing contacts.

Putting the mask first in the AND and taking the shift local's address through a pointer declared before it reproduces the original 64-byte IDO frame and instruction schedule. The pointer is local and never escapes.

Run python3 -B scripts/verify-contact-record-disabled.py to compare raw IDO output and relocations and exercise both retail and linked code with a modeled __ll_lshift. The 56 cases per image check word boundaries, high identity bits, record bounds, neighboring bytes and all 48 mask words. Run python3 -B scripts/verify-native-contact-record-disabled.py for the same matrix at O0, O2 and O3 with 32-bit pointers and trapping undefined behavior checks. The native fixture models the end symbol as a sentinel following the table.

Private padded objects, all 1,475 production object hashes, linked ELF, map, extracted image and progress rows were unchanged. The assembly inventory and README counts passed. The linked recount returned 5,919 exact C slots. The independent US rebuild matched all 67,108,864 bytes, SHA-1 `4cbadd3c4e0729dec46af64ad018050eada4f47a`.
