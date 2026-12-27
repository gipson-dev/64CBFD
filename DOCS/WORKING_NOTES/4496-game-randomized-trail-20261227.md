# Randomized trail emitter

[emitRandomizedTrail](../../conker/src/game/generated_1D92F0.c#L1212) (func_151AEAB4) submits a velocity vector and randomized lifetime to func_151DA6F8. The three incoming words, byte views of the two selectors, 13 calls and 18 submission arguments retain the contract in [Note 2525](2525-game-randomized-trail-emitter-guarded-byte-match-20261117.md).

Declaring lastValue before the captured samples moves the local block down four bytes inside the same 152-byte frame. IDO changes only 26 stack displacements. All 21 relocations retain their bindings. Of those 26 instructions, 23 now match directly and three still need other corrections at raw offsets 0x2C, 0xD0 and 0x11C. This leaves 33 checked rows and three insertions for the 120-word compiler output in the 123-word slot.

## Verification

- Run `python3 -B scripts/verify-random-effect-router.py` after the build. It checks the 26 raw changes against the original manifest, independently verifies the original normalized schedule, and compares the current linked slot and guard positions to retail.
- The raw emitter passed 928 guest cases. Native builds at -O0, -O2 and -O3 each passed 592 cases. Four mutations failed as expected. The caller passed 240 synthetic and 224 retail-threshold guest cases, three native profiles and two negative controls.
- The 33-function object, all 1,475 production object hashes, ELF, map, binary and progress CSV stayed unchanged. The assembly audit retained 132 slots. The 67,108,864-byte US ROM matched SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a. Existing duplicate Make recipe warnings remain. No gameplay was tested.

There are 87,822 guard rows across 1,017 Game, 57 Init and one Debugger function.
