# Directional effect factory frame and channel

[Note 1994](1994-directional-effect-factory-guarded-match-20261102.md) recovered func_15154684. Its native name is emitRandomizedDirectionEffects. The sole direct caller func_151C61A0 passes a byte channel and a signed owner. Both the declaration and definition now use u8 for the channel. The compiler saves the argument and masks its low byte at entry.

The direction vector now starts at sp+0x80 within the original 144-byte frame. The first pair of integer draws selects the angles. After direction setup, two fresh draws reuse those locals for selector and duration. The sequence of calls and live descriptor reads is preserved.

IDO emits 126 of 128 words and all eleven relocations. The two remaining guards exchange the source operands of mul.s at +0x140 and +0x164. They keep the retail order for scale and time. This remains guarded C.

## Verification

Run `python3 -B -m unittest -v tools.tests.test_game_direction_effect_installed tools.tests.test_game_directional_particle` in the configured Linux checkout.

- The caller audit checked the one direct call and its descriptor stores. The guest test exercised all 256 channel bytes against retail and the compiled body with modeled providers. It checked memory, argument order, payloads and random draw counts and reached 124 of 128 words. The four divisor trap words remain covered by byte comparison.
- The constructor fixture now extracts its declarations and definition separately so intervening unrelated functions stay out of the native test. The native factory and constructor ran together with controlled draws and allocation outcomes. No rendered gameplay or hardware test.
- The other 40 functions in the factory unit and all eight functions in the caller unit retained their bytes and relative relocations. Independent padding and assembly reproduced both production objects. A final comment clarification changed temporary compiler metadata. The parsed instructions and relocations stayed identical and the final fitted object again matched byte for byte.

Focused Make preserved all 1,475 object hashes, ELF, map, binary and progress CSV. Existing duplicate recipe warnings remain. All 5,919 linked C functions match without drift. The retention audit passed for 132 assembly slots. The complete 67,108,864-byte US ROM matched SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a.

91,125 guard rows remain across 1,187 functions, including 1,128 Game, 58 Init and one Debugger function.
