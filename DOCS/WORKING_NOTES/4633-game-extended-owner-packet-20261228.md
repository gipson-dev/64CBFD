# Game extended owner packet - 2026-12-28

[attachExtendedOwnerPacket](../../conker/src/game/extended_owner_packet.c#L46) (func_1514EECC) now emits all 145 instructions directly from C. All 66 guards were removed.

The two packet fields at source offsets 0x10 and 0x14 share the 0.15f literal. Giving IDO a separate compilation unit isolates that pool from both owner jump tables. The build verifies the literal and its references at +0xA0 and +0xA8 before binding them to D_800A5E48. Portable builds still read the mutable coefficient after the callbacks. Both units share the source layout in game/owner_packet.h.

## Verification

Run [verify-extended-owner-packet.py](../../scripts/verify-extended-owner-packet.py) in WSL after building the US image.

- All 17 relocation sites match. The linked image and US ROM agree on the coefficient and slot 28 of D_8008AA70. The slot check does not establish runtime reachability.
- The Note 2932 model exercised all 145 words over 658 cases per stream. The native harness passed 32,768 cases each at -O0, -O2 and -O3 and rejected eight mutations at -O2. No gameplay or hardware test ran.
- All neighboring function bytes and relative relocations were preserved. The private fitted object matched the baseline exactly. Focused Make preserved all 1,475 production object hashes, the ELF and its 20,292 symbols, map, binary and progress CSV. Existing pointer and duplicate Make recipe warnings remain.
- All 5,919 linked C functions matched with zero drift. The assembly audit retained 132 entries. Independent US ROM reproduction matched all 67,108,864 bytes with SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a.

## Counts

The ledger falls from 83,112 to 83,046 rows across 972 guarded functions (916 Game, 55 Init and one Debugger). Functions without guards rise to 4,330 of 5,246 Game (82.54%) and 4,947 of 5,919 overall (83.58%).
