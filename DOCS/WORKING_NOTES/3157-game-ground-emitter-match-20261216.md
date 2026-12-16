# 3157. Ground effect update

On 2026-12-16, `func_15191D54` replaced the last stub in [generated_1BF090.c](../../conker/src/game/generated_1BF090.c). IDO directly matched all 186 words at `0x15191D54..0x1519203C`. The eight functions now match across the entire 3,040-byte file. Existing guards on the other functions remain unchanged.

## Dispatch and behavior

The constructor in [Note 2618](2618-game-owner-ground-effect-direct-byte-match-20261121.md) supplies update index 29. The original table entry at `0x8008A55C` points to this function. The exact dispatcher `func_15149264` calls through `D_8008A4E8` at `0x151492B0`. An aligned scan found one pointer to this entry in the US ROM and no direct jumps or calls.

The update expires an effect if its owner is inactive or the identity byte has changed. Otherwise it accumulates elapsed intervals. At exactly one interval it waits. Above one it transforms the position and selects the surface height. If the transform is missing, the loop still consumes the accumulated intervals. Each emission calls [the surface particle constructor](3156-game-surface-particle-match-20261216.md) at `0x15191FA4`.

The host branch draws the random values in separate statements. This preserves the observed IDO order of floating, integer, integer and floating draws after the mode selection. C leaves the evaluation order of function arguments unspecified. Keeping the inline IDO expression recovered the original multiply operand order without adding guards.

## Verification

- ROM range `0x1BF204..0x1BF4EC` contains 744 bytes. Both raw and padded objects match with a 200-byte frame and 18 ordinary relocations. The seven neighbors and shared pools stayed fixed. Fifteen GNU links compared three objects at five placements. All ten direct call sites resolve to six exact providers.
- The [tests](../../tools/tests/test_game_surface_particle.py) cover invalid owners, missing transforms, the strict threshold, multiple emissions and all surface outcomes. The 120 guest cases agreed across four forms on memory and calls with controlled helper results. Four instruction mutations were detected. Native 32-bit C passed 120 cases each at `-O0` and `-O2`.
- Both isolated and installed suites passed 353 tests each. Shared checks passed in both tool views and 11,422 prior helpers and fixtures were verified by hash. The separate tools checkout retained its local changes.
- Ordinary production Make compiled one file. All other 1,454 objects and 5,947 named functions were unchanged. The full production ELF matched the independent prediction. Of 634 changed bytes, 540 were code and 94 were symbol or string metadata. All 189,088 protected bytes matched. A subsequent dry run scheduled no compiler work.

| Section | Byte-exact | Still different |
| --- | ---: | ---: |
| Total | 5,121 / 5,527 (92.65%) | 406 |
| Init | 492 / 492 | 0 |
| Game | 4,448 / 4,854 (91.64%) | 406 |
| Debugger | 181 / 181 | 0 |

Zero address drift. Another 130 matches reach 5,251, the first count at or above 95%.

Production ELF SHA-256 `9947309074b0e4e9e0453412f2721f76b1aa740aa440620cf0ef22378f1eeae4`

Private qualification archive SHA-256 `c67e617af6d55d9ff4661c7d7ce255f6590a2a43fa1f0a40b52c0ab6eeb57053`

## Next check

`D_8008F880[1]` at `0x8008F884` points to `func_1519897C` in `generated_1C2C60.c`. The exact dispatcher `func_15196748` calls it at `0x15196ACC` and returns early on zero. Keep the `s32 (u8 *owner)` signature and verify both outcomes. Its three direct providers already match. The separate arc in `func_151B3FDC` remains private. The sampled PC-port scene output still contains an empty update stub. Its active build provenance is unknown. The port, Release build and saves were left untouched. These checks establish build and simulated behavior only.
