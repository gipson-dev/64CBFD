# 3063. Replaying a view's light packets

2026-12-15

[`func_1515E544`](../../conker/src/game/generated_18A8F0.c#L451) matches all **209 words directly from C**. It replaces a zero-return placeholder that differed in 206 words. The 836-byte slot starts at `0x1515E544` (ROM `0x18B9F4`) and ends immediately before `0x1515E888`. The compiler emits the original 16-byte stack frame. The patch ledger is unchanged.

| Section | Byte-exact C | Address drift | Still different |
| --- | ---: | ---: | ---: |
| Total | 5,025 / 5,527 (90.92%) | 0 | 502 |
| Init | 492 / 492 (100%) | 0 | 0 |
| Game | 4,352 / 4,854 (89.66%) | 0 | 502 |
| Debugger | 181 / 181 (100%) | 0 | 0 |

The 95% threshold is 5,251 matches with this denominator. **226 more** reach it.

## How the command stream works

The [selector](3062-game-light-selector-match-20261215.md) records the number of lights in the low seven bits. Bit 7 requests an extra fixed light. The replay routine sets the light count, emits the per-view records in order, inserts the fixed light when requested and appends the final dynamic and ambient records. Even a zero count emits the last two records. The return value points past the last command.

The page byte at `D_800BE9C0` is loaded after each dynamic command header. A test places the output eight bytes before that byte, so writing the first header for a light changes the page used for its address. Caching the page before the loop would change the result.

## Recovering the original code

The earlier private attempt generated a 24-byte frame. Using a bounded signed index for the record offset before adding the 32-bit base address recovered the 16-byte frame. Expressing the two trailing destinations as 48 bytes plus the one-based record offset recovered the full length. The six remaining differences disappeared when the byte offset was added to the base in retail operand order.

The [Makefile](../../conker/Makefile#L475) takes both lighting functions from the same normal-unroll compilation. The primary compilation still preserves the point-color shader's byte loops. The renderer now declares the stride and packed count as `u8`. Its 14 raw functions and padded object stayed identical.

## Caller checks

All six original call sequences were checked through their delay slots. The 810 cases vary count, stride, page and slot. These checks exercise argument construction with seeded inputs. The two unfinished callers use ROM instructions only.

| Caller | Call site | Current full slot |
| --- | --- | --- |
| [`func_150311C4`](../../conker/src/game/generated_5D2C0.c#L498) | `0x15031548` | 468 words differ |
| [`func_150368C4`](../../conker/src/game/generated_63A20.c#L9) | `0x15036AF0` | 228 words differ |
| [`func_1510B9D0`](../../conker/src/game/generated_138520.c#L325) | `0x1510BEDC` | Exact |
| [`func_151135C4`](../../conker/src/game/generated_13D350.c#L250) | `0x15113688` | Exact |
| [`func_151462C8`](../../conker/src/game_16EE20.c#L1955) | `0x151463A0` and `0x151463EC` | Exact |

## Verification

- The [regression tests](../../tools/tests/test_game_light_replay.py) compare the unguarded object, padded object and installed slot with the original. All 209 instructions ran across 3,162 guest cases. A separate 32-bit native fixture checked 3,162 cases, including wrapped addresses and every packed count. Five deliberate faults and the page alias test exercise the sensitive paths.
- All eight relocation sites passed independent checks across 20 GNU links and five layouts. Both padding paths preserved all 34 neighbors. The earlier selector's connected, native, raw and linked checks passed again.
- The private Make build, original assembly substitution, independent full-image prediction and production Make agree. Only 616 instruction bytes and 2 symbol-size bytes changed. Seven corrupted images were rejected. The other 5,947 named functions and 1,454 objects stayed fixed, as did 189,088 protected bytes across 720 owners. The progress CSV files are unchanged.
- The focused suite ran before and after installation in the embedded tools setup and an isolated copy. Shared checks passed in both. The existing standalone checkout retained its local changes. Prior broad suites were reused with 11,335 shared file fingerprints checked.
- The sampled PC-port output still contains placeholders. No host, Release or save files changed. The tests establish binary and command-stream behavior. Gameplay and hardware verification remain open.

## Next caller

Both lighting helpers used by `func_150311C4` now match. Recover its 280-byte frame and verify replay at `0x15031548` and selection at `0x150315D0`. Neither unfinished caller receives credit here.

Private evidence is under `conker/build/game-next-function-1515e544-n423-private`. Production ELF SHA-256 is `fe7b4c062d5b86564d2452d73b40f2a604dfe0d4b4f77756f2d13679669906ed`. Pre-installation archive SHA-256 is `0bd1dc6b29a307339219a162377fc79766cd8deda16dddce272dea695294d346`.
