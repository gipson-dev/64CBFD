# Oriented strip cursor lifetime - 2026-12-20

The alternate path of `func_1513FAB4` stores the cursor at frame offset 0x94 at retail words 177, 204 and 218. The [current study](3468-game-strip-component-order-20261220.md) stores the final pointer at word 223. Intermediate writes remain unresolved.

Two isolated 127-word-match variants left a stale cursor in 266 of 587 cases even though all public outputs agreed. A separate 121-word-match isolated variant shrank to 324 words in the complete translation unit. Moving the final cursor assignment across each of the four vertex stores gave the following full-file results.

| Position | Words | Direct matches |
| --- | ---: | ---: |
| Before flag (current) | 336 | 120 |
| After flag | 324 | 70 |
| After X | 324 | 70 |
| After Y | 324 | 70 |
| After Z | 330 | 91 |

Tools `f0b32fd5` checks the cursor, first pointer, width, endpoint and side vector against the model after each execution. Suppressing the word 223 store leaves the cursor 48 bytes short without altering public output, calls or return value in the control case. All five tests in `tools.tests.test_game_oriented_strip_1513fab4_study` passed.

Next investigate the side vector lifetime across the second vertex and the compiler's handling of address-taken locals. Require actual translation unit evidence. No candidate installed or new credit.
