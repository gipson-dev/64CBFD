# 3046. Actor trail from two transformed points

2026-12-14 · N406 · Game · [func_151D09A8](../../conker/src/game/generated_1FA770.c#L939)

## What changed

Replaced one zero-return placeholder with `void func_151D09A8(struct127 *actor, u8 channel, s32 context)`. The original slot spans `0x151D09A8` through `0x151D0ED7`. The previous build differed in 328 of 332 words. All 332 now match in the production ELF.

[func_15071A34](../../conker/src/game_981E0.c#L1878) passes the current actor, channel 255 and context 1. Its complete 12-word slot matches, including the call at `0x15071A4C`. The scan found no other direct caller or aligned pointer. All ten providers at the twelve outgoing call sites match in full.

- A missing matrix ends the call. Otherwise the routine transforms two points with the matrix at offset `0x80`, subtracts the origin from the endpoint and queries the ground.
- Each emitter gets a radius of 750. A failed basis calculation ends the routine after both emissions. On success the radius becomes 1,000. Unsigned random draws select five to ten attempts and a shared lifetime of 40 to 50.
- Each attempt draws the velocity scale and rate before allocation. The allocator copies a 112-byte descriptor with 109 initialized bytes. Only a successful allocation requests an attachment and writes its pointer at offset `0xA8`.

## Matching evidence

IDO emits the original 488-byte frame and 332 instructions. **287 words match directly**. The 67 expected-word guards cover 45 scheduling differences and 30 literal bindings with eight overlapping sites. There are no register substitutions, inserted instructions or alignment words. The checks follow the executed order across the call delay slot and verify the independent stack stores. All 443 earlier guards in this owner stayed fixed.

Both padders reproduced the object built with the original assembly substituted into the same owner. All 51 neighboring functions remained unchanged. The tests checked 48 relocations, 18 data addresses and 15 independent GNU links across five layouts. Changes to individual words, bindings and stale guard inputs were rejected. The same six pre-existing IDO pointer warnings remain.

- **MIPS** — The original, compiler and padded streams ran 76 cases each, including 26 through the caller in each stream. The harness also checked 1,785 interrupted prefixes and detected 22 instruction mutations. It accounts for the different order of independent stack writes when comparing intermediate states.
- **Native** — The 32-bit harness ran 38 vectors at each of three optimization levels with strict aliasing and UBSan traps. All 114 runs passed, including 39 through the C caller. All 36 deliberately altered builds failed the checks. Both harnesses control the external services. Visual behavior and hardware remain untested.
- **Build** — Seven fresh tests passed in each tools environment. The second ran in an isolated overlay. Fingerprints covered 11,196 unchanged helpers and fixtures. The broader prior suites were reused. The isolated and production Make builds each compiled only this owner.
- **Image** — The production ELF matched both the independent substitution link and the prediction, with no excluded bytes. The 1237 changed bytes comprise 1100 in this routine and 137 in metadata across 27 symbol permutations. ELF size, the other 1,454 objects, 5,947 other named functions, 189,088 protected data bytes and conversion rows stayed fixed.

Production ELF SHA-256 `c5c8d07035c1cb98397a7abb7e8743777500ce6b06806077d9b4164e5a7366f7`

Private evidence archive SHA-256 `5041e5defc09c27be7335cf67cb387342dd0f203fd9b7577f5f1f49211dd001a`

The graph refresh covers the owner, its tools and the validated call sites. The sampled PC-port scene still has an empty stub. Which scene source the active host build uses remains unverified. No host files, Release artifacts or saves changed.

## Progress and next function

Total **5,006 / 5,527 (90.57%)**. Game **4,333 / 4,854 (89.27%)**. Init remains **492 / 492** and Debugger **181 / 181**. Zero functions have address drift and 521 still differ. **245 more** matches reach the 95% threshold of 5,251.

Ten zero-return placeholders remain in this file. [func_151D197C](../../conker/src/game/generated_1FA770.c#L1300) has a 72-byte frame and differs in 183 of 199 words. It has no direct calls in either direction. The word at ROM `0x22ED5C` is `D_8008A284[6]`. The [dispatcher](../../conker/src/game/generated_174BF0.c#L88) and pointer match retail. When flag `0x10` is set, action 6 reaches the indirect call at `0x15147898` if the actor has not expired. The table expects `s32 (*)(u8 *)` and zero marks the actor expired. Trace the linked data at actor offsets `0x94` and `0x98` before reconstructing this callback. This audit adds no matching credit.
