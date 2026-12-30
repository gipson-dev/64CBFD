# Game sequence channel scheduling

Both routines share [generated_49D30.c](../../conker/src/game/generated_49D30.c).
The explicit descriptor argument and focus header tests improve IDO
scheduling while preserving the original comparisons.

| Function | Words | Frame bytes | Guards before | Guards after |
| --- | ---: | ---: | ---: | ---: |
| applySequenceChannels (func_15020EC4) | 562 | 200 | 416 | 405 |
| querySequenceActorFocus (func_15021DB8) | 155 | 8 | 77 | 66 |

The application function's D_800C3671 address pair moved to words 220
and 251. The high half for D_800C3688 in the focus routine now matches
retail at word 55. Both counts use zero-based indices.

## Verification

Run `python3 scripts/verify-sequence-actor-focus.py` after linking.
It checks the raw and padded relocation counts, every guard row,
literal pool values, the direct focus loop tail and both linked slots.

- The application model passed 352 cases and 156 runs through four
  caller windows. The focus model passed 188 cases and 36 caller cases.
- SDK32 O0, O2 and O3 passed 85 application and 63 focus vectors each.
  Eight application and six focus mutations failed as expected. The
  application driver uses the current void camera callback with a
  struct108 pointer and supports temporary builds outside the repository.
  Helpers are modeled. No gameplay or hardware test ran.
- The other 54 functions in the main compact object were unchanged.
  The padded owner with 55 neighbors of the pair and the independently
  linked ELF matched the baseline. Production preserved 1,475 object
  hashes, ELF, map, binary and progress.
- All 5,919 converted functions match without drift. The 845 guarded
  functions use 71,961 modifying and 2,851 check-only rows. The
  67,108,864-byte US ROM matches SHA-1
  `4cbadd3c4e0729dec46af64ad018050eada4f47a`.
