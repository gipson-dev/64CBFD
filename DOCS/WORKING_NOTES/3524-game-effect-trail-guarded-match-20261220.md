# Trail emission and expiry

The indirect call at 0x15147820 selects `func_150DCEA0` through entry 4 of `D_8008A23C`. The callback takes the actor in a0 and returns 1. It replaces a zero-return placeholder in `conker/src/game/generated_108E90.c`. The constructor at `func_150DBD70` shares the payload layout. Field names reflect observed use, with unresolved fields still labeled by offset.

The callback interpolates new points from the previous origin, updates height and velocity, and evicts the oldest point on ring wrap. Failed particle allocation discards the remaining whole particle credits for that point. When the countdown goes negative the newest four entries receive alpha values 0, 63, 127 and 190, and the emitter stops.

## Compiler and linker

IDO emits 486 words with a 272-byte frame. After aligning two missing instructions, 483 words agree. Four expected-word checks adjust one branch displacement, move the frame delta load past the reciprocal, and restore the multiply and saved copy through f0. The linked slot matches all 488 retail words. A direct compiler match remains open.

## Verification

Tools `cf33e84d` adds two probes. Run `python3 -B tools/tests/game_effect_trail_150dcea0_native.py /tmp/trail.bin` with IDO and 32-bit capable GCC, then `python3 -B tools/tests/game_effect_trail_150dcea0_guest.py /tmp/trail.bin` with Unicorn. The native probe passed 128 cases each at -O0 and -O2. The constructor probe also passed again. The guest probe compared 1,024 paired raw and retail runs through the dispatch fragment, including actor, points, payload, helper calls and particle packets. It detected a mutation of the final fade value. Helpers are simulated. Gameplay remains unverified.

Independent prediction, isolated Make and production ELF agree at SHA-256 `bb849f83026ac1ddaa4f013e2dcc26b2cacba16524772471690069091174468f`. All 11 neighboring functions, 5,925 other named functions, 1,454 other objects and 189,088 protected bytes stayed unchanged. No host-port files changed.
