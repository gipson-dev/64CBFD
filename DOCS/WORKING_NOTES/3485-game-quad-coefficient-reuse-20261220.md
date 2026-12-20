# Quad rotation coefficient reuse - 2026-12-20

Tools `12a0f22d` replaces the volatile scalars in the [quad study](../../tools/tests/test_game_quad_15166268_study.py) with a two-element float array. Each iteration reads the pitch cosine once, computes the rotated depth and height, then reads the yaw sine once and uses the depth for both remaining coordinates.

The IDO owner build retains the 224-byte frame, 404-word length, cosine call delay stores and all 285 previous matches. Words 281, 312 and 336 now match as nops, giving 288 exact words and 116 differences. The body has four static coefficient loads at 249, 263, 304 and 318, down from eight. These still execute inside the loop. Retail loads the pair at 239 and 240 before the loop. The branch positions remain 250 and 306 against retail 257 and 311. The higher-scoring 293-word trial reloaded a corner from the stack and negated it in floating point, changing the sign of zero. It was discarded.

The owner, [native](3484-game-quad-native-stride-20261220.md), direct guest and [dispatch](3483-game-quad-callback-dispatch-20261220.md) tests passed. The 69,632-case output digest remains unchanged for retail and both native builds. No production credit.
