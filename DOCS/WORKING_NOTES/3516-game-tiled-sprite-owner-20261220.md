# Tiled sprite renderer in the full owner - 2026-12-20

Tools `a7d8ce35` retains the standard IDO draft from [Note 3465](3465-game-tiled-sprite-trace-20261220.md) and its native harness in `tools/tests/test_game_tiled_sprite_1509629c_owner.py`. Production `func_1509629C` remains a stub. No new guards or match credit.

## Reproduction

Run these from the consumer root. The first command requires the IDO environment and 32-bit GCC under WSL. The second uses Windows Python with Unicorn and reads the bound body produced by the first.

```sh
python3 -B -m unittest tools.tests.test_game_tiled_sprite_1509629c_owner.SpriteOwner.test_owner tools.tests.test_game_tiled_sprite_1509629c_owner.SpriteOwner.test_native
python -B -m unittest tools.tests.test_game_tiled_sprite_1509629c_owner.SpriteOwner.test_z_trace
```

The full generated_C1D70 owner preserves 18 neighbors. Only the general and floating register masks in .reginfo grow. The 422-word body has a 344-byte stack frame and a single relocation to func_15094F70 at word 270. Binding it reproduced the standalone draft exactly. 179 words match retail at their original positions.

All 4,096 paired guest cases passed with a controlled texture loader. GCC -O0 and -O2 reproduced the normalized 933,712-byte trace. Replacing the short row with a full row, advancing the texture twice, reversing T with the S flag and subtracting the S offset each changed the digest.

## Remaining work

Retail holds texture in s0 and flags in s1 at entry and spills texture at word 158. The standard draft spills texture at word 21 and uses a3 for flags. Retail also loads the precomputed step numerator directly. Both outer back edges are at 401, but retail targets 162 and the draft targets 163. Keep both tile dimensions initialized. A trial using fullWidth for the final column grew to 425 words and moved the call to 274.

Separately, 1,000 output-pointer variations for [actor dimensions](3515-game-dimension-scale-reuse-20261220.md) did not resolve the original output branch targets. A 315-word variant placed three output branches at 290, 298 and 306 but missed two destinations. The previous verified draft is retained.
