# Actor movement and tilt

## Interface and behavior

`void func_15051558(struct127 *actor, f32 x, f32 z, u16 angle)` replaces the placeholder in `game_77AD0.c`. The retail call in `func_1504CB98` at ROM 0x7DE7C supplies the actor, coordinates and angle. The caller still needs reconstruction. The routine handles movement transitions, jump and run timers, heading, and pitch and roll smoothing. In water it derives tilt from surface height and forward speed. The latch at 0x162 is a byte even though the shared view declares a halfword.

## Matching evidence

The standard IDO -O2 -g3 build emits the 152-byte frame and all 13 calls at their retail locations. It matches 545 words directly. The regression test derives the 204 ledger entries from the compiler output. They adjust register allocation, scheduling and delay slots, including zero reuse in the water path. The padded object and linked slot match all 2,996 bytes at ROM 0x7EA08, SHA-256 `3f32a107fba0cf0c03848fec9405b0cd42863dba8c0b767c1850e3d6ef1d68d3`.

Independent image prediction, mirrored Make and production agree at ELF SHA-256 `176a9928501ddc9e175b673c839438223b9ab8d83bd165c6ea88ce80a9bdfaac`. All 5,914 other sized functions, 1,454 other objects and 189,088 protected data bytes were preserved. Production reports 5,479 / 5,510 exact with zero address drift.

## Reproduction and limits

Run `python3 -m unittest tools.tests.test_game_actor_movement_15051558` on Linux with the built US checkout, Unicorn and 32-bit GCC. Retail and direct IDO agreed in 2,048 synthetic MIPS cases with 10,091 helper events. The replay executes the original direction and smoothing helpers and models the other calls. It reached 745 of 749 retail instructions, missing zero-based indices 193, 251, 352 and 520.

With modeled helpers on both sides, native C matched 678,604 output bytes across 512 cases at each of -O0 and -O2 with undefined behavior traps. Changing the jump timer or water tilt clamp broke parity. Live gameplay remains untested.
