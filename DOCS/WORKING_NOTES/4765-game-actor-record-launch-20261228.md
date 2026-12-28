# Game actor record launch - 2026-12-28

[launchActorRecordRequest](../../conker/src/game_981E0.c#L2708)
(func_15071FDC) scans the first 25 player records. Comparing the byte
against D_800C3E78 + 1 directly keeps the promoted value 256 for tag 255.
If no record matches, the marker comparison uses zero. No calls or writes
to the tag occur during the search.

The compiler now emits the retail scan and mode branch at words 6 through
40. The other ten guards retain their previous offsets, expected inputs
and replacements. They cover the independent high address load and flag
clear, counter branch delay and camera scratch registers. The function
remains guarded. Only its raw body changed among 326 owner definitions.

[Verification](../../scripts/verify-actor-record-launch.py) checks each
remaining guard and the complete 114-word linked body against the ROM.

- 998 cases each on reference, raw and fitted guest code. Each stream
  exercised 112 words. The suite also ran 364 fault prefixes and 36
  callback window executions at table index 94.
- 998 SDK32 cases each at O0, O2 and O3. All 12 negative controls failed.
- The fitted object and linked ELF stayed byte-identical. Checks covered
  1,475 production objects, 20,292 symbols and 132 assembly entries.
- All 5,919 converted functions match. The complete 67,108,864-byte US
  ROM passed SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a.
