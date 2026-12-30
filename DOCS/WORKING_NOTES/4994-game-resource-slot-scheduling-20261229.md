# Game resource slot scheduling

[initializeResourceSlots](../../conker/src/game_36680.c#L608)
(`func_1500AC14`) skips preset 255 and loads preset 59 even when the
corresponding enable flag is zero. Making the second test explicit changes
IDO temporary registers. Words 46 and 47 now match directly, while word
66 needs a new guard. The net gain is one word, for 38 of 92 direct.
The frame remains 104 bytes and the object retains all 11 relocation
references, with some at different offsets before padding.

## Verification

Run `python3 scripts/verify-resource-slot-initializer.py` with the US build.

- The startup call at 0x1500E574 and complete linked function match retail.
  Raw IDO and retail executed all 92 words across 384 ordinary fixtures and
  150 forced zero-divisor cases. Both halfword stores precede BREAK 7 in
  the latter. The guest model tries five possible quotient values without
  assuming a particular hardware result.
- SDK32 O0, O2 and O3 each passed 384 nonzero-divisor cases. All ten O2
  mutations were detected, including loss of the preset 59 exception.
  The provider is modeled with a synthetic descriptor table.
- The private padded object and independent ELF matched the baseline.
  Production preserved 1,475 object hashes, ELF, map, binary and progress.
- All 5,919 converted functions match without drift. The 845 guarded
  functions use 71,738 modifying and 2,851 check-only rows. The
  67,108,864-byte US ROM matches SHA-1
  `4cbadd3c4e0729dec46af64ad018050eada4f47a`.
