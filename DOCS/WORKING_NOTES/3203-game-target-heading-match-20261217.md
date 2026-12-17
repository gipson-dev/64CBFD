# 3203 - Target camera heading

The camera dispatcher `func_151283B8` calls `func_15122170` at `0x1512847C`. It falls back to `func_15122980` when the descriptor requests it, when the target is absent or when the horizontal range is zero. Otherwise it derives an angle from the X and Z offsets, applies a decaying correction, wraps the result and updates the heading through the selected spring settings or a direct reset.

## Matching evidence

- IDO emits all 177 executable words directly. The 48-byte frame, 13 helper calls and 21 relocations match. The last three words are zero alignment padding. Both the full 180-word slot and its neighbor match retail. No word patches or build-rule changes were required.
- Five symbol layouts matched independent assembly links. The original, compact and padded routines agreed across 2,048 simulated cases. The 32-bit native harness passed those cases at three optimization levels and rejected six intentional changes. It simulated the helpers and replayed the angle result. The tests covered 174 executable words, skipping three duplicate loads after branches.
- Private and production Make builds reproduced the predicted ELF. All 1,454 other linked objects, 5,947 other function bodies and 189,088 protected data bytes stayed unchanged.
- Production ELF SHA-256 is `43e912c47cd25e146d8e307a0b7c370aaec0a9834830a2488e7beaf0f58095d4`. Private evidence bank `heading-qualified.zip` has SHA-256 `4b3c3dc80306985191edfaa8e2495e69158026a7ff789d394919dc5deb6f577c`.

## Remaining dependencies

The caller matches, but `func_15048C30`, `func_15123A54` and `func_1512E140` still differ. The last two have placeholder bodies. Their arguments are inferred from retail calls. Gameplay has not been verified.

The production recount gives 5,167 / 5,527 overall (93.49%) and 4,494 / 4,854 for Game (92.58%). Init and Debugger remain exact. Address drift is zero. The 95% threshold is 5,251 matches, 84 away.

Continue with `func_1512E140` in `generated_15B5F0.c`. Its 220-word slot has 203 different words. Verify both calls in the newly matched heading routine and the other callers before adoption.
