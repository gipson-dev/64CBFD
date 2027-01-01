# Script packet argument scheduling

| Routine | Provider table | Direct Game call sites | Guard rows |
| --- | --- | ---: | ---: |
| [dispatchScriptQueryPacket](../../conker/src/game_C8950.c#L355) | D_80088498 | 106 | 16 to 13 |
| [dispatchScriptCommandPacket](../../conker/src/game_C8950.c#L379) | D_800884D4 | 71 | 16 to 13 |

The [family report](5357-repeated-guard-patterns-20270101.md) identified
identical edits in func_1509BE40 and func_1509BFB0. Reading the key after
provider and selector decoding restores words +0x30, +0x34 and +0x38 in
both functions. The first two variable arguments remain the packed flags
and key. The named count covers only the subsequent payload words.

Each raw body has 93 words, 16 relocations and a 48-byte frame. Each
retail slot has 92 words. The packet stores, extra high relocation at
+0x58 and key spill at SP+0x28 instead of SP+0x38 still need guards.
All 15 neighboring functions, symbol extents and raw relocations stayed
unchanged. The fitted object reproduced its previous hash.

## Verification

Run `python3 -B scripts/verify-script-packet-dispatch.py` in WSL from
the project root. [The verifier](../../scripts/verify-script-packet-dispatch.py)
checks both linked slots and direct call sites against the US image.
It runs 672 cases per dispatcher on retail and independently relocated
raw instructions, including 56 command cases through func_1508EB90.
The provider model checks all 14 populated slots, selector, key, payload,
untouched packet tail, restored count and forwarded result. Native 32-bit
checks run 672 cases per dispatcher at -O0, -O2 and -O3. Each rejects a
narrowed selector mask and a wrong published count. Provider bodies and
live script behavior are outside the model.

Targeted production Make preserved 1,475 objects, ELF, map, code image
and progress. All 5,919 converted functions match. The complete US ROM
matches SHA-1 `4cbadd3c4e0729dec46af64ad018050eada4f47a`.
Game now has 60,684 rows across 718 functions. Overall 67,030 rows remain
across 762 functions. Guard-free C stays at 5,157 of 5,919 (87.13%).
