# Direct exponential and radial effect matches

These Game routines now use their retail floating-point literals under IDO. Native builds keep the mapped variables. The primary object recipes bind each pool at its original base and retain relocation order. Make checks all eight binary32 values and the high and low relocation sites and addends. A private negative test changed each value in turn and rejected all eight corruptions.

| Alias | Entry | Direct words | Guards removed |
| --- | --- | ---: | ---: |
| approximateExponential | func_1504A2B0 | 81 | 29 |
| spawnRadialAngleEffect | func_150C16C0 | 174 | 76 |

Run python3 -B scripts/verify-game-exponential-and-radial.py under WSL for fresh IDO comparisons, guest cases, connected callers and native SDK32 controls.

## Exponential approximation

The pool at D_800990A0 contains ln(2), the maximum finite binary32 value and another copy of ln(2). IDO warns about the upper bound but emits the correct 0x7F7FFFFF. The second copy of ln(2) must retain its separate address. The frame-free routine ends before three alignment words.

The finite guest model passed 498 cases, visiting 80 of 81 words. The power routine at 0x1504A400 passed 35 cases through its five-word call window. The SDK32 harness passed 498 cases with eight negative controls per profile. Exceptional inputs and hardware floating-point status are outside this finite model.

## Radial effect

The five coefficients begin at D_800A01F0. The 296-byte frame and all 21 relocation sites match. The guest model passed 510 cases covering 172 of 174 words. Both unreachable break instructions match statically. The callback pointer at 0x8008AA08 and all four registry caller bodies match retail. The connected replay passed 384 cases and forwarded 352 calls per stream. The native harness passed 502 cases per profile and rejected the coefficient, timing and payload mutations. Service calls were modeled. No live gameplay was tested.

## Production checks

Both native suites used -O0, -O2 and -O3 with UBSan. Both production objects match their independent private builds. The two neighboring radial functions and all 1,473 unrelated object hashes are unchanged. The independent and production ELF files match one another. Against the preceding build, 185 ELF bytes differ in symbol and string table order, with 22 symbol positions changed. All 20,292 symbol records and all other ELF bytes are preserved. The map, decompressed image and progress CSV are unchanged.

All 5,919 linked functions match without drift. The audit retained 132 assembly slots. The full 67,108,864-byte US ROM matched SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a. The 90,347 remaining guards cover 1,091 Game, 57 Init and one Debugger function.
