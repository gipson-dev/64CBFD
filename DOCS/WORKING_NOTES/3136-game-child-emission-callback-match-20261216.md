# 3136. Child emission callback

December 16, 2026 · [Source](../../conker/src/game/generated_113D60.c) · [Tests](../../tools/tests/test_game_child_emission_callback.py)

## Result

`func_150E8D5C(u8 *record)` now matches all 224 words (896 bytes) in the production ELF. The previous build differed in 213 words. The new frame is 264 bytes, down from 288. This adds one exact C function. Of the 29 slots in this file, only `func_150E93DC` still differs.

## Binding and behavior

`func_150E8B1C` requests type 0x34 through `func_15149130`. The dispatcher in [game_1765E0.c](../../conker/src/game/done/game_1765E0.c#L49) calls through `D_8008A4E8` at PC 0x151492B0. Slot 52 at 0x8008A5B8 (ROM 0x22F078) holds 0x150E8D5C. There is no direct JAL to this callback. All 14 outgoing JAL sites resolve to five byte-exact providers.

The first random draw precedes the rate and accumulator reads. The 24-byte payload begins at record + 0x28. A strict comparison against 1.0 controls emission. Two independent integer draws select flag bits 0x80 and 0x40. The callback samples the parent position after the spherical helper and reads the record metadata after the last float draw. A successful allocation receives the four-byte bonus at offset 0xA8. A failed allocation still consumes one unit of progress.

## Compiler and linker checks

IDO emits 224 words. Of those, 208 need no special handling. The other 16 are the high and low address references for eight float literals at 0x800A1390 through 0x800A13AC. The compact pool starts with a different function's literal at 0x800A1350. Checked relocations map offsets 4 through 32 to the intended retail constants while preserving that first literal and its references. No instructions were inserted, removed or reordered by the patch table.

- Checked 32 relocations, five link placements and all 28 neighboring slots. All 16 stale patch controls failed as expected.
- Ran 256 guest executions each for retail and raw IDO output across 128 cases and two stack alignments. The only unvisited instruction was the divide trap for the constant divisor 119. The guest observed that the bonus and angle period persist while six other literals reload. All 35 behavior-changing controls failed as expected. Flipping a flag bit already set by the base mask had no effect, so the controls clear the two selected bits individually.
- Ran the native fixtures at both optimization levels. Both the isolated and installed suites passed 278 tests each. Rechecked 11,403 unchanged helper and fixture fingerprints. Broader historical suites were not rerun.
- Ordinary production Make invoked IDO once. The resulting ELF matched the independent prediction with no exclusions. The 681 changed bytes consist of 680 code bytes and 1 byte of symbol size metadata. All 1,454 other objects and 189,088 protected data bytes stayed identical.

## Checkpoint

Total **5,100 / 5,527 (92.27%)**, Game **4,427 / 4,854 (91.20%)**, Init **492 / 492**, Debugger **181 / 181**. Zero address drift, 427 different. Reaching 5,251 needs 151 more matches at this denominator.

The sampled PC-port scene output still has an empty callback. Its relationship to a running build is unverified. This change makes no gameplay or host-port claim.

- Production ELF SHA-256 `51bb9db150cb9db8581f42f2d1fb2e568b49af2e8836acb681d8001039974094`
- Private evidence archive SHA-256 `890a9f7db2c7955bfb328e2c9e7c09a875c4cdc0edac38f9f23941ac8b9c7802`
