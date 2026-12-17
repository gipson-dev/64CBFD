# 3172 – Source trail emitter

2026-12-17 · US Game · `func_150F1170` in `conker/src/game/generated_11C2B0.c`

The source trail callback now matches all 290 retail words at `0x150F1170..0x150F15F8` (end exclusive). It replaces a three-word placeholder. Of the 44 functions in this file, 39 now match in full. The other 43 slots retained their previous bytes.

## What the callback does

`func_150F10D4` creates an effect with callback index 76. It copies 24 bytes to record offset 0x28, including the source pointer, its identity byte, a zero accumulator and the current XYZ position. Both routines now use the same three-component vector for the position. The producer still matches all 39 words. The dispatcher `func_15149264` passes the record at `0x151492B0` through `D_8008A4E8[76]`. The pointer at `0x8008A618` agrees with ROM offset `0x22F0D8`.

The callback requires a readable source pointer. If its first word is zero or byte 0x3B disagrees with the saved identity, the callback sets the record lifetime to −1 and returns before drawing random numbers. Otherwise it saves the previous point, reads the new coordinates at 0x14 through 0x1C, and accumulates a randomized emission rate scaled by `D_800BE9A4`.

While the accumulator exceeds 1.0, a shared random fraction chooses a point along the segment. The displacement times `D_800BE9A8` and the retail factor near 0.333 gives the acceleration. Each attempt takes five float draws and eight integer draws, in addition to the one float draw before the loop. The two low flag choices, secondary alpha, lifetime, extent and 16-byte extension use the original draw order.

The kind-1 call to `func_15130280` requests 184 bytes including the 112-byte particle descriptor and extension. On success, `memcpy` writes the extension to offset 0xA8. A failed allocation still consumes one unit.

## Match and checks

- IDO emits 288 words in a 312-byte frame. Of those, 272 pass through unchanged. Sixteen expected-word guards adjust three branch distances, schedule the independent scale load and arithmetic around position stores, and regroup two integer ORs. Two inserted NOPs separate floating-point multiplies. All 288 instruction origins survive once. The 36 relocation sites remain unguarded.
- Both padding paths agreed across five placements and 15 GNU links. Each guard rejected a stale word and a stale relocation. The eight literal words at ROM `0x246338..0x246358` use `D_800A1878` as their base. Naming each constant separately changed 14 bytes of ELF symbol and string metadata in the first reference link. Expressing each as the verified base plus its offset made the independent link agree with Make and the complete prediction.
- Per stream, 1,964 guest cases covered the raw and retail bodies. The duplicate X load and four divide traps were unreachable. The dispatcher passed 384 cases per stream including expiry and revival. Another 1,728 cases per stream ran both original random routines, the kind-1 factory path and memcpy with a simulated allocator. All 16 direct call sites resolve to exact providers.
- Public memory, calls and call snapshots agreed at all 595 injected access boundaries. One pair of internal instruction positions differed in floating-point status during rescheduling (raw index 155, retail index 153). The tests establish agreement at calls and return. They do not establish identical intermediate register state or hardware exception timing.
- The native SDK32 harness passed 257 vectors each at O0, O2 and O3. Ten source mutations and 21 instruction mutations were detected. Both the isolated and installed test selections passed 408 tests. Project tools checks passed in the embedded checkout and the isolated sibling overlay. The shared-file audit rechecked 11,437 prior helper and fixture hashes.
- Ordinary production Make compiled one owner. All 1,454 other objects were identical. All 189,088 protected bytes across 720 owners remained exact. The ELF changed by 908 bytes in place, comprising 882 code bytes and 26 metadata bytes. The full comparison excluded no bytes. The next dry run requested zero compiler invocations.

The production recount gives **5,136 / 5,527 (92.93%)** overall and **4,463 / 4,854 (91.94%)** in Game. Init remains 492/492 and Debugger 181/181. All 391 differences are in Game, with zero drift. The 95% threshold is 5,251 exact functions, another 115 matches.

## Scope and evidence

The sampled host-port definitions were empty stubs. This work establishes US decompilation results only. Host build provenance and gameplay remain unverified. Release and saves were untouched.

- Production ELF SHA-256 `27c74497671f6475b479dad43635a6234fe1bf16cfb979eae74b9558aa43562d`
- Private evidence SHA-256 `7aeedc517b1991f047384471c9ae8feb460a6dd8ea9f1c2a67b68e0b821c9da5`
- Regression tests in `tools/tests/test_game_source_trail.py` and `tools/tests/game_source_trail.py`

Next, qualify `func_151082D0` in slot 38. Check the enable bit, the signed region data, the angle helper and the kind-2 factory path before counting it.
