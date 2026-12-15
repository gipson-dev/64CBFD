# 3098. Seven-digit HUD display

2026-12-15 · N460 · `func_151EADFC` · `conker/src/game/generated_215960.c`

The former zero-return stub now draws a clamped decimal number and returns the advanced display-list pointer. **154 of 156 instructions match directly**. Two expected-word guards exchange independent coordinate moves. The complete 624-byte slot matches the US image at ROM `0x2182AC..0x21851C` (exclusive end).

## Interface and behavior

`Gfx *func_151EADFC(Gfx *display_list, s32 x, s32 y, s32 value)` copies seven powers of ten from `D_8009009C` and clamps the signed value to 0 through 9,999,999. The copy preserves the original stack-local divisor table. Starting with the millions place, the renderer skips leading zeroes and always draws the units digit. The ID lookup uses the ten words at `D_80090074`.

A significant digit starts the number even when the texture loader returns `0x80000000`. The routine still advances X by 24 pixels. A successful load emits seven SDK commands for a 32 × 32 RGBA texture and passes a 128 × 128 quarter-pixel rectangle to the existing helper. The next digit uses the pointer returned by that helper.

| Retail site | Evidence |
| --- | --- |
| `0x151EB808` | `func_151EB06C` passes its cursor and coordinates (236, 30), then saves the result in s0. |
| `0x151EB8B4` | The same caller uses the preceding draw result, X from t0 + 173, Y of 155 and a value loaded from the stack. |
| `0x151EAF28` | Calls the exact `func_1510D0EC` with the digit ID, null extent, priority 3 and retain 0. |
| `0x151EB014` | Calls the exact `func_151E86E4` with the advanced cursor, rectangle, zero tile and texture origins, and both steps at 1024. |

The two incoming sites are verified in the original image. The caller remains unfinished and receives no matching credit.

## Compiler and link checks

The indexed decimal loop keeps the retail signed division and remainder, a 168-byte frame and all six relocations. Only words 36 and 37 differ before normalization. One moves t3 to s2, the other moves t4 to s5. The two moves have disjoint operands, no memory effects and no intervening control transfer. Guards at offsets `0x90` and `0x94` check both compiled encodings before reversing their order. No relocation, insertion, omission or frame correction was needed.

The preprocessed object, post-assembly object and padded owner retained all neighboring payloads and normalized pools. An independent layout reconstruction replaced the 12-byte stub and its slack in the original padded assembly. Raw, padded and reference objects passed 15 GNU links across five placements. The compact object's local rectangle call was checked against its own symbol offset before translating that single address to the padded layout for comparison. A stale guard and six changed-instruction controls were rejected.

## Verification

- `tools/tests/test_game_decimal_display.py` compares the original MIPS routine and native 32-bit C with an independent decimal-string model. Its 324 cases cover both caller coordinate patterns, negative coordinates, signed limits, leading and interior zeroes, and six texture failure patterns. The helpers are intercepted so the tests can check call arguments, command words, cursor progression and bounds. Private checks also compared the raw and postprocessed compiler captures with retail memory and write order.
- Both the isolated overlay and installed checkout passed 117 focused tests and rejected all 12 deliberate mutations. The embedded and isolated sibling tools checks passed. 11,367 prior helper and fixture fingerprints were verified. The standalone tools checkout retained its local changes.
- One production compilation ran with the existing five-stage recipe. The subsequent dry run needed none. The production ELF equaled the private Make image and the full independent prediction. The 469 changed bytes comprise 467 bytes of code and 2 bytes of symbol size. No growth, symbol permutation or excluded ranges. The other 1,454 objects, 5,947 other named functions, all 189,088 protected bytes in 720 owners, conversion rows and 57,546 prior guard rows stayed fixed.
- The scoped graph refresh preserves the previous 110,426 node IDs and all 33 interior annotations. It records two current outgoing calls and two retail-only incoming sites.
- The sampled PC recompilation source still has empty bodies for this routine, its caller and both helpers. Active PC build provenance was not established. The host source, Release output and saves were untouched. No gameplay or hardware claim follows from this match.

## Progress and next target

The fresh production count is **5,060 / 5,527 (91.55%)**. Game is **4,387 / 4,854 (90.38%)**, Init 492 / 492 and Debugger 181 / 181. With zero address drift and 467 differences, **191** more matches reach 5,251.

Next inspect `func_151E6964` in `generated_20AE20.c`. It differs in 160 of 166 words. The three calls from `func_151E51EC` and all eight outgoing sites have exact surrounding routines. No credit was taken for this candidate.

| Local artifact | SHA-256 |
| --- | --- |
| Production ELF | `48fbe77759e6572732ca948f09ea47f1548675bcd15e0aa9aff671c919b518a3` |
| Private evidence archive | `968d96e7e0b60b90ca1feb75d42a81bceaa209aa494d1d0f172665d05d573238` |
