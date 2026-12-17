# 3180. Side particle emitter

2026-12-17 · N546 · Game · `func_151929A4`

The 233 words from `0x151929A4` up to `0x15192D48` match directly from C. The previous zero-return placeholder differed at 221 words. Five of the six functions in [generated_1BFDD0.c](../../conker/src/game/generated_1BFDD0.c) now match.

## Dispatch and motion lookup

The 33-word creator `func_15192920` requests type 20 with a lifetime of 35. It copies a 12-byte payload to record offset `0x28` with the owner, its selector byte and a zero accumulator. The 45-word dispatcher `func_15149264` calls through `D_8008A4E8[20]` at `0x151492B0`. The pointer at `0x8008A538` matches ROM offset `0x22EFF8`. The callback has no direct callers.

Each tick adds `(312.0f + draw * 599.0f) * 0.001f * D_800BE9A4` to the accumulator. A value of exactly one produces no particles. Above one, the callback asks `func_1515C0F8` for the owner's motion vector once. If the lookup fails, the accumulated value carries over to the next tick.

## Per-particle work

1. Draw the side, lifetime (20–50), alpha (100–255) and size in order. Width and height share one draw.
2. Rotate a signed 20-unit offset using the high byte of the owner's heading. Add the owner's X and Z coordinates and set Y to the float at owner offset `0x180` plus 20.
3. Clear render bits `0xC0` and draw two independent flips. Scale the three motion components by `-1.516f` into the descriptor at offset `0x48`.
4. Pass the descriptor and record context to `func_15130374`. On success, copy four bytes to the returned object at offset `0xA8`. Subtract one even when allocation fails and repeat while above one.

The Makefile binds the owner's literal pool to `D_800A8180` at ROM offset `0x24CC40`. The copied float is `0.9500000477f` (word `0x3F733334`). Writing `0.95f` instead rounds to the preceding word. The native tests distinguish the two.

## Verification

IDO emitted a 264-byte frame and 23 relocation sites. All 11 direct call sites resolve to six byte-exact providers. Both padders agreed across 15 GNU links covering five placements. Stale instruction and relocation controls failed as expected. The patch ledger stayed unchanged, including 42 guards for neighboring functions. All five neighboring slots retained their bytes.

| Check | Result |
| --- | --- |
| Retail and rebuilt guest streams | 844 cases each, covering 231 words. Only two division traps for constant nonzero divisors were unreachable. |
| Indirect dispatch | 384 cases per stream |
| Interrupted memory accesses | 854 paired checks of observable memory and call prefixes |
| Connected random generators | 768 cases per stream with an independent seed calculation. Lookup, offset, creation and copy used models. |
| Native C | 116 cases each at `-O0`, `-O2` and `-O3` |
| Mutation controls | 21 guest and 10 native changes detected |
| Regression suites | 432 tests passed in each of the isolated and installed environments |

Ordinary production Make rebuilt one owner. The final ELF matched the isolated build and independent prediction with no exclusions. Of 704 changed bytes, 702 belong to the target code and two to its symbol size. All 1,454 other objects and 189,088 protected bytes across 720 owners stayed identical. The next dry run requested no compilation. The shared check covered 11,453 unchanged helper and fixture files.

| Evidence | SHA-256 |
| --- | --- |
| Installed ELF | `1ae7879c1d795226060562f0cf5e08758deae3fd3549aba281d4ab456b4d4645` |
| Private qualification archive | `795f4386c1455e6c82b6bc64fa31ba0e4ab50cf42dc2430737ad038364a43e99` |

The sampled PC port source still has a stub. The port's active build and visible behavior remain unverified. The port, frozen Release, saves and separate tools checkout were left alone.

## Progress

The installed recount gives **5,144 / 5,527 (93.07%)** overall and **4,471 / 4,854 (92.11%)** in Game. Init and Debugger remain exact. All 383 differences are in Game, with zero address drift. Another 107 matches reach the 5,251 needed for 95%.

Next, qualify `func_15192DF0` in slot 24. Its installed 273-word slot differs at 254 words. A private C draft matches all 273 words after binding 30 relocations. Check the loop when the owner's transform is missing and the accumulator exceeds one. The draft contributes no credit.
