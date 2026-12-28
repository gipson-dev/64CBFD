# Six-part effect direct match - 2026-12-28

[createSixPartEffect](../../conker/src/game_40490.c#L835) (func_15014B60) emits all 259 retail instructions with the original 216-byte frame and 28 relocation sites. This removes both guarded schedules from [Note 2770](2770-game-record-six-part-effect-initializer-guarded-byte-match-20261129.md).

## Compiler recovery

After the third clock sample and random call, capture D_800966A0 and D_800966A4 before converting the low 16 product bits to float. This recovers the 18-word schedule at +0x13C through +0x180. The index slot holds the random result until the loop starts. A separate sample variable enlarged the frame by eight bytes.

The red and green channels are unsigned bytes or constants in 0..255. Loop-local signed halfwords preserve that range and recover the remaining four words. The loop stores each returned child before advancing its cursor. The mode and palette are still read on each iteration. The factory receives all six handles, and failure still releases each nonnull handle in order.

## Verification

Run [verify-six-part-effect.py](../../scripts/verify-six-part-effect.py) in WSL after building. The verifier uses the historical fixture's private input path with a hash-checked copy of the current source. The old installed flag covers the frozen 22-guard manifest. The regression checks the current ledger and independently compares fresh IDO output, the fitted object, the linked slot and retail.

- The raw mode and palette relocation pairs are grouped by symbol. The padder emits them in instruction order. All 28 sites, symbols and types agree. All other 31 functions retained their raw code and bindings.
- 936 cases per stream (2,808 executions) covered 236 reachable instructions, all 64 child failure masks, 27 fault cases and 462 access cut comparisons. The connected replay passed 384 executions through the original dispatcher and helpers, plus six empty or null callback executions.
- The direct and dispatched SDK32 tests passed 805 cases each at -O0, -O2 and -O3 (4,830 executions). All eight controls were rejected, including stale mode, missing cleanup and an incorrect packet size. Clock, random and external allocation providers were modeled. No live gameplay or hardware verification was performed.
- The focused Make rebuild retained all 1,475 object hashes. ELF bytes and 20,292 symbols, map, binary and progress CSV are unchanged. Existing duplicate Make recipe warnings remain.
- All 5,919 linked C functions match without address drift. The assembly inventory retained 132 entries. Independent reproduction matched the entire 67,108,864-byte US ROM with SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a.

The ledger contains 82,492 rows across 960 routines (904 Game, 55 Init and one Debugger). Guard-free C functions total 4,959.

## Other scheduling probes

Separate spawn-point stores recovered the first two instructions but shortened func_15084D70 by one word. The text fade descriptor variants retained the six scheduling differences in func_150D01A0. The Init selector func_1000F568 still needs a single register guard. None of these trials changed production.
