# 3170 – Segment emitter `func_150EAB10`

2026-12-17 · Game · US · `conker/src/game/generated_117490.c`

The former zero-return placeholder now matches all 197 retail words. The ten neighboring slots stayed byte-identical. All eleven functions in this translation unit now match.

## What slot 44 does

`func_15149264` calls the emitter through `D_8008A4E8[44]` at `0x151492B0`. The pointer at `0x8008A598` matches ROM offset `0x22F058` and the entry in `conker/asm/data/22EF80.rodata.s`. The dispatcher passes a single record pointer. The callback returns void.

The first random draw varies the rate added to the accumulator. Each iteration above 1.0 consumes one unit, even when the speed or distance is zero or allocation fails. A separate draw for each endpoint varies both its X and Z coordinates. The low bit of the integer draw selects the origin. Starting at the far endpoint reverses the normalized velocity. The emitter scales the velocity by speed and saves distance divided by speed as the remaining duration.

The eleven arguments to `func_151602C0` include a type 2, subtype 19 header, truncated position, alpha followed by RGB, and a 64-byte payload size. On success the emitter copies the motion packet to offset `0x18`. Its layout agrees with the adjacent updater `func_150EAE24`. The query result starts with a height of −10000.0. The native checks compare the initialized fields only. The guest model also checks the copy of the untouched stack bytes.

## Match and verification

- US ROM `[0x117FC0, 0x1182D4)`, virtual range `[0x150EAB10, 0x150EAE24)`. The original stub differed in 187 words. The C implementation emits the 256-byte frame and 11 relocations. No word guards, omissions, insertions or trailing alignment words were needed. The eight existing neighbor guards are unchanged.
- The Makefile binds the single four-byte height literal to `D_800A1460` at ROM offset `0x245F20` for this object only. Twelve independent links across four placements verified relocation behavior.
- Both the compiled and retail instruction streams passed 616 behavior cases, 192 dispatcher cases and 1,152 connected cases each. The connected runs exercised both original random generators, the effect factory and `memcpy`. Simulated allocation and release calls covered success and failure at each allocation step. There were 569 paired access-fault checks.
- Execution reached 196 of 197 words. Both routes around the duplicate load at zero-based word 120 skip it. The static comparison includes that word. The checks detected 19 instruction mutations and ten source mutations. Native tests passed 154 cases at each of `-O0`, `-O2` and `-O3`.
- The isolated and installed suites each passed 402 tests. Both tool namespaces passed their focused checks. The shared dependency check rehashed 11,433 helpers and fixtures.
- Ordinary Make recompiled only this unit. All 1,454 other objects and 5,947 other named functions were unchanged. The production ELF matched the independent link and prediction, including protected data. The 606 changed bytes consist of 587 code bytes and 19 symbol and string table bytes. There was no address drift. A second build check needed no compilation.
- Production ELF SHA-256 `8e7e2e4420b237e70ab1263c91078149b2cd12a980698ef624d932fcc6e004f4`. Private qualification archive SHA-256 `e9d51e4f3454948fa529791c527121df3af371fc0dd3337d7ed1d9423c036445`.

## Progress and next work

Total **5,134 / 5,527 (92.89%)**. Game **4,461 / 4,854 (91.90%)**. Init and Debugger remain at 492/492 and 181/181. All 393 remaining differences are in Game. Another 117 matches reach 5,251.

The sampled PC port source still has an empty callback. No port, release, save or gameplay changes were made. The checks establish the US decompilation match only.

The next candidate is `func_151DC97C` in `generated_209B50.c`. Slot 91 points to it and all 14 direct call sites have exact providers. Its 281-word slot still differs in 266 words. It receives no matching credit here.
