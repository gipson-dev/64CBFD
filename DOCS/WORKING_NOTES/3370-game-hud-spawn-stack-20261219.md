# Note 3370 - HUD sprite spawn flag

The retail frame driver loads the address of D_800BE9D0 into s1 at 0x15018918 and 0x1501891C. Every observed direct path to the call at 0x15018B60 passes through that pair. This is the address 0x800BE9D0, independent of the display list cursor stored there.

## Stack ownership

Take SP after the prologue of func_15019414 as the origin. Under the normal callee-save convention, func_1517ABB0 saves s1 at -0x40 + 0x1C = -0x24. The wrapper func_1508F0A4 then allocates 0x18 bytes. The intervening func_1508F0D4 frame puts this word at +0x3C, outside its outgoing arguments and untouched by its direct stack stores. The next call, func_1508F9F4, reads -0x18 - 0x50 + 0x44 = -0x24 at 0x1508FB30.

## Recovery constraints

When the activation byte is zero the effective timer is zero. Timers through 90 clear the flag. Higher timers compute nine times the difference between six and the capped quotient by 240. A zero result clears the flag. Only 91 through 1439 preserve the incoming word. An idle sprite also requires the global cooldown to be zero.

Model the incoming flag explicitly in isolated tests. A normal frame-driver call supplies a nonzero flag. An arbitrary direct call with a zero seed must still suppress spawning. Avoid an undefined C local. Preserve the original stack read in the guarded guest build and verify both seeds before crediting a match.

## Evidence

Tools commit b5a05ad1 adds four checks in `tools/tests/test_game_hud_spawn_stack.py`. Run `python3 -B -m unittest tools.tests.test_game_hud_spawn_stack` with Capstone and the local retail binary. The timer test executes 19 boundary values with two seeds, including branch delay slots. The stack analysis assumes normal ABI behavior and excludes arbitrary indirect entry and memory corruption.

The current ELF retains the frame-driver address load and cache routine save. Both the intervening update and the target remain placeholders. This audit adds no matching credit.
