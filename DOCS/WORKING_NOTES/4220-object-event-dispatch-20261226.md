# Object event and callback dispatch

| Native name | Retail name | Words | Relocations | Guards removed |
| --- | --- | ---: | ---: | ---: |
| sendAllocatedObjectEvent | func_150717E0 | 20 | 3 | 11 |
| dispatchObjectCallback | func_151635A8 | 23 | 2 | 15 |

Both Game entries are indirect. The retail Game data at 0x800862D8 and 0x8008B1CC contains the respective addresses. A scan found no direct J or JAL to either entry. The tests enter through these table words. They do not establish every indirect caller.

The event helper reuses its unused incoming word for the allocation result. Holding the address of the eight-byte record as a guest word makes IDO save and reload it across the first handler, resolving the schedule in [Note 78](078-game-local-record-pointer-schedule-match-20260926.md). Only the object pointer and unique ID byte are initialized. Allocation failure skips both calls.

The dispatcher keeps a local base for D_8008B370 and a volatile view of the selector byte at offset 0x25. This preserves retail's separate reads of the selector and table entry before the indirect call. The flag argument remains an unsigned byte.

## Verification

- Run `python3 -B scripts/verify-object-event-dispatch.py` with the project test dependencies. Raw IDO output and relocations match both slots. The retail and linked images each passed 512 allocation cases and 512 dispatch cases. The tests model allocation, the two event handlers and the populated callback. They exercise the real null and populated table slots 0 and 2.
- SDK32 tests passed the same case counts at -O0, -O2 and -O3. Three negative controls changed the allocation type, event tag and forwarded flag. These checks cover the call boundaries. Gameplay was not tested.
- Each symbol now includes the existing final zero delay word. Production changed only the two predicted symbol-size bytes in the ELF and the corresponding owner objects. All 1,473 other objects, the map, binary and progress rows were unchanged. All 5,919 linked C functions match. The inventory retained 132 assembly slots. Independent US ROM reproduction matched 67,108,864 bytes with SHA-1 `4cbadd3c4e0729dec46af64ad018050eada4f47a`.

Direct matches total 4,570 of 5,919 (77.21%). Game has 3,970 of 5,246 (75.68%). The 1,349 remaining guarded functions use 93,674 rows. The eight guarded Debugger functions have full-size symbols. The private glyph renderer still differs in eight words and earns no additional credit.
