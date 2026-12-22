# Point effects and actor matrix selection - 2026-12-22

Starting at 343a53c1, three more routines in [generated_1ED0F0.c](../../conker/src/game/generated_1ED0F0.c) compile directly to their original 133 words under the existing IDO profile. No guard or profile changes were needed.

| Function | Extracted ROM start | Words | Caller contract |
| --- | --- | ---: | --- |
| func_151C0360 | 0x1ED810 | 46 | Two pointers, slot byte and ignored context. Pass zero as the final argument. |
| func_151C0418 | 0x1ED8C8 | 56 | Float point, slot byte and forwarded context. |
| func_151C1798 | 0x1EEC48 | 31 | Actor and output vector. Three sites in func_151C0698 check the matrix pointer before calling. |

## Evidence

- func_151C0360 has calls at 0x150D6334, 0x151BFF54 and 0x151C02B4. It takes a float sample followed by two unsigned draws. Naming the final draw separately recovers the 72-byte frame and preserves order. The first integer yields 200 through 255. The second yields 299 through 503.
- func_151C0418 receives points from func_151BFDA0, func_151BFE84 and func_151C0098. It fills Header and Header2 for func_151602C0. Tests changed the source vector during each draw to verify that all three signed truncations occur between them. The tests covered finite coordinates in range.
- func_151C1798 selects row 1 for ID 0x77, row 2 for 0x28 and row 0 otherwise. The retail float rows at D_800AA958 are (5,29,37), (0,0,70) and (0,0,70). D_800AA954 selects matrices 9, 4 and 4. Pointer checks and a synthetic table with indices 0, 128 and 255 distinguish the duplicate rows and check unsigned 64-byte strides.
- Big-endian MIPS32 tests used the identical retail instructions with controlled callees. The effect pair passed 4,096 cases and the matrix selector passed 512. Freestanding 32-bit native O0 and O2 tests passed 8,192 and 1,024 calls respectively. Fourteen negative controls detected changes to parameters, coordinate selection, random draws, ID dispatch and matrix indexing. These are interface checks, not runtime gameplay tests.

## Production

The two production builds reproduced the complete original object including relocations, the map and the ELF. The object SHA-256 is f318c5d473378dd765ed02f26daea24dbc6e214fb4c23e8e3c847bbadf36544c. The ELF SHA-256 is e494d039adb5c340fe2fcc30d4fc4c9b897f39b59328602ab897bc8b105c4b63. The guard ledger and 189,088 protected bytes remained unchanged. Only the three target language fields changed in the Game and combined progress lists.

The post-link recount reached 5,517 / 5,517 converted matches with zero drift. The [US verifier](../../scripts/verify-us-rom.py) reproduced all 67,108,864 cartridge bytes. The remaining 534 assembly entries include 486 Game, 47 Init and one Debugger. Next inspect the two callers and field ownership of func_151C1570.
