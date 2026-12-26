# Game and Init table loops

## Compiler scheduling

Grouping cursor initialization with the loop header or the end pointer lets IDO reproduce the retail address setup across six files. The source comments mark the line-sensitive do loops. The existing profiles, function signatures and shared SDK layouts are unchanged.

| Routine | Descriptive name | Body words | Relocations | Removed guards |
| --- | --- | ---: | ---: | ---: |
| `func_150C522C` | `releaseFourObjectSlots` | 21 | 5 | 2 |
| `func_15063168` | `notifyEligiblePeerActors` | 59 | 11 | 2 |
| `func_1511A494` | `advanceMaterialAnimation` | 154 | 13 | 2 |
| `func_1517CFC4` | `drainPendingResourceSlots` | 44 | 8 | 3 |
| `func_15016588` | `buildResourceQueryBitmap` | 55 | 6 | 2 |
| `func_1000B294` | `repairChannelOwnerReferences` | 24 | 4 | 2 |

The entrypoint bitmap builder still clears eight bytes and updates 67 bits. The three alignment words following its 55-word body remain separate. Peer notification still checks the flag at attachment offset 0x1AC. The native test supplies that byte explicitly after the SDK header. The Init routine repairs parent and child references for three channels. Its argument now names the owner.

## Verification

- `python3 -B scripts/verify-scheduled-table-loops.py` checks 357 raw words and 47 bindings, then executes 48 cases per routine on linked MIPS code and at each of two SDK32 optimization levels with UBSan. Helpers are modeled. The material tests use valid periods and a provider that writes the extent. They cover all 24 entries in wrap and bounce modes.
- A shortened 66-query bitmap failed both native profiles. GCC warns about possible uninitialized mask use at -O2. Index zero always initializes the mask before any shift. The test retains this diagnostic as a warning. Native end labels use one-past array pointers.
- All 237 other compact functions retained instructions and relative relocations. Focused Make ran eight compiler invocations including actor visibility and scene sound. All 1,475 production object hashes, ELF, map, binary and progress files stayed unchanged. Existing Make recipe and IDO type warnings remain.
- All 5,919 linked C functions match without drift. Assembly inventory remains 132. The independently verified US ROM is 67,108,864 bytes with SHA-1 `4cbadd3c4e0729dec46af64ad018050eada4f47a`.

The remaining 1,262 guarded functions use 92,616 rows. Game has 1,196, Init has 60 and Debugger has six.
