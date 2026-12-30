# Target steering yaw correction

[steerActorTowardTarget](../../conker/src/game/generated_B3020.c#L3229)
(`func_1508CAD8`) keeps the same six arguments and return convention
described in [Note 3604](3604-game-target-tracking-match-20261221.md).
The signed yaw error stays in angleDelta through the reset test. Only
then does the function save turn for steering and reuse angleDelta for pitch.

IDO now keeps the wrapped error in f2 through the comparison and selects
the retail floating-point registers after the pitch call. This removes
93 guard rows. The 859-word body still needs 59 rows including three
insertions to reproduce 862 retail words. At unchanged offsets, direct
matches rose from 305 to 307. The largest remaining shift moves the yaw
save from word 387 to just before the pitch call.

Run `python3 -m unittest tools.tests.test_game_target_tracking_1508cad8`
on Linux after building US. The test checks the caller, derives all rows
and compares the fitted bytes to the ROM, object and linked ELF.
Raw MIPS and retail agreed across 320 scenarios reaching 838 retail
instruction positions. Native C matched 2,774,472 bytes at both -O0 and
-O2. The three negative controls also passed. Helpers are simulated.
This does not establish live gameplay or hardware behavior.

The production build preserved all 1,475 object hashes, the ELF, binary,
map and progress CSV. All 5,919 converted functions matched without drift.
The 67,108,864-byte US ROM retained SHA-1
`4cbadd3c4e0729dec46af64ad018050eada4f47a`.
