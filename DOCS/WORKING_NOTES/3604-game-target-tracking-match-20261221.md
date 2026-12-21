# Target tracking and steering

## Caller and behavior

`func_1508A6FC` calls `func_1508CAD8` at ROM 0xB829C. It passes the slot, action key minus two, start and expiry flags, and signed lateral and vertical offsets. A return value of one lets the caller reset elapsed time. A key of -1 skips tracking. A missing target requests a reset.

The recovered routine in `generated_B3020.c` predicts horizontal movement for selected player types, filters the target position per slot and wraps heading and pitch errors. It steers through the player or camera, sets action buttons and smooths drive demand. Type 3 updates the actor's signed heading and supplies a distance-dependent value to `func_150DA5EC`.

## Matching evidence

The no-unroll IDO -O2 -g3 pass emits 859 words with a 160-byte frame. At unchanged offsets, 305 words match directly. The regression derives the 152 ledger entries from the compiler output. They preserve an extra copy of the lateral input, separate two multiplies, retain the turn in f2 until its spill, move the charge spill and fill a branch delay slot with a shared player load. Three insertions account for the length difference. The test also adjusts branch displacements, floating-point temporaries and relocation positions.

All 3,448 bytes at ROM 0xB9F88 match SHA-256 `71cc26b1b26ef809e4cbc9fea22bedaef7e0e7cf4425a475f594edb665f14aeb`. The other 72 functions in the object passed comparison. Independent prediction, mirrored Make and production agree at ELF SHA-256 `6e3a6a8abe8bee2308beea13fdb2462d66362f442930bb5cf6fbe9d156dfa7bd`. Checks preserved 5,914 other sized functions, 1,454 other objects and 189,088 protected bytes. Production reports zero address drift.

## Reproduction and limits

Run `python3 -m unittest tools.tests.test_game_target_tracking_1508cad8` on Linux with the built US checkout, Unicorn and 32-bit GCC. Raw IDO and retail agreed in 320 scenarios covering 838 of 862 retail instruction positions. Native C matched 2,774,472 bytes of results, state and helper traces at both -O0 and -O2. Changes to drive smoothing, target masking and lateral scaling each broke parity.

The fixtures model target lookup, trigonometry, angle normalization and the action callback. Live gameplay and hardware behavior remain untested.
