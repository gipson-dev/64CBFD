# 3110. Script effect presets, 2026-12-15

Three [script callbacks](../../conker/src/game_981E0.c) now build the 284-byte input for the [paired effect constructor](3109-game-paired-effect-constructor-match-20261215.md). All **668 words** match the US version. The callbacks already counted as converted when they contained zero-return placeholders.

| Callback | Command | Matrix | Retail words | Relocation guards |
| --- | ---: | ---: | ---: | ---: |
| `func_1506F1A8` | 9 | 12 | 223 | 0 |
| `func_1506F54C` | 12 | 13 | 221 | 4 |
| `func_15070898` | 73 | 9 | 224 | 8 |

## Calling convention

The ROM and linked ELF agree on the three entries in `D_80086150`. The two dispatchers `func_15071D38` and `func_1507B884` call through that table at `0x15071D60` and `0x1507B8C4`. The callbacks save the opcode but do not read it again. They use the current actor in `D_800D154C` and copy its unique ID from offset `0x3B`.

Each routine prepares two local points, the header, child parameters and three blocks of effect settings. The local type names the known fields and preserves offsets for parameters whose meanings remain uncertain. The constructor receives zero extra bytes, the descriptor at `sp+0x1C`, priority 255 and context zero. All three request a child. Command 73 also sets input flag bit 4. The script interface is void even though the return register retains the constructor result.

## Matching and verification

- IDO emits all three instruction sequences in retail order with 312-byte frames. The first callback matches directly. In the other two, six shared floats reside after the compact jump table. Twelve [relocation guards](../../conker/retail_word_patches.us.csv) bind their high and low address halves to the verified retail symbols. All six bit patterns matched both the ROM and ELF. The 14 jump table relocations and their first 56 data bytes stayed fixed.
- Assembling the original three routines into the previous owner independently reproduced every padded function and relative relocation. Ten GNU links compared the two objects at five placements, including low halves across the signed boundary. All 191 relocation sites passed. Each guard rejected both a corrupted expected word and a corrupted relocation. The other 325 functions in the object retained their bodies and relocations.
- The [preset tests](../../tools/tests/test_game_script_effect_presets.py) compare all 89 initialized fields with the US instructions across three commands, eight actor IDs and both constructor outcomes. Native SDK32 C passed all 48 cases. Six additional guest paths exercise the two dispatchers and check context restoration. The constructor is intercepted at the call boundary. Gameplay and hardware behavior remain untested.
- Both isolated and installed runs passed 159 tests and detected 16 deliberate source mutations. Both tool checks passed and 11,379 unchanged shared files were rechecked.
- Ordinary production Make, the independent assembly reference link and the full image prediction agreed. All 4102 changed bytes are accounted for, with 2282 bytes in the three slots, 752 in the symbol table and 1,068 in the string table. The 186 reordered symbol entries retained their addresses. The other 1,454 objects, 5,945 named functions and 189,088 protected bytes stayed fixed. The next dry run required no compiler invocation.
- Production ELF SHA-256 is `2f1c58016ca2e2cf419fb66d4e0e8efb44ea6e4c19db1ea85daa88a291fedd87`. Private archive SHA-256 is `d3b0143204dcfbb39022aace1e8b9ad09794793d80db0a98fa8d33fcb9dd5095`.

The production recount is **5,074 / 5,527 (91.80%)** overall and **4,401 / 4,854 (90.67%)** in Game. There is zero address drift, with 453 differences and **177** more matches needed for 5,251.

The sampled PC output contains empty bodies for all three callbacks, both dispatchers and the constructor. Its active build provenance remains unverified. No host files, Release artifacts or saves changed.

## Next

`func_1519C9C4` differs in 231 of 232 words. The ROM and linked ELF place it at `D_8008A4C0[7]` (`0x8008A4DC`). The [expiration dispatcher](../../conker/src/game/done/game_1765E0.c) matches all 45 words and invokes the selected callback at `0x151492E8`. Start with a `void (struct260 *)` interface. The existing struct covers only the prefix, so verify the owner pointer at offset `0x28` and the eight bytes at `0x30` separately. Check the null branch and the successful copy to payload offset `0x158`. This fourth caller remains uncredited.
