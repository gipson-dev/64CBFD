# Record script setters

## Game

| Function | Name | Command | Words | Guards removed |
| --- | --- | ---: | ---: | ---: |
| func_15087FC4 | setRecordActorIndex | 21 | 10 | 2 |
| func_15087FEC | setRecordTargetQ8 | 20 | 16 | 2 |

The type 14 script dispatcher `func_1509DFC4` passes args[2] and args[3] to both setters. Command 21 stores the low byte at +0x31 for the actor lookup. Command 20 scales the signed input by 1/256 and stores the interpolation target at +4. Both skip a null table. As in retail, a non-null table requires a valid record index.

[Note 015](015-game-record-pointer-byte-matches-20260925.md) recorded a register difference in each address calculation and dependent store. Checking D_800872A0 directly and assigning a local record pointer inside the branch lets IDO use v1 for both setters.

## Verification

- `scripts/verify-record-script-setters.py` checks raw IDO instructions and both relocations per routine against the production object. It compares the linked Game code and data with retail and exercises the real dispatcher.
- 208 direct guest calls and 208 script calls passed. Native SDK32 tests passed 208 cases each at -O0, -O2 and -O3. Each case checks all 792 bytes including the records outside the selected range. Inputs include signed extremes, rounding boundaries and a null table.
- All 68 neighboring compact functions retained their instructions and relative relocations. Production Make preserved all 1,475 object hashes, ELF, map, binary and progress rows. All 5,919 linked C slots match without drift. Assembly inventory remains 132. The complete 67,108,864-byte US ROM reproduced SHA-1 `4cbadd3c4e0729dec46af64ad018050eada4f47a`.

The remaining 1,287 guarded functions use 92,722 rows.
