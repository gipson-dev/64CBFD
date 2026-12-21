# Player aiming camera

## Interface and behavior

At ROM 0x155AF8, `func_15128540` passes the camera pointer in the delay slot and calls `func_151284C4` on a nonzero result. The recovered function preserves nonzero status values other than 2. State 2 updates the view or cancels aiming. The alternate source retains an assembly reference.

The camera resolves a one-based actor link, computes the initial heading, sets up the target position and marks the player bit on the selected actor. Depending on the mode, it queues one or two sounds with `func_15127520` and `func_151277B0`. Signed stick inputs follow a quadratic response curve. Separate pitch and yaw springs feed the direction vector. Zoom changes the view scale and near fallback. Retail retains two incompatible mode comparisons before the override byte read.

## Matching evidence

The 4,520-byte slot at ROM 0x153828 has SHA-256 `340400e33d0bbdd305df0fcbfb3abc8da876877e87757259881979099d10cc1c`. IDO -O2 -g3 emits the retail 208-byte frame and 1,130 words. After binding the literal pool, 851 words match directly. The other 279 differ in register and stack assignments, the early status return, the two shifted calls, branch delays and stick scheduling. The 294 checked ledger rows include relocation bindings for ten floating-point constants. The test independently derives those rows from the compiler object and checks the 40 literal bytes.

All 44 neighboring functions passed comparison. The isolated Make build, independent image prediction and production build agree at ELF SHA-256 `fa6d5e364476d5c1a41e7eefca12d4d6dc5bb1392907e63a1b2c904bb5330b43`. The image check preserved 5,914 other sized functions and 189,088 protected bytes. The final caller cast removes a pointer conversion warning and leaves the padded object and linked image unchanged.

## Reproduction and limits

Run `python3 -m unittest tools.tests.test_game_aim_camera_15126378` on Linux with the built US checkout, Unicorn and 32-bit GCC. The guest comparison ran 16,384 cases and reached all 22 retail call sites. For 1,024 of those cases, 32-bit native C reproduced 4,938,728 bytes of state, return values and helper traces at both -O0 and -O2. Changes to the actor type test, horizontal sensitivity and zoom coefficient each broke parity.

The test substitutes deterministic helpers for trigonometry, position lookup, smoothing, audio and other external calls. Live camera movement and sound playback remain untested.
