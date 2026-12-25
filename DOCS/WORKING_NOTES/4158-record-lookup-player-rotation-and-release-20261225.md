# Record lookup, player rotation and slot release

The unguarded count advanced to 4,443 of 5,919 (75.06%). The remaining 95,198 guard rows cover 1,476 C functions.

| Function | Raw words | Relocations | Removed | Native name |
| --- | ---: | ---: | ---: | --- |
| func_150881CC | 19 | 2 | 5 | readRecordFixed8Value |
| func_1508CA88 | 20 | 6 | 2 | advanceRoundRobinPlayer |
| func_1508DAEC | 78 | 4 | 7 | queryOrReleaseSlotRecord |

The next milestone is 80% of converted functions without retail word guards. At this denominator the target is 4,736. Run python -B scripts/count-unguarded.py to recount.

Commands 9 and 2 in func_1509E3DC exercise the scaled lookup and signed cursor respectively. The first uses byte pointer arithmetic for the 0x84 stride. The second reloads the state through its address after each byte store. The record release routine preserves the negative-mode query, early slot clear and flag check from Note 1589. A separate default state variable keeps the unconditional load before mode 1 saves actor coordinates and sets state 4. The three definitions share the preprocessed generated_B3020 owner.

Run python3 -B scripts/verify-record-lookup-player-rotation-and-release.py for 2,639 calls per guest image, including dispatcher calls. Run python3 -B scripts/verify-native-record-lookup-player-rotation-and-release.py for O0, O2 and O3. Each build checks all 65,536 signed cursor and limit pairs, null and populated tables, and full state after 576 slot scenarios. Live gameplay was not tested.

Private padded objects, all 1,475 production object hashes, linked ELF, map, extracted image and progress rows were unchanged. The assembly inventory and README counts passed. The linked recount returned 5,919 exact C slots. The independent US rebuild matched all 67,108,864 bytes, SHA-1 `4cbadd3c4e0729dec46af64ad018050eada4f47a`.
