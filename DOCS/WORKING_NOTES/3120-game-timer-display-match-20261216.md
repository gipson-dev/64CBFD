# Four-digit timer display · 2026-12-16

The zero-return placeholder for [`func_150938BC`](../../conker/src/game_BC510.c) differed in 150 of 167 words. IDO now emits all 167 instructions from C. The linked bytes match the US ROM at `0xC0D6C` through `0xC1007`. The five-stage build keeps both assembly routines in the file intact. No compiler settings, conversion rows or word patches changed.

## Reading the display list

The retail caller `func_1508FD38` passes its display-list cursor in the delay slot at `0x1508FE24` and uses the returned cursor at `0x1508FE28`. That caller remains a placeholder. Its call site is evidence from the ROM only.

| Segment | Digit | Input |
| --- | --- | --- |
| 4 | Seconds units | Initial signed tick count divided by 30, modulo 60 |
| 3 | Seconds tens | Remaining seconds divided by 10 |
| 2 | Minutes units | Tick count read again after both seconds loads, divided by 30 and then 60 |
| 1 | Minutes tens | Remaining minutes divided by 10 |

Each digit offsets the linker symbol `D_11AD`. The loader receives a null extent pointer, priority 3 and retain flag 0. A return of `0x80000000` leaves earlier segment commands intact and skips the final matrix and display list. After four successful loads, the renderer positions the timer at (120, 129, -303) and reads the matrix base and buffer index again to emit the final two commands.

## Verification

- The raw, processed and padded function retained a 64-byte frame and 12 relocation sites. C and independent assembly links agreed at five placements. All 17 neighboring slots and 1,454 other linked objects stayed unchanged.
- The [timer tests](../../tools/tests/test_game_timer_display.py) exercised 163 cases against retail instructions and native 32-bit C at `-O0` and `-O2` with undefined-behavior traps. Cases include signed limits, both banks, each failure point and changes during helper calls. The tests use controlled helper results and verify the two linked helpers separately against retail.
- The interpreter visited 143 instructions. Six constant positive divisors bypass 24 divide-by-zero and signed-overflow guard instructions. The binary check covers all 167 words. All 16 source mutations and seven image mutations were detected.
- Each of the isolated and installed suites passed 207 tests. Both tool checks passed and 11,390 unchanged files were fingerprinted. The independent prediction, original assembly substitution link and production ELF agreed byte for byte. The 494 changed bytes comprise 454 code bytes, 15 symbol-table bytes and 25 string-table bytes. All 189,088 protected data bytes across 720 owners matched. A second dry run scheduled no compiles.

The sampled host output contains empty stubs for the timer, its caller, both helpers and the initializer. Its use in the active host build remains unverified. No host code, Release artifacts or saves changed. These checks establish binary and fixture behavior only. The timer has no new in-game visual verification.

## Checkpoint

Total **5,084 / 5,527 (91.98%)**, Game **4,411 / 4,854 (90.87%)**. Init and Debugger remain exact at 492 and 181. Zero address drift and 443 differences remain. Reaching 5,251 requires 167 additional matches.

The next target is `func_1508FD38`. Its 238-word slot differs in 229 words. Trace how it threads the cursor from the exact `func_150198FC` call at `0x15019B68` through the timer and the other eight calls.

- Production ELF SHA-256 `6903aed56a5123013d7ba59352714994b29cb9d66a0458ac34c26f8bf4d3fce4`
- Private verification archive SHA-256 `fdc9c9006f62ff3a331b03558351adc54a41a2cdc2c33007d473904af5bb0a6a`
