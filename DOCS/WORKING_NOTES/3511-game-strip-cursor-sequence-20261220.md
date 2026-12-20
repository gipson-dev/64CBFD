# Oriented strip cursor sequence

2026-12-20 ? Production base `35e5b352` ? Tools `995f9426`

## Recovered state

The [previous draft](3470-game-strip-owner-context-20261220.md) wrote the alternate cursor directly to the fourth vertex. The current draft advances the cursor by 16 bytes after each of the first three vertices in both orders. Separating the endpoint and midpoint calculation orders kept the cross-product call at byte 444. The full owner retains all five calls and all eight branch positions and targets, 336 words and a 152-byte frame.

| Path | Retail store indices | Draft store indices |
| --- | --- | --- |
| Alternate | 177, 204, 218 | 178, 209, 223 |
| Ordinary | 263, 284, 305 | 263, 284, 305 |

The draft now matches 116 bound words directly, down from 121. The additional cursor stores matter because a final pointer check alone cannot detect a skipped intermediate advance. The remaining 220 differences have no production credit.

## Verification

Run `python3 -B -m unittest -v tools.tests.test_game_oriented_strip_1513fab4_study` from the repository root in WSL. All six tests passed. The trace checks each advance with normal and redirected destinations, allocation failure and individual suppressed-store controls. Suppressing the final alternate advance leaves the pointer 16 bytes short in both versions, with unchanged public output.

The complete owner preserves 58 neighboring functions and the constant pools. The independent model passed 587 cases per body, including five private stack interactions. All 126 caller executions passed, as did native 32-bit builds at -O0, -O2 and -O3 and seven negative controls. The [caller limitations](3471-game-strip-caller-execution-20261220.md) still apply.

Review the external forwarding wrapper in generated_1E58B0.c before adoption. Verify the padded objects and linked image before updating production totals.
