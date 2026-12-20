# Type-4 quad renderer in production

The type-4 callback `func_15166268` now emits a horizontal, directed or rotated quad from generated_193430.c. A live record advances the cursor by five display-list commands. Expired records leave the cursor unchanged. The two constructors each allocate 168 bytes. See [the dispatch analysis](3483-game-quad-callback-dispatch-20261220.md) and [native layout check](3484-game-quad-native-stride-20261220.md).

## Compiler comparison

The IDO function has 404 words, a 224-byte frame and four calls at words 221, 224, 227 and 230. The first 200 words match except for the rotated-plane branch delay at word 107. The display-list tail matches directly. In all, 288 bound words match directly and 116 expected-word guards restore the remaining layout. The selector address relocations move from 239 and 240 to 241 and 247. The other eight relocations stay in place.

Both versions form the negative corner by negating the integer radius before conversion. The raw C iterates by 12-byte point addresses and reloads the coefficients from stack offsets 120 and 124 inside the loop. Retail uses the 16-byte output stride for termination and loads both coefficients before the loop. Both update four vertices with the same pitch and yaw operations. See [the coefficient study](3485-game-quad-coefficient-reuse-20261220.md).

## Verification

Use `tools.tests.test_game_quad_15166268_study.QuadLayout` with test_owner and test_native under WSL, then test_z_guest and test_z_dispatch with Unicorn. The tests now read the production definition. All 69,632 paired MIPS records passed, including every pair of byte angles. The dispatcher ran 40 lists per implementation. Native 32-bit GCC reproduced the retail digest at -O0, -O2 and -O3. Five mutations of fade, step, directed scaling, rotated depth and triangle selection diverged.

The predicted image, isolated Make and production ELF agree at SHA-256 `58f4af31905cb0100268d5d37ec8c3492052fec9e2d5b40e37eed047056a7ffb`. All four neighbors, 5,925 other named functions, 1,454 other objects and 189,088 protected bytes were preserved. No host-port files changed. The packet checks do not establish on-screen rendering or hardware behavior.
