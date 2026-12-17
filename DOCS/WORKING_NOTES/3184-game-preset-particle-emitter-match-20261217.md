# 3184. Preset particle emitter in slot 31

December 17, 2026 · Game · `func_150E114C` · `conker/src/game/generated_10E240.c`

## Record and behavior

The [preset factory](1912-preset-effect-payload-direct-match-20261031.md) copies a 16-byte payload to record offset `0x28`. The callback reads the preset index, resource pointer and visibility handle, and uses the factory's final zero as a floating-point accumulator. The dispatcher `func_15149264` passes the record at `0x151492B0` through `D_8008A4E8[31]` (VA `0x8008A564`, ROM `0x22F024`). It ignores the return register. There are no direct callers. All nine direct calls from this callback resolve to five byte-exact providers.

The first random draw gives a rate of `(204 + 159 * draw) * 0.001`. The callback adds the rate times the frame step to the accumulator. A value of exactly one waits for another update. Above one, the callback builds a mask through the last view index and tests the halfword at handle offset two. A hidden effect drains whole emissions without transforming endpoints or allocating particles.

For a visible batch, `func_15145CD0` transforms the two points selected by the same index in `D_800A0FE4` and `D_800A0FFC`. Every particle starts at the first point. The displacement to the second point, scaled by a fresh random factor, supplies its acceleration. Three integer draws select two render bits and a lifetime of 50 through 66. Two float draws control square size and displacement scale. Successful allocations receive a four-byte payload at offset `0xA8`. Failure still consumes one emission.

## Matching and verification

The former zero-return stub differed at 252 words. IDO now emits all 263 instructions with the retail 304-byte frame. The compiler places 228 words directly. The other 35 move within three scheduling regions, including nine guards involving relocations. The source-to-retail permutation uses each compiler word once, with no insertion or omission. Moving the mask update onto its own line removed two guards from the prior draft. The generated owner binds five floats at `D_800A1014`. Both padding paths and 15 links across five placements agreed. Each stale-word and stale-relocation control failed as expected at all 35 guarded offsets.

The 265-word slot includes two trailing zeros. Both neighboring slots stayed fixed. Two of three owner slots now match, with `func_150E0D90` still open.

- The raw and retail streams each passed 1,044 guest cases. Both reached 262 instructions. The remaining instruction traps on a zero divisor, which cannot occur with a divisor of 17.
- Another 384 cases exercised the original dispatcher, including expiry, revival and release. In 768 cases the original integer generator, float generator and copy routine ran against an independent seed model. The transform and factory used controlled stand-ins.
- All 650 paired access interruptions agreed on public memory, calls and call snapshots. At cut 61 in the combined mutation case, the raw floating-point status was `0x4` and retail was `0x1004`. The inexact cause bit differed temporarily in the raw stream. Call boundaries and final status agreed. This check makes no claim about identical intermediate registers or fault PCs.
- The native 32-bit harness passed 225 cases at each of `-O0`, `-O2` and `-O3`. The checks caught 22 guest mutations and ten C mutations. The isolated and installed suites each passed 432 tests. The tools audit rechecked 11,461 unchanged helpers and fixtures.

Production Make recompiled one owner. The complete ELF agreed with the isolated build, the independent prediction and the original assembly substitution link. Of 850 changed bytes, 829 are in the callback. The remaining 21 comprise ten symbol-table bytes and eleven string-table bytes from the function size and three reordered names. All other 1,454 objects and 189,088 protected bytes across 720 owners stayed byte-identical. Make still reports existing duplicate recipes for unrelated owners. A follow-up dry run requested no compiler invocations.

| Evidence | SHA-256 |
| --- | --- |
| Installed ELF | `e63aa2194b22d062676090ccf4d5b8926434a19514bd30bc4f17dd67c9b8f017` |
| Private qualification archive | `92af99663091e3ae4c95a186b72d62026bc4819722d259b870ee23eed20c38c0` |

The sampled PC-port source still has an empty callback. The active port build's provenance remains unverified. No host source, Release artifacts, saves or separate tools checkout were changed. These checks cover the decompilation build and modeled execution only.

## Progress

**5,148 / 5,527 (93.14%)** overall and **4,475 / 4,854 (92.19%)** in Game. Init and Debugger remain exact. All 379 differences are in Game, with zero address drift. Another 103 matches reach the 5,251 needed for 95%.

Next, qualify `func_150D54C8` in slot 56. Its 297-word slot differs at 284 words. All thirteen direct calls resolve to byte-exact providers. It receives no matching credit here.
