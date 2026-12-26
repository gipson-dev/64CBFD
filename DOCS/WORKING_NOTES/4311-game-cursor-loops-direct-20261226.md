# Row fill and node cursor loops directly from C

| Routine | Native name | Words | Relocation sites | Removed offsets |
| --- | --- | ---: | ---: | --- |
| `func_1501CDC0` | `fillRowDestinations` | 37 | 4 | 0x14, 0x1C |
| `func_151696DC` | `advanceMatchingNodeSlots` | 20 | 4 | 0x0C, 0x14 |

Indexing the current slot inside the counted row loop lets IDO compute the row offset before the branch. Keep the pointer reload on each byte store because a destination can overlap its slot. The node loop initializes the signed count and index in its header. It reads the count once and advances every matching cursor to the link at offset eight. Both routines retain their original leaf ABI.

Run `python3 -B scripts/verify-game-cursor-loops.py` with Unicorn available. Fresh compiler output agrees with the fitted slots including relocations. The other 56 and 41 raw functions respectively retained their bytes and relative relocations. Bound instructions and the three call windows agree with the ELF and US image.

The row test starts at 0x1501D9BC and covers 186 combinations of three rows, lengths zero through 30 and shared or distinct destinations. All six existing native row tests passed. The cursor test starts at 0x15169734 and 0x151697A4. Each covers 1,536 combinations of signed counts from -1 to 6, all six-slot match masks and three link values. Native SDK32 passed the same 1,536 cases at -O0, -O2 and -O3 and rejected two negative controls. Caller coverage is limited to the call and delay slot. No live gameplay was tested.

Focused Make preserved all 1,475 object hashes, ELF, map, binary and progress CSV. Existing duplicate recipe and pointer type warnings remain. All 5,919 linked C functions match without drift and 132 assembly slots remain. Independent verification matched the complete 67,108,864-byte US ROM with SHA-1 `4cbadd3c4e0729dec46af64ad018050eada4f47a`.

91,661 guard rows remain across 1,219 functions, including 1,158 Game, 59 Init and two Debugger routines.
