# Game motion proximity scheduling

[func_15189A00](../../conker/src/game/generated_1B6DB0.c#L108) now reloads the signed countdown after the halfword update and reuses that local as the proximity flag after resetting the timer. The child payload pointer is explicit before the baseline copy. Together these changes reduce the 19 guards from [Note 5042](5042-game-motion-count-scheduling-20261230.md) to three.

## Remaining register difference

Words 23 through 25 load the age, branch if nonnegative and compute age + 50 in the delay slot. IDO uses `a1` where retail uses `v1`. Both place the sum in `t9`. Only the expired path stores it. That path clears `a1` at word 28 and defines `v1` at word 37 before its first use as a cursor. The nonnegative path jumps straight to the no-argument random draw at word 72. Neither temporary carries a live argument there.

## Verification

The 303-word function retains 31 relocations and its 328-byte frame. The other three compiler functions did not change. The padded object and privately linked ELF matched the baseline byte for byte.

The [emitter test](../../tools/tests/test_game_motion_emitter_match.py) passed 216 cases each with bound raw code and linked code. A private 32-bit native replay passed 216 cases per profile at -O0, -O2 and -O3. All three profiles rejected mutations to the reset amount, zero boundary, payload destination, floor, emission threshold and yaw. Random draws and child creation were modeled.

Production preserved all 1,475 object hashes, map, binary and progress CSV. All 5,919 converted functions match. The rebuilt 67,108,864-byte US ROM passed SHA-1 `4cbadd3c4e0729dec46af64ad018050eada4f47a`. Retained assembly and the host port are unchanged.
