# Game actor request branch - 2026-12-28

[launchActorRecordRequest](../../conker/src/game_981E0.c#L2708)
(func_15071FDC) now emits 108 of 114 words and all 39 relocations
directly. The 0x32 request path clears its local flag after the optional
height adjustment and actor reload. Nothing reads the flag until after
the launch call. The other request paths keep their original flag.

This removes four guards from [Note 4765](4765-game-actor-record-launch-20261228.md).
Words 58 and 59 now set up the height address and clear the flag in retail
order. Words 61 and 62 use a normal zero branch with an empty delay slot.
Both outcomes reach the same counter store. Six guards remain at words
102, 104, 105 and 107 through 109 for the camera pointer and flag registers.

## Verification

The [installed verifier](../../scripts/verify-actor-record-launch.py)
requires the exact six offsets and equal relocation maps. Guest tests
passed 998 cases per stream, with 36 callback executions. Native SDK32
tests passed 998 cases each at O0, O2 and O3. These tests model the
external services. Live gameplay was outside this check.

Only this function changed among 326 raw definitions. The fitted object
and independently linked ELF stayed identical. Production checks covered
1,475 objects, 20,292 symbols, 838 native aliases, 132 retained assembly
entries and 5,919 linked matches. The complete US ROM matches SHA-1
4cbadd3c4e0729dec46af64ad018050eada4f47a.
