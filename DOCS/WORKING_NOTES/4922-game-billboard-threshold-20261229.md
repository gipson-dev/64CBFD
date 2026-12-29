# Game billboard threshold

The [per-view billboard callback](../../conker/src/game_16DC80.c#L75) (func_151408A4) now emits 164 of 576 words directly, up from 157 in [Note 3573](3573-game-billboard-match-20261220.md). Its 280-byte frame is unchanged.

Using 0.0001f for both horizontal comparisons lets IDO load the threshold at the visibility join. The build binds the pool at D_800A51F8, matching US offset 0x249CB8. The [pool verifier](../../scripts/verify-game-math-pools.py) checks the bits and both relocations at offsets 884 and 888. A one-bit mutation failed the check. Words 212?214 and 218?221 now match directly. The other four changed guard inputs at 211 and 215?217 retain their retail outputs.

Tools commit d69b0dd0 removes the corresponding reorder and branch adjustment from the [schedule](../../tools/experiments/game_billboard_schedule.py). The [test](../../tools/tests/test_game_billboard_151408a4.py) independently derived all 412 remaining guards. Raw and fitted guest runs each passed 768 cases including 512 quads. Native GCC at -O0 and -O2 agreed across 146,116 trace bytes. All 15 neighbors retained their payloads and relocations.

The private object and ELF matched the baseline. Production Make preserved all 1,475 object hashes, the ELF, map, linked binary and progress CSV. All 67,108,864 US ROM bytes matched with SHA-1 `4cbadd3c4e0729dec46af64ad018050eada4f47a`. The host port keeps its existing entry. Live rendering was not tested.
