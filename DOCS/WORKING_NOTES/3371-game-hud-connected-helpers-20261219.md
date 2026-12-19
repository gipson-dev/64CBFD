# Note 3371 - HUD sprite helper verification

The private reconstruction of `func_1508F9F4` fits the 209-word slot with an 80-byte frame using IDO 5.3 at -O2 -g3 with loop unrolling disabled. The linked nonzero-seed object matches 51 positions. This is a length match only. The installed source still contains the placeholder.

## Connected checks

All 18 words of `func_150ADA20`, 12 of `func_15048A40` and 36 of `func_150489B0` agreed between the retail binary and current ELF. The 65-float lookup table also occurs in the retail binary. Guest comparisons executed these routines and compared the seed, HUD records, cooldown, input fields and call arguments. Separate zero and nonzero C variants each passed 1,024 cases across two stack alignments. A native 32-bit harness used the recovered helper bodies with the table aliases expressed as bounded indices. It passed the combined 2,048 cases at each of -O0 and -O2.

Tools commit `aea021d8` adds `tools.tests.test_game_hud_spawn_helpers`. Run it together with `tools.tests.test_game_hud_spawn_stack`. These tests exercise retail behavior independently of the private candidate. All 256 phases verify the first sprite's horizontal offset, the six-slot spawn limit and the updated seed. A zero incoming word suppresses spawning.

## Handoff

Private owner SHA-256 is `3ff400e006193575438187c2983623ccf4cfa7b5442622d6241ed9defa2c4945` in `conker/build/game-hud-1508f9f4-n762-private/slot.c`. The experiment uses a compile-time incoming flag. A single installed guest object must preserve the inherited word from Note 3370 for arbitrary callers. Check the disabled timer path, saved-register assignment, switch delay slots, growth loop and end-pointer relocation. The candidate has no production, whole-image or gameplay acceptance. No matching credit was added.
