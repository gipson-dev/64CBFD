# 3051. Motion sample ring in `func_151CD7BC`

On 2026-12-14, N411 replaced the zero-return stub in `conker/src/game/generated_1FA770.c`. The entire 246-word slot from `0x151CD7BC` up to `0x151CDB94` matches the US ROM. All instructions come directly from IDO once seven single-precision literals are bound to their original addresses.

## Source and caller

The constructor `func_151CD4C0` requests 80 payload bytes and 28 bytes per sample. It selects update 9. At `0x15147820` the dispatcher `func_15147740` calls `D_8008A23C[9]` with the actor pointer. It checks the result at `0x1514782C`. The table entry at `0x8008A260` corresponds to ROM offset `0x22ED20`.

Each update advances three angles, wraps them with `func_15144B68` and consumes one random float from `func_150ADA68`. The random increment drives a separate cycle that wraps at 16,384. These updates run even when no sample is due. The callback returns one.

Only a pending count strictly above one starts interpolation. The three calls to `sinf` determine the horizontal and width targets. Each new sample takes the current interpolated point, the actor's height and a halfword value of 255. The original code starts the cycle at its wrapped value, then adds a fraction of its difference from the previous sample. The ring keeps a slot free by advancing the oldest index when the write cursor catches it. The next invocation inherits the remaining interval. See also `func_151CD674` for vertical integration and retirement.

The alternate source helped identify the loop structure. The retail instructions settle the floating-point calling convention, signed byte indices, unsigned capacity, halfword store and eight-byte position copy. The C implementation uses typed fields for each.

## Verification

- The 192-byte frame and all seven call offsets match. Both object builders reproduced all 23 original relocations and preserved 51 other functions. The 14 new rows bind the high and low halves for `D_800AAFC8` through `D_800AAFE0`. All 631 prior owner guards stayed fixed. There are no instruction, register or scheduling corrections. All 14 stale values were rejected. A single scratch CSV and individual SHA-256 receipts keep this test small.
- Fifteen independent GNU links across five layouts agreed. The checks detected 246 instruction changes, 230 wrong symbol bindings and six dispatcher or provider mutations.
- The guest ran the original, compact and padded streams with the actual dispatcher and all 153 words of the three helper slots available. Across 854 profiles per stream it completed 2,562 runs and checked 2,928 interrupted runs. The interpreter preserves the full 64-bit random state. Tests include a negative third angle, the exact threshold, repeated cycle wraps, overflow and retirement. The second pending test always stays true with these providers. Its annulled delay slot at word 140 is the only unvisited word. The tests detected all 32 altered stores. Word 163 writes an initial velocity that a later instruction replaces, so this check uses the ordered write trace.
- The SDK32 harness used the dispatcher and three C helper bodies. All 2,400 positive entries passed at three optimization levels with strict aliasing and UBSan traps. All 27 negative controls failed as intended. The existing sine helper uses a pointer cast to read float bits. Its strict-aliasing warning was locally suppressed in the harness.
- Production Make rebuilt one owner. The entire ELF matched the private build and independent prediction. Of 797 changed bytes, 766 were in the callback and 31 in metadata, including four symbol order changes. All 1,454 other objects, 5,947 other named functions and 189,088 protected bytes across 720 owners remained fixed. The conversion rows and image size stayed fixed.
- Seven focused tests passed in both the embedded tools checkout and an isolated sibling overlay. The shared check verified 11,241 unchanged helper and fixture fingerprints. Prior broad suites were reused. All 358 existing sibling changes were preserved. The scoped graph refresh checked the registered caller and all seven direct call sites and retained every prior node ID.
- The sampled host scene has an empty generated function. Its active build provenance remains unknown. The host checkout, Release artifacts and saves were left alone. The decompilation checks establish neither gameplay nor hardware acceptance.

## Evidence and handoff

Local evidence is under `conker/build/game-next-function-151cd7bc-n411-private`.

Production ELF SHA-256 `2f21904ac3db9718a41382b06c27d07749b1262638a77b0e4572a648fbe9a8b3`

Private evidence archive SHA-256 `331edd3fe6c0f138592b3867ac1bc88a444ce71869a67e088d14920db690f411`

Total **5,011 / 5,527 (90.66%)**, Game **4,338 / 4,854 (89.37%)**, zero address drift and 516 still different. **240 more** exact functions reach 5,251 and the 95% goal.

Five zero-return stubs remain in this owner. Next is `func_151CF380`. Its 305-word slot has 291 differing words and a 160-byte frame. The caller `func_15147C4C` dispatches through `D_8008A2A4[15]` at `0x15147CF8`. All five direct providers match. The callback and earlier private holds remain uncredited.
