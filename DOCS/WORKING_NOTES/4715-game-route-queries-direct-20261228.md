# Game route queries - 2026-12-28

The script dispatcher passes args[2] as the record index to both queries. The two getters now use the same null check and 0x84-byte pointer stride as the adjacent fixed-point readers. This avoids casting a pointer to a signed integer and lets the standard owner profile schedule the index move before loading the table. Both routines retain their original address symbols for the US build.

| Query | Native name | Return value | Direct words | Guards removed |
| --- | --- | --- | ---: | ---: |
| 11 | [getRouteProjectedRate](../../conker/src/game/generated_B3020.c#L1124) | Float at +0x14 truncated toward zero | 16/16 | 10 |
| 12 | [getRouteLapCount](../../conker/src/game/generated_B3020.c#L1135) | Sign-extended lap byte at +0x27 | 13/13 | 10 |

[The verifier](../../scripts/verify-route-queries.py) checks all four relocations and the two direct call sites at ROM 0xCB9B0 and 0xCB9C0. Retail and production each passed 2,050 direct and 2,050 script-dispatched executions, including null tables, four slots, all signed lap bytes and eight representable float inputs. Non-null calls require a valid slot. Out-of-range float conversions were excluded. The SDK32 fixture passed under UBSan at -O0, -O2 and -O3. Each build rejected unsigned lap loads and a zero stride. All 792 native aliases are distinct.

Both compact profiles preserved the other 68 functions against the Note 4709 owner. All three companion functions and normalized pools were unchanged. The adjacent record value and interaction regression passed 106 and 2,288 cases per image respectively.

Against ce207a4c7 all 1,475 fitted object hashes, the ELF including 20,292 symbols, production map, binary and progress CSV stayed identical. Independent linking matched production. The assembly audit retained 132 entries. The complete 67,108,864-byte US ROM verified against SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a.
