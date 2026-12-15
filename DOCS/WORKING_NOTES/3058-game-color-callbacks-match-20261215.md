# 3058 - Three color callbacks

The 2026-12-15 production build replaces the three zero-return callbacks in [generated_18A8F0.c](../../conker/src/game/generated_18A8F0.c) with named RGB calculations. All **526 words** match directly from C. No new guards, compiler overrides, assembly providers, insertions or omissions were needed.

| Callback | ROM start | Frame | Words | Target |
| --- | --- | --- | --- | --- |
| `func_1515F338` | `0x18C7E8` | 24 bytes | 163 | RGB (97, 96, 98) |
| `func_1515F5C4` | `0x18CA74` | 24 bytes | 163 | RGB (229, 253, 160) |
| `func_1515F850` | `0x18CD00` | 48 bytes | 200 | RGB derived from the current sine phase |

## Behavior and calling convention

A channel moves halfway toward its target on each update. If the floating value already equals its target, the routine retains the previously published byte. The third callback samples the sine before advancing and wrapping the phase. Declaring the wave first and keeping the bytes together in a three-element array reproduced its stack layout.

`func_1515F270` calls `func_1515F2E8` from slot 1 of `D_8008B090`. The latter checks byte `0x3B` for 1 and accepts selectors 0 through 2 at offset `0x1C` of the second argument. The three entries of `D_8008B0C0` each save both incoming registers. The C dispatcher now forwards both pointers explicitly. Both dispatchers retain their exact instructions.

The alternate source was useful for identifying the formulas. Its final arguments disagreed with the original register assignments. The original calls `func_1515D4D4(red, green, blue, 0)`. A higher existing priority prevents publication while the floating accumulators continue to advance.

## Evidence

- Two compact stages and both padding paths preserved the 32 neighboring functions. The generated owner and an independent substitution of the three original assembly routines are byte-identical. Five layouts passed 40 GNU links, 90 target comparisons and 39 individual relocation controls. The owner retains its existing pointer warning in `func_1515FBC4`. No new warning appeared.
- The SDK32 harness ran 19,008 executions across 576 vectors, 11 paths and three optimization levels. It used the actual dispatchers, priority setter and phase wrap with controlled sine outputs. All 36 negative controls failed as intended. Nine probes separately checked the forwarded arguments.
- The MIPS tests ran 4,608 full executions and 1,546 interrupted executions. They connected both original dispatchers, the setter, sine and phase wrap. The three unvisited words in each callback are repeated register transfers after unconditional branches. No local branch targets those words. The connected sine coverage is partial. These tests exercise the emulator's conversion model and make no hardware claim.
- Focused regressions covered 3,939 distance-trigger cases and 2,050 color-phase cases, plus 864 parent calls and 16 connected service runs. The color-phase cases covered all 256 byte values. Both tools copies passed eight fresh tests and the installed-image check. A separate isolated copy protected the dirty sibling checkout. The shared check fingerprinted 11,308 prior files. Historical broad suites and the private Make receipt were reused.
- Normal production Make invoked IDO once. The private build, independent original link, predicted image and installed ELF agree. The next dry run required no IDO invocations. All 1,454 other objects, 5,945 other named functions and 189,088 protected data bytes across 720 owners remained fixed. The 56,471 existing guard rows and conversion rows stayed unchanged.
- Of 1451 changed ELF bytes, 1427 are instructions and 24 are metadata. The symbol table accounts for 16 bytes and the string table for eight. The two names `D_800A6530` and `D_8009D680` exchanged order with their definitions intact. Only the three callback sizes changed. Seven predictor mutation checks passed with no image exclusions.

The production ELF SHA-256 is `4db5b1153fcdf1044126c3ac9a4d4dda6e478b716ee689f6dae1c28c5d3ff4af`. The replay archive SHA-256 is `a4e026dfb47bdc7825cbdc1a7c3977e7e7f56bcf89931eb6c1a969f8e70cc779`. See the [experiment](../../tools/experiments/game_color_callbacks_1515f338_match.py) and [tests](../../tools/tests/test_game_color_callbacks_1515f338_match.py).

The sampled PC scene still has empty versions of the three callbacks and their inner dispatcher. Active host provenance remains unknown. No host source, Release build or save was changed. Gameplay remains unverified.

## Handoff

The installed count is **5,020 / 5,527 (90.83%)** overall and **4,347 / 4,854 (89.56%)** in Game. Init remains 492 / 492 and Debugger 181 / 181. Zero address drifts and 507 differences remain. Another **231** exact matches reach 5,251.

Investigate `func_1515E888` in the same file next. The 191-word slot has 175 differences and a 112-byte stack frame. Its only direct helper is the exact `func_1515E278` at offset 88. The original caller `func_15130A9C` calls it at `0x15130FB0`. The current caller does not reproduce that site. Qualify the original call independently and keep the caller uncredited.
