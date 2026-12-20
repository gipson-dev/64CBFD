# Trail impact and sound callback

Entry 4 of `D_8008A200` targets `func_150DC558` at ROM offset 0x109A08. The dispatcher at 0x151477C4 passes the actor in a0 and tests v0 after return. The callback returns 1 even when the ring is empty.

Starting at the newest point, the callback integrates vertical velocity and height. At the first point below the surface it processes three emission credits, drops older entries and clamps the new tail to the configured height. Two allocation paths discard remaining whole credits on failure. The oldest four slots get alpha values 0, 63, 127 and 190. Sound playback uses the optional base ID at payload + 278 and a byte timer at +276. The actor anchor at +84 follows the tail or clears for an empty ring.

## Direct match

The owner `conker/src/game/generated_108E90.c` uses the same 24-byte points and 284-byte payload as the emitter and constructor. Separate elevation variables and a pointer to the surface descriptor recover the saved register assignments. Expressing the byte stride as a signed 24 recovers the last nine words. IDO emits all 594 words with a 408-byte frame and no word guards. IDO evaluates the random draws in argument order at the impact and surface calls. A host conversion should sequence those draws explicitly because C leaves argument order unspecified.

## Verification

Tools `05094bec` adds two probes. Run `python3 -B tools/tests/game_effect_impact_150dc558_native.py /tmp/impact.bin` with IDO and 32-bit capable GCC, then `python3 -B tools/tests/game_effect_impact_150dc558_guest.py /tmp/impact.bin` with Unicorn. The first compares the raw relocated IDO body with retail and tests 576 native cases at each of -O0 and -O2. The earlier constructor and trail emitter probes also passed. The second exercises the retail dispatch fragment with 1,024 paired cases and detects a tail alpha mutation. Helpers are simulated. These checks do not establish gameplay or audio acceptance.

Independent prediction, isolated Make and production ELF agree at SHA-256 `ac19ed564c72e0f9396cf97153e796a56b96c5c56ab3c4c62fa9095c92748990`. All 11 neighboring functions, 5,925 other named functions, 1,454 other objects and 189,088 protected bytes stayed unchanged. No host-port files changed.
