# 3048. Height fade in `func_151CDB94`

2026-12-14 · Game · N408

[The C callback](../../conker/src/game/generated_1FA770.c#L1595) replaces a zero-return placeholder that differed in 138 of 163 words. The original 24-byte frame and the entire slot match at `0x151CDB94` through `0x151CDE1F` (ROM `0x1FB044` through `0x1FB2CF`). The compilation profile is unchanged.

## Behavior

The [dispatcher](../../conker/src/game/generated_174BF0.c#L88) uses the `s32 (*)(u8 *)` entry at `D_8008A284[7]` when flag `0x10` is set and the actor is active. The original table word at ROM `0x22ED60` maps to `0x8008A2A0`. The indirect call at `0x15147898` checks the return value to decide whether the actor expires. The callback returns one, including when the signed count is nonpositive or the first and last heights coincide.

The pointer at actor offset `0x94` selects a circular array of 28-byte samples. The callback walks forward from the oldest index at `0x2D` to the next free index at `0x2E`, wrapping at the byte capacity at `0x25`. It measures the absolute height span between the first and last samples. Each individual height offset keeps its sign.

The first 19.7% of that span fades in. The last 10% fades out. The middle stays at 255. The code reads a float at sample offset 4 and writes a halfword at offset `0x14`. The native conversion handles invalid values explicitly to reproduce the guest's low byte of `0xFF`.

## Matching evidence

- **Compilation** — IDO matches 162 of 163 words after resolving the three literals. Placing the definition at the end of the file kept the previous literal offsets stable. The new values occupy the last 12 bytes of the existing 112-byte compiler pool. The linker retains the original data owners.
- **Guards** — Six expected-word checks bind three high/low pairs to `D_800AAFE4`, `D_800AAFE8` and `D_800AAFEC`. One check at `+0x10C` restores the original source operand order of a floating-point multiply. All seven stale-input controls failed as expected. The 510 previous guards for this file are unchanged.
- **Object and linkage** — Both padding paths matched the assembly substitution across the whole object. All 51 neighbors held. Three object forms passed 15 GNU links over five address layouts. The checks rejected 163 word changes, 12 wrong data bindings and three dispatcher or table mutations. The full 100-word dispatcher matches.
- **MIPS** — The three streams passed 2,274 executions across 758 profiles and 1,551 interrupted runs. Removing any of the three halfword stores failed the independent result check. Tests reached 153 of 163 instructions. They missed duplicate words 9 and 35 and the successful unsigned conversion retry paths at words 90–93 and 136–139.
- **Native** — The 32-bit harness ran 352 vectors directly and through the C caller at three optimization levels with strict aliasing and UBSan traps. All 2,112 runs passed. All 24 altered builds were detected.
- **Replays** — Each tools environment passed seven focused tests. The sibling run used an isolated overlay. The checks fingerprinted 11,214 unchanged helpers and fixtures. Prior broad suite results were reused.
- **Production** — Make rebuilt one owner. The full ELF matched the private build, independent assembly link and prediction. Of 438 changed bytes, 436 were in this function and 2 in metadata. There were no exclusions or symbol permutations. All 5,947 other named functions, 1,454 other objects, 189,088 protected bytes across 720 data owners and conversion rows stayed fixed.

Production ELF SHA-256 `43479c2c48cfbade37ebd2b4a506def3ec302624a435a6d56ae39d4e61e047dd`

Private evidence archive SHA-256 `1031b6b9c0ab944feb96dad6da609f0e84cbbe3158a235ca000e80aca74dcb71`

The scoped graph refresh covers this file, its focused tools and the callback registration. The sampled PC-port scene contains an empty stub. Its use by the active host build remains unverified. No PC-port files, Release artifacts or saves changed. Gameplay and hardware testing remain separate.

## Progress and next function

Total **5,008 / 5,527 (90.61%)**. Game **4,335 / 4,854 (89.31%)**. Init remains **492 / 492** and Debugger **181 / 181**. Zero functions have address drift and 519 still differ. **243 more** matches reach the 95% threshold of 5,251.

Eight zero-return placeholders remain in this file. [`func_151D15D0`](../../conker/src/game/generated_1FA770.c#L1292) differs in 227 of 235 words and has a 120-byte frame. The [second callback table](../../conker/src/game/generated_174BF0.c#L77) selects it at `D_8008A23C[17]` (ROM `0x22ED40`, call at `0x15147820`). Its sole direct call at `0x151D1700` reaches the matching `func_15144528`. The [range helper](../../conker/src/game_16EE20.c#L1289) takes three floats. The call loads the updated value into `$f12` and 8192.0 into `$f14`. At `0x151D16DC`, `mfc1` copies the 0.0 lower bound from `$f18` into `$a2`. Preserve that O32 argument placement and test both range boundaries before restoring the callback. This inspection adds no matching credit.
