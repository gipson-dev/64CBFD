# Group actor record dispatcher

The unguarded count advanced to 4,450 of 5,919 (75.18%). The remaining 95,132 guard rows cover 1,469 C functions.

| Function | Raw words | Relocations | Removed | Native name |
| --- | ---: | ---: | ---: | --- |
| func_15022528 | 70 | 10 | 21 | dispatchGroupActorRecords |

The call in func_1501D348 at 0x1501DA64 passes the group index. The dispatcher checks both halfword masks before indexing an eight-byte descriptor. The explicit non-actor branch keeps the count refresh shared. Only type 2 looks up an actor. A null result skips the update. Reading the table directly preserves reloads after callbacks and eliminates the 21-word register correction from Note 2129.

Run python3 -B scripts/verify-group-actor-record-dispatch.py for 1,146 cases per image, including all 256 IDs with the original lookup. The model checks the full memory, call sequence and preserved registers. Run python3 -B scripts/verify-native-group-actor-record-dispatch.py for 8,960 cases at each of O0, O2 and O3, covering changing counts, replacement tables and aliased masks. The update provider is modeled. Live gameplay was not tested.

Private padded objects, all 1,475 production object hashes, linked ELF, map, extracted image and progress rows were unchanged. The assembly inventory and README counts passed. The linked recount returned 5,919 exact C slots. The independent US rebuild matched all 67,108,864 bytes, SHA-1 `4cbadd3c4e0729dec46af64ad018050eada4f47a`.
