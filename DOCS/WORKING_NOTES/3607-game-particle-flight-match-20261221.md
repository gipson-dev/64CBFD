# Particle flight

## Callers and behavior

At ROM 0x1A3FA8 and 0x1A4008, `func_1517685C` passes a particle record to `func_15175958`. The call at 0x1A4284 in `func_15176B84` uses the same pointer convention. The alternate draft's floating-point signature disagreed with these callers. Both positional sound declarations follow the Init definitions, including the five trailing signed halfwords.

The update fades particles in and out, steers them between two radii, samples the ground and changes the model near the middle of the wing stroke. Variants 8 and 9 can enter an inward spiral. The routine updates positional audio and checks a second view before removing an offscreen particle when required.

## Matching evidence

IDO -O2 -g3 produces 956 words with a 200-byte frame. After relocation, 576 words match at their original positions. All 24 calls occur in retail order. The 252 expected-word guards bind three float literals and normalize register assignments, instruction ordering and branch delay slots. Five inserted words account for the difference in length. The test independently derives the guard rows from the compiled object and checks all 126 relocations and the linked function.

The 3,844-byte slot at ROM 0x1A2E08 has SHA-256 `8a236c403d587eefeade56285ce49298490fb859c085d9cd831d94529a266dea`. All eight neighbors passed comparison. The predicted image, isolated Make build and production build agree at ELF SHA-256 `29ad51e662d09c3071073b9fca6eb1d229fedadfc1e98889f80741a1ffab7292`. Checks preserved 5,914 other sized functions, 1,454 other objects and 189,088 protected bytes. Production reports zero address drift.

## Reproduction and limits

Run `python3 -m unittest tools.tests.test_game_flight_15175958` on Linux with the built US checkout, Unicorn and 32-bit GCC. In 4,096 scenarios the unadjusted IDO code matched the original record updates and helper calls. The cases reached 935 of 961 original instruction positions and all 12 helper targets. Native C matched 1,537,884 bytes at both -O0 and -O2. Deliberate changes to the half-turn, altitude timer, model choice and minimum spiral radius each broke parity.

The test supplies deterministic helper responses. Actual audio playback, on-screen movement and hardware behavior remain untested.
