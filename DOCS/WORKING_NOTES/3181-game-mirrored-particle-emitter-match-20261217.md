# 3181. Mirrored particle emitter

2026-12-17 · N547 · Game · `func_15192DF0`

All 273 words in the interval from `0x15192DF0` up to `0x15193234` match directly from C. The previous zero-return placeholder differed at 254 words. All six functions in [generated_1BFDD0.c](../../conker/src/game/generated_1BFDD0.c) now match their complete retail slots.

## Dispatch and threshold

The 42-word creator `func_15192D48` checks the owner, requests effect type 24 and copies the owner pointer, selector and zeroed accumulator into the 12-byte payload at record offset `0x28`. The dispatcher `func_15149264` calls through `D_8008A4E8[24]` at `0x151492B0`. The entry at `0x8008A548` matches ROM offset `0x22F008`. There are no direct calls to the callback.

Each tick adds `(792.0f + draw * 1202.0f) * 0.001f * D_800BE9A4`. At or below one the callback returns before inspecting the owner.

**Missing transform.** When the accumulator exceeds one and the pointer at owner offset `0x1D4` is null, the retail code reloads the accumulator once and then compares a cached value in a loop at `0x15192ED8`. With a stable value above one, words 58–60 repeat without another memory read. The C reconstruction preserves this behavior. A bounded guest test stops after 81 instruction fetches and checks the repeating sequence, the single random draw and unchanged public memory. The native harness excludes this non-returning case. Whether normal gameplay can enter it remains unknown.

## Emission loop

The high byte of the owner's heading plus 64 sets the reference direction. Each iteration draws a signed displacement from −130 through −80. One side negates the local X offset and adds the displacement to the heading. The other side subtracts the displacement. The callback reloads the transform pointer for each call to `func_15143134`, using the matrix at offset `0x40`.

Lifetime ranges from 30 to 40 and alpha from 100 to 200. Width and height share one random draw. The pitch ranges from −25 to 2. The vector helper `func_15143794` receives the signed angles and `draw * 3998.0f * 0.001f`. The two render flips use separate draws. If `func_15130374` succeeds, the callback copies `0.9708999991f` to offset `0xA8`. Allocation failure still consumes one unit of the accumulator.

## Verification

The existing Makefile binding at `D_800A8180` covers the prior five floats and the six new literals starting at `D_800A8194`. The complete 44-byte pool matches ROM at `0x24CC40`. IDO emitted a 280-byte frame and 30 relocation sites. All 16 direct call sites resolve to six byte-exact providers. Both padders agreed across 15 GNU links covering five placements. The five neighboring functions and all 42 existing guards stayed unchanged. Stale instruction and relocation controls failed as expected.

| Check | Result |
| --- | --- |
| Retail and rebuilt streams | 848 returning cases and eight bounded loops per stream, 266 of 273 words exercised |
| Unvisited words | Three exit-path words after repeated comparisons of the same value, plus four division traps for nonzero constant divisors |
| Indirect dispatch | 384 cases per stream |
| Interrupted accesses | 766 paired checks of public memory and call prefixes |
| Connected random generators | 768 cases per stream with independent seed calculations. Transform, vector, creation and copy used models. |
| Native C | 120 cases each at `-O0`, `-O2` and `-O3` |
| Mutations | 21 instruction and 10 native changes detected |
| Regression checks | 432 tests plus three separate slot 20 tests in each of the isolated and installed environments |

Production Make recompiled one owner. The installed ELF matched both the isolated build and the independent prediction, with no exclusions. The 813 changed bytes comprise 811 target code bytes and two function-size bytes in the symbol table. The other 1,454 objects and 189,088 protected bytes across 720 owners stayed identical. The next dry run requested zero compilations. The shared check covered 11,455 unchanged helper and fixture files.

| Evidence | SHA-256 |
| --- | --- |
| Installed ELF | `bde2f7647eb741920df074062e57bb5a0447d38b1c6e06262dbc32d3b4230f99` |
| Private qualification archive | `88b589271745ffded36df7f505dc501b9122479917942d34d9715744e08a3679` |

The sampled PC port source still contains a stub. No host build or gameplay claim follows from this match. The port, frozen Release, saves and separate tools checkout stayed untouched.

## Progress

The installed recount gives **5,145 / 5,527 (93.09%)** overall and **4,472 / 4,854 (92.13%)** in Game. Init and Debugger remain exact. All 382 differences are in Game, with zero address drift. Another 106 matches reach the 5,251 needed for 95%.

Next, qualify `func_150B0D20` in slot 88. Its 244-word slot differs at 235 words. Check the owner identity, the speed threshold, edge sampling and the fallback motion vector. Private drafts contribute no credit.
