# 3274 - Radial spray

## Behavior

`func_1514B364` calls `func_1514B034` at 0x1514B6B4 with its saved position, channel and group. The helper samples a floating-point count and emits while the count exceeds one. It retains the input height and adds a radial offset to the horizontal coordinates. Each iteration draws a new angle, radius, motion parameters, lifetime, rate and shade before calling `func_15149550`.

This resolves the secondary helper identified in [Note 3273](3273-game-ground-flash-match-20261218.md). The submission routine `func_15149550` remains a null-return stub. Tests intercept that call and compare the submitted data. Gameplay and visual output remain unverified.

## Verification

The original IDO profile emits 204 words with a 208-byte frame at ROM [0x1784E4, 0x178814). All words match after literal binding. The 18 relocation rows map nine floats to D_800A5810 through D_800A5830. No instruction scheduling changes were required. All 34 relocation sites matched across five link layouts.

The shared 112-byte pool contains 28 bytes for the earlier burst, 36 for the spray, 40 for the later payload and eight bytes of alignment. Ten low offsets for `func_1514B8E4` advanced by 36 bytes. Its padded output and all other neighbors stayed identical. The checker rejected seven mutations across all three regions and the padding.

The 32 guest cases produced 528 records and covered 202 instructions. The two unreachable break instructions guard division by 31 and 156. Retail, raw, padded and linked outputs agreed. Native 32-bit GCC at -O0, -O2 and -O3 matched all initialized fields. Six deliberate changes were detected.

Private and production Make agreed with the independent ELF prediction, including 22 reordered symbol entries. All 5,947 other named functions, 1,454 other objects and 189,088 protected bytes stayed unchanged. SHA-256 `f17816623ce75181318d83b95555f3e94164ea77f318f3644eafd96d3689738f`.
