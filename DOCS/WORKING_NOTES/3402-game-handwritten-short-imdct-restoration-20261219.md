# Note 3402 - Handwritten short-block IMDCT

## Classification

The original assembly marks this routine as handwritten. It uses signed trapping ADDI and a private 208-byte frame. Following Note 2783, the owner now includes the assembly in place of the placeholder. All 333 instructions and three alignment words at ROM [0x2270A0, 0x2275E0) match without guards.

## Behavior

`func_151F78B4` calls the routine at 0x151F7B10 and 0x151F7C60. It transforms three six-float windows in place, combines them with the previous overlap and writes 18 output samples and 18 new overlap values. Odd subbands invert odd output samples.

## Verification

Tools commit `93d019b9` checks 512 guest cases against a floating-point model, including canaries, modified inputs, outputs, history and all 333 instructions. Six basis vectors agreed with the short IMDCT formula within 0.00000022. Playback and hardware remain untested.

The predicted, isolated and production ELF SHA-256 is `2b795f08d6e6ede059112d30186e67c22b24752c60b950cee86c737cf0ee1f42`. Six symbol entries changed order. Checks preserved 5,925 other named functions and 189,088 protected bytes.

Total 5,354 / 5,513 (97.12%). Game 4,681 / 4,840 (96.71%). The denominator decreased by one with zero new C matches. All 159 remaining differences are in Game.
