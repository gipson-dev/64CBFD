# Four script mask routines match directly

At 5363c3325 these routines needed 63 guard rows. All four now match
from C with the existing IDO profile. The linked total stays at 5,919.

| Function | Purpose | Direct words | Guards removed |
| --- | --- | ---: | ---: |
| func_1507A3E8 | readActorScriptWord | 16 | 13 |
| func_1507A428 | writeInvertedActorScript94Mask | 21 | 16 |
| func_1507A47C | clearActorScript94Bits | 22 | 18 |
| func_1507A4D4 | setActorScript94Bits | 21 | 16 |

[The operand reader and handlers](../../conker/src/game_A28B0.c#L1597)
use an explicit unsigned mask on each operand byte before packing the
big-endian word. The byte values are unchanged. IDO now assigns distinct
registers to addresses and byte loads. A local mask also preserves the
inverted handler's intermediate word before setting bit zero and inverting.
The two existing F8 handlers keep the original unsigned shifts from
[Note 4597](4597-game-script-mask-packing-20261227.md). All other 206
functions retained their raw words and bindings.

## Verification

Run `python3 -B scripts/verify-script-masks.py` under WSL after building.
The test requires an empty ledger for all six routines and compares raw
and fitted code and relocations directly. Each passed 1,024 raw and 1,024
fitted MIPS cases. The five callback table entries and the linked words
matched retail. SDK32 ran 4,096 cases per routine at O0, O2 and O3 with
undefined behavior checks. Changing the high shift from 24 to 23 in
either packing macro independently failed the expected operation checks.
No gameplay test ran.

The private fitted object, ELF and binary matched production. Targeted
Make preserved 1,475 object hashes, ELF, map, binary and progress CSV.
All 5,919 linked routines matched, including all 181 Debugger routines.
The 67,108,864-byte US ROM retained SHA-1
4cbadd3c4e0729dec46af64ad018050eada4f47a.
