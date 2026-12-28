# Game composite bursts - 2026-12-28

[emitCompositeBurst](../../conker/src/game/generated_E2DA0.c#L121) (func_150B5A3C) and [emitLargeCompositeBurst](../../conker/src/game/generated_E2DA0.c#L183) (func_150B5C38) each emit all 127 words directly. The pair removes 102 guards.

Group the floating-point fields directly after the position and initialize the two short ranges, header fields and color bases in layout order. Only independent assignments moved. The field values, live position, order of all three provider calls and four unspecified bytes of each 116-byte packet are unchanged.

## Verification

Run [verify-composite-bursts.py](../../scripts/verify-composite-bursts.py) in WSL after building the US image.

- Both frames remain 144 bytes. Raw IDO matches the fitted bodies with nine and eleven relocation sites respectively. Freshly padded and production objects agree. All ten neighboring functions retain their original bodies and bindings.
- Each preset passed 672 cases per stream across raw IDO, independently fitted object, production object, linked ELF and US code image. The two checks also compared 222 and 225 interrupted access prefixes respectively across the four reference streams. The caller checks cover bounded windows with modeled providers. No gameplay or hardware test ran.
- Both native presets passed 656 cases each at -O0, -O2 and -O3. The harnesses rejected 11 and 13 deliberate changes respectively. The smaller preset's companion fixture now accepts the typed position union. The original array-based fixture also passed separately, including its missing-call control.
- Focused Make preserved all 1,475 production object hashes, the ELF with 20,292 symbols, map, binary and progress CSV. Existing duplicate Make recipe warnings remain.
- All 5,919 linked C functions matched with zero drift. The assembly audit retained 132 entries. Independent US ROM reproduction matched all 67,108,864 bytes with SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a.

## Counts

The ledger falls from 83,015 to 82,913 rows across 969 guarded functions (913 Game, 55 Init and one Debugger). Functions without guards rise to 4,333 of 5,246 Game (82.60%) and 4,950 of 5,919 overall (83.63%).
