# 3206 - Camera follow radius

The mode 0x40 branch of `func_151283B8` calls `func_15129934` at `0x1512843C`. The routine checks the global enable and camera lock, then computes how far the target extends beyond the camera radius. It scales the vertical offset or suppresses it according to the low four flag bits. Each axis checks the reset flag independently before snapping or applying a spring. The routine then refreshes camera state, checks the cached triangle and requests a surface height when needed.

## Stack and code generation

IDO emits 190 executable words. The only differences are the paired stack adjustments at offsets 0 and 0x2EC. Two expected-word checks reduce the 128-byte frame to retail's 120 bytes. This leaves all 31 direct stack memory accesses and four stack address calculations unchanged. The highest access ends at byte 115. The vector at SP+0x68 occupies 12 bytes. The SP+0x58 output is a single float as confirmed by the stores through the fourth argument of `func_1510E950` after forwarding through `func_1510E7A4`.

The final zero word is slot alignment. All 18 relocations match. No instructions were inserted or removed. All 191 words match in production, and five independently assembled symbol layouts agree. Both neighboring functions remain unchanged.

## Verification

- The caller and all eight distinct helpers matched before installation. The guest harness exercised the actual dispatch instruction and its delay slot. Retail, raw and padded routines agreed over 2,048 cases. The harness visited 189 executable words. Word 117 duplicates a load in a likely branch delay slot and word 190 is padding.
- The native 32-bit tests agreed at -O0, -O2 and -O3. All six deliberate mutations were detected. The harness modeled helper responses, including reset changes between spring calls. Full gameplay and hardware behavior remain unverified.
- The private Make build and production Make build matched the predicted ELF. All 1,454 other objects, 5,947 other named functions and 189,088 protected data bytes stayed unchanged.
- Production ELF SHA-256 is `dd6c96b61cc12fd48195c5ae342295576c891a7094fe97a8a9b5e45c79f05209`. Private evidence archive `follow-qualified.zip` has SHA-256 `c29727eea00482376a8f7e6d83fc1d8f1f514a25bf66de6a58a8d96cc337c538`.

## Handoff

The production recount gives 5,170 / 5,527 total (93.54%) and 4,497 / 4,854 Game (92.65%). Init and Debugger remain exact with zero address drift. Another 81 matches reach 5,251.

Continue with `func_1512D980` in `generated_15ABA0.c`. Check the retail caller before relying on commented-out code in `game_14FF90.c`.
