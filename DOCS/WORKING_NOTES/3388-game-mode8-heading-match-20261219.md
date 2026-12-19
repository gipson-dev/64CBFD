# Note 3388 - Mode-8 camera heading

## Recovery

Replaced the placeholder in `conker/src/game/generated_14F130.c`. The routine computes a heading from actor and view angles, selects smoothing rates, handles a one-shot position and heading override, and caches the result in radians. The sole direct retail caller, `func_151283B8`, passes a zero floating-point offset. Its typed call emits the retail instruction directly, so the old zero-argument patch was removed. The entire caller object stayed identical.

## Verification

All 273 instructions and three zero alignment words at ROM [0x14F130, 0x14F580) match. Two relocation bindings select D_800A3448 for the 999.0f sentinel without changing instruction words. Isolated and production Make builds reproduced predicted ELF `de4ba58d3527de3c04cf3a9a9bf410c5b0e45c20eff2eaaffe0f64f41a0c8277`. Seventeen symbol entries changed order. All 5,925 other named functions, 1,454 other objects and 189,088 protected bytes were preserved.

Tools commit `79d0314f` checks the slot, constants, call site, turn parameters and override behavior. All 512 cases passed in the guest and native 32-bit builds at -O0 and -O2. The guest recorded 266 of 273 instruction addresses. External helpers were modeled. Gameplay and hardware remain untested.

Total 5,342 / 5,515 (96.86%). Game 4,669 / 4,842 (96.43%). All 173 remaining differences are in Game.
