# 3093. Channel vertex emission

December 15, 2026 · `func_1500AF08` · `conker/src/game_36680.c`

The 748-byte slot starts at ROM offset `0x383B8` and spans `[0x1500AF08, 0x1500B1F4)`. The placeholder differed in 182 of 187 words. All **187 instructions** now match directly from C. The function needs no alignment words, guards or compiler changes.

## Calling convention

The five exact callers are `func_1500B1F4`, `func_1500B714`, `func_1500B8F4`, `func_1500BAB8` and `func_1500BC7C`. The sixth call at `0x1500B668` is visible in the original `func_1500B3B0`. Its production slot is still a placeholder.

The original nine argument words are promoted. A narrow prototype at the call sites changed four callers and broke an existing guard. Using word parameters throughout instead left differences at words 26, 31 and 72. The old-style definition preserves the calling convention and lets the compiler narrow x in a register and read y, z and flags from stack offsets `0x42`, `0x46` and `0x4F` after the 48-byte frame allocation.

## Vertex layout

The unsigned comparison reserves the final slot by returning capacity minus one when the index reaches that value. The capacity comes from a halfword at offset `0x18` of the object pointed to by `D_800B0DF0`. A zero capacity wraps the comparison limit to `0xFFFFFFFF`. The tests reproduce that edge case using allocated memory.

| Byte offsets | Contents |
| --- | --- |
| 0–5 | Three signed 16-bit coordinates |
| 6 | Texture shifted left five bits, combined with the channel |
| 7 | Selector 60 for states below 2, otherwise four times the channel plus sequence parity or the low two index bits |
| 8, 10 | Preset and flags |
| 9, 11 | Retained bytes |
| 12, 13 | Scaled channel values |

Zero spread shifts both signed values right by two. Otherwise the first signed remainder contributes to a scale based at 256. Preset flag 4 enables a second draw and a further fourfold adjustment. The add/subtract pair uses unsigned arithmetic to model 32-bit wrap. Both calls to `func_151EF610` bind to its exact assembly implementation. Its logical right shift gives a nonnegative result. Negative fixture returns deliberately exercise signed division outside that range.

## Verification

- The stock five-stage recipe preserved the other 81 padded functions, the pools and all existing guards. All 22 relocation sites matched across five placements and 15 GNU links.
- The guest exercised 1,680 cases and 181 of 187 instruction positions. Two unreachable loads and four division traps were outside the executed paths. The 32-bit native fixture checked 5,120 combinations including full buffers, retained bytes and all 16 channels.
- The first native fixture lacked type definitions under the freestanding compiler. The corrected fixture declares the scalar types and extracts the actual structures and body from source. Both isolated and installed runs passed 98 tests and detected 18 deliberate changes. Shared checks fingerprinted 11,362 unchanged helpers and fixtures. The separate tools checkout was checked through an isolated overlay to preserve its local edits.
- Production Make compiled one owner. A second dry run scheduled zero compiler calls. All 1,454 other objects, 5,947 other named functions and 189,088 protected data bytes across 720 owners stayed fixed.
- The full ELF matched the prediction without exclusions. Of 564 changed bytes, 562 were code and 2 were symbol size metadata. Seven negative controls tested the prediction.
- The eight sampled generated host functions remain empty. The tests simulate random draws. Gameplay and hardware behavior remain unverified. The host Release build and saves were untouched.

Baseline commits `45b3e9be` (consumer) and `358bc889` (tools).

Production ELF SHA-256 `7fa2afa54ed93709f9b6fb9a5c4f15c4e51e083979421921be8211881de51158`

Private archive SHA-256 `f94037ae2eb1d7418cbade902616af0b6b72a973164632debd34d7de096dd23e`

## Recount and next step

Total **5,055 / 5,527 (91.46%)**, Game **4,382 / 4,854 (90.28%)**, Init **492 / 492**, Debugger **181 / 181**. Zero address drift. Of 472 remaining differences, 196 more matches reach 95%.

Next, recover `func_1500B3B0` in the same owner. The pointer at `0x8008CEE8` references this callback. Its plane helper `func_15049350` and vertex emitter now match. The callback itself still differs in 212 of 217 words.
