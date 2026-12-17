# 3179. Surface particle emitter

2026-12-17 · N545 · Game · `func_150CF140`

Replaced the zero-return placeholder in [generated_FC5F0.c](../../conker/src/game/generated_FC5F0.c). Previously 199 of the 209 words differed. The full 836 bytes at `0x150CF140..0x150CF484` (end exclusive) now match ROM offset `0xFC5F0`. **All 25 functions in this file now match.**

## Dispatch and lifetime

The 45-word dispatcher `func_15149264` calls through `D_8008A4E8[58]` at `0x151492B0`. Its pointer at `0x8008A5D0` matches ROM offset `0x22F090`. The callback takes the record as its only argument. No direct caller was found. The 14 direct calls it makes resolve to six byte-exact routines.

The payload at record offset `0x28` stores the owner, a copy of the owner's ID and a floating-point accumulator. An inactive owner or a different ID at offset `0x3B` expires the record by setting the signed lifetime to −1. When the word at owner offset `0x1D4` is zero the callback leaves the lifetime and accumulator alone.

Otherwise, it adds `(0.06f + draw * 0.0704f) * D_800BE9A4` to the accumulator and queries the actor's bounds and ground data. Both queries run even if the accumulator stays at or below one. Each iteration above one subtracts one after submitting a particle, including when allocation fails.

## Vectors and surface data

Each particle uses five integer draws and three floating draws. Keeping the first integer's low byte in a 32-bit heading reproduced the original mask, transfer and sign extensions. Both vectors use this heading.

| Operation | Inputs |
| --- | --- |
| Position | Pitch −64 through 11 and the mean of the two extents. Add the owner's center to the resulting vector. |
| Velocity | Pitch −56 through −3 and a length of `draw * 1.443000078f + 2.268000126f`. |
| Constructor | Type 5, randomized scale, duration 30–50, alpha 100–255, size, ground data, priority and context. |

The twelfth argument to `func_151D9014` holds a pointer in one o32 word. Its assembly wrapper file declares this argument as `s32`. The callback uses a pointer locally because the original instructions pass the address of the 36-byte stack buffer. The constructor loads that word at `0x151D93B0` into `a2` for `func_15130280`. The receiving routine copies nine words to result offset `0x80` when allocation succeeds and the pointer is present. A separate 120-case test executed that routine with allocation and memcpy modeled, including the null pointer and failed allocation paths.

## Literal pools and relocation checks

IDO emitted 209 words, a 280-byte stack frame and 28 relocation sites. Placing the recovered definition after the existing functions keeps their six constants at `D_800A0860`. The two rate coefficients refer directly to `D_800A0840` and `D_800A0844`. The compiler packs the four loop constants after the existing constants, while retail places them at `D_800A0848..D_800A0854` before an eight-byte gap.

Eight checked relocation rows bind the four high and low pairs to those original symbols. All other 201 words are unguarded. No instructions were added or dropped. All 59 existing guard rows for this file were preserved. Both padders agreed across 15 GNU links at five placements. Each new guard rejected a stale instruction and a stale relocation.

## Verification

| Check | Result |
| --- | --- |
| Guest execution | 1,049 cases per stream, covering 205 of 209 words. Word 30 duplicates the load in the taken branch's delay slot and is bypassed. The other three are division traps with nonzero constant divisors. |
| Dispatcher | 384 cases per stream, including expiry, revival and release |
| Access faults | 486 paired interruptions with the same memory and call prefixes |
| Original RNG routines | 768 connected cases per stream with an independent seed calculation. Bounds, ground, vector and constructor calls used models. |
| Native C | 146 cases at each of `-O0`, `-O2` and `-O3` |
| Negative controls | 21 guest mutations and 10 source mutations detected |
| Regression suites | 429 tests passed in each of the isolated and installed runs |

Ordinary Make recompiled one owner. The installed ELF matched the private Make build, the link with original assembly substituted and the independent full-image prediction with zero exclusions. The 1,001 changed bytes comprise 643 target code bytes, 154 symbol table bytes and 204 string table bytes. Thirty symbol positions changed. Only the target size changed. All 1,454 other objects, 5,947 other named functions and 189,088 protected bytes across 720 owners stayed fixed. The final dry run requested no compilation.

The shared audit covered 11,451 unchanged helper and fixture files. The separate tools checkout remained untouched. The sampled host source has an empty stub. Active port build provenance and visible gameplay remain unverified. The host project, Release and saves were left alone.

| Evidence | SHA-256 |
| --- | --- |
| Installed ELF | `35646f799223c408f33a72727fbcb06dce78ff5599396a9d07f6510b302e3377` |
| Private qualification archive | `c3f3ea63b0fd97784c540b30239822b1988b45d3637b0ab476b2e676ec9bde41` |

## Progress

The production recount gives **5,143 / 5,527 (93.05%)** overall and **4,470 / 4,854 (92.09%)** in Game. Init and Debugger remain exact. All 384 differences are in Game, with zero address drift. Another 108 matches reach the 5,251 needed for 95%.

Next, qualify `func_151929A4` in slot 20. A private draft matches all 233 words with the five literals bound at `D_800A8180`. Its five neighbors are unchanged. Check the owner motion lookup, descriptor writes, allocation failure and four-byte payload copy before adding credit.
