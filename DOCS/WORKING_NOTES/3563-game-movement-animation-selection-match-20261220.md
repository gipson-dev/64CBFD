# Movement animation selection

`func_1504C0E8` in `game_77AD0.c` smooths the signed value at state offset 0x12. It clears small residual values from -29 through 29 when the target is zero. A special animation helper can consume the update or return control to the movement selector. The normal path combines 40% horizontal velocity with 60% input speed. It chooses the animation, playback rate and blend, with overrides for the chase flags, actor state, button 0x2000 and rapid stops.

The US caller `func_1504CB98` passes the actor, a flag and floating-point speed at 0x15051148. The caller remains a separate placeholder. Its original assembly establishes the calling convention. The separate PC port already has a generated implementation. No host changes were needed.

## Matching and verification

IDO emits a 64-byte frame and 469 of 475 words directly. Six checked words move the actor-state reload onto the path returning from `func_15064B94`, adjust the bypass branch and schedule the controller load against an independent constant. The controller address retains its paired relocations. The schedule test derives the result from compiler output without reading the word ledger.

Run `python3 -B -m unittest tools.tests.test_game_motion_1504c0e8` with the US inputs, IDO, Unicorn and a 32-bit C toolchain. The raw and retail MIPS bodies agreed across 768 cases, including replacement of the state pointer by the special helper. The nine unvisited words follow unconditional branches and their delay slots. Both native optimization levels reproduced the helper arguments and observed state changes. Four negative controls changed the trace. Helpers are simulated. Integrated gameplay and hardware behavior remain untested.

The independently predicted image, isolated Make and production ELF agree at SHA-256 `f4ababdb193a993b0f9da96cf5336d77cad803f514a66dfac890271e71d8a0a2`. All 57 neighboring functions, 5,922 other linked function bodies, 1,454 other objects and 189,088 protected bytes were preserved. The image audit accounted for 34 symbol metadata moves.
