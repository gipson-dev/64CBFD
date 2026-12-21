# Particle emitter

## Callback and behavior

`void func_1516DB90(ParticleEmitter1516 *self)` replaces the placeholder in `generated_19A8B0.c`. Two US callback entries point here at ROM 0x2302DC and 0x231420. No direct JAL was found. The 76-byte record comes from `func_1516D99C`. This reconstruction follows retail assembly and the existing particle factory. The alternate source labels its version non-matching.

The callback catches up missed bursts and applies a per-attempt probability, optionally scaled by remaining lifetime. Coordinates can be inline, read through a split pointer, or transformed from two actor anchors. Missing bone data skips the attempt. Directional motion overrides velocity and consumes a random draw even when its result is discarded. Width, height and motion spreads are applied before the 31-argument call to `func_1516D4E8`. Lifetime 0xFFFF bypasses expiry.

## Matching evidence

IDO -O2 -g3 matches the 392-byte frame, all 24 call positions and 729 of 762 words directly. The regression derives the 33 expected-word guards from the compact object by moving two packed-velocity address calculations into the delay slots of the position branches. It leaves the branches and relocations intact. All 29 neighboring functions were preserved. The 3,048-byte slot at ROM 0x19B040 has SHA-256 `0b0e15b06066a9b42c231c148cd14c793047d495e765d83d0043c763fee708b4`.

Independent prediction, mirrored Make and production agree at ELF SHA-256 `335ffbdba99e680dd7622769a14e9083433211d4b49c518f7f0f115c64e83168`. All 5,914 other sized functions, 1,454 other objects and 189,088 protected bytes were preserved. Production reports 5,482 / 5,510 exact with zero address drift.

## Reproduction and limits

Run `python3 -m unittest tools.tests.test_game_particle_emitter_1516db90` on Linux with the built US checkout, Unicorn and 32-bit GCC. Retail and unadjusted IDO agreed on 1,024 synthetic cases with 8,031 helper events and coverage of 733 of 762 words. Native C matched 127,056 output bytes across 512 cases at both -O0 and -O2 with undefined behavior traps. Changing speed scaling, lifetime expiry or motion saturation broke parity.

Helpers use deterministic models. The native build initializes velocity for malformed unattached records with flag 0x80 and no directional motion. That invalid combination is outside the parity claim. Live rendering and gameplay remain untested.
