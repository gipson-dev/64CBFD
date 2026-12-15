# 3094. Plane projection callback

December 15, 2026 · `func_1500B3B0` · `conker/src/game_36680.c`

The 868-byte slot starts at ROM offset `0x38860` and spans `[0x1500B3B0, 0x1500B714)`. The placeholder differed in 212 of 217 words. All **217 instructions** now match directly from C, with no new patches or compiler changes.

## Dispatch and geometry

The original `func_1500BEC0` uses an indirect call at `0x1500C074`. Handler index 4 selects the pointer at `0x8008CEE8` (ROM `0x2319A8`). The five rows of eight selector entries at `0x8008CF00` contain three routes to this handler.

| Selector in row zero | Pattern | Offset list | Vertices |
| --- | --- | --- | --- |
| 2 | 0 | `0x80095BE0` | 3 |
| 4 | 1 | `0x80095BFC` | 5 |
| 6 | 2 | `0x80095C28` | 7 |

The callback divides each coordinate by three before accumulating the centroid. It passes the three points to `func_15049350` as one 36-byte structure by value. The union provides indexed writes and keeps the same field layout as the plane helper. Each offset pair sets x and z relative to the centroid. When the plane's y coefficient is zero, the callback uses the centroid height. Otherwise it solves for y.

Each call to `func_1500AF08` gets the current index, channel, texture, narrowed x, full y and z truncations, spread 128, flags and the shifted sequence value. The emitter returns the next index. The callback toggles the channel bit once after the loop, even when the buffer is full.

## Verification

- The 208-byte frame and all 16 relocation sites matched across five placements and 15 GNU links. Both helper calls have exact production slots. Keeping the volatile flags byte preserves its stack reload. Spelling the loop as a while loop shifted six instructions, so the source retains the for loop.
- The linked tables and all four code slots were checked against ROM. The guest executed the original 27-word dispatch window, callback, plane helper, vertex emitter and random generator together in 270 cases. This covered 213 of the callback’s 217 instructions. The four unexecuted instructions correct a high-bit unsigned loop counter, which the retail lists never reach. A separate guest fault test checks a missing second point before any vertex or toggle.
- The freestanding 32-bit C fixture used the recovered plane helper, a checking emitter, 800 combinations of triangles, lists, channels and starting masks, and one case that replaces the list, y coefficient and sequence after a call. Both isolated and installed runs passed 102 tests and detected all 18 deliberate changes. Shared checks fingerprinted 11,363 other tools and fixtures. The isolated tools tree reused 2,970 independently verified copies to preserve the dirty sibling checkout.
- The stock five-stage recipe preserved 81 other functions in the padded owner. Ordinary production Make compiled one unit and scheduled none on a second dry run. All 1,454 other objects, 5,947 other named functions, 189,088 protected data bytes across 720 owners and prior guards stayed fixed.
- The complete ELF matched its independent prediction. Of 681 changed bytes, 679 were code and 2 were symbol size metadata. Seven negative controls tested the prediction. No bytes were excluded.
- The dispatcher remains a placeholder in production. The guest uses its original call window. The four sampled generated host functions remain empty. Gameplay and hardware behavior remain unverified. Host Release and saves were untouched.

Baseline commits `b472ef81` (consumer) and `77ae46f4` (tools).

Production ELF SHA-256 `5a0972b1da067e98f5c8111636f830a981ecb3912a07534dc20e06ca4e841ebf`

Private archive SHA-256 `7fd48a66694e7afb940b2afaad8fa93206b58dcd47ea67d69ccb0b79f6f876a7`

## Recount and next step

Total **5,056 / 5,527 (91.48%)**, Game **4,383 / 4,854 (90.30%)**, Init **492 / 492**, Debugger **181 / 181**. Zero address drift. Of 471 remaining differences, 195 more matches reach 95%.

Next, recover `func_1500BEC0` in this owner. Its 200-word slot contains 198 instructions and two alignment words. The original calls seven helper sites directly and dispatches the six channel handlers indirectly. The caller `func_1500E470` matches. The helper `func_1517B89C` is still unfinished.
