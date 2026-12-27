# Directional effect emitter matches directly

[emitRandomizedDirectionEffects](../../conker/src/game/generated_17CAF0.c#L2382) (func_15154684) now compiles to all 128 retail words and 11 relocations. This closes the two floating multiply operand differences at +0x140 and +0x164 in [Note 4356](4356-game-direction-effect-guards-20261226.md).

The counter precedes the direction vector, keeping the vector at sp+128 in the 144-byte frame. The same argument macros used by the [band emitters](4460-game-band-emitters-20261227.md) let IDO schedule the scale and time draws inside the constructor call. Native builds explicitly sequence the angle draws before the vector calculation, then the scale, selector, duration, time and opacity draws before submission.

## Verification

With tools at 25ede27b, run the following after linking completes.

```sh
python3 -B -m unittest -v tools.tests.test_game_direction_effect_installed tools.tests.test_game_directional_particle
```

All four tests passed against the finished ELF. An initial run overlapped the linker and read an empty ELF. The rerun verified the one direct caller, descriptor stores, guard-free raw and fitted code, and linked bytes against the US image. The guest test covered 256 channel bytes and 124 of 128 instructions. The four divisor trap instructions were checked by byte comparison. The constructor fixture exercises allocation success and failure. Its native test now distinguishes the angle, selector and duration draws and supplies four distinct floating samples. The standard -O2 test and additional -O0 and -O3 runs with UBSan passed. Providers are modeled and no live gameplay test ran.

The private rebuild matched the full 41-function object. Production preserved all 1,475 object hashes, ELF, map, extracted binary and progress CSV. The complete 67,108,864-byte US ROM passed direct comparison and SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a. Existing Make recipe warnings remain.

The 88,682 remaining guard rows cover 1,041 Game, 57 Init and one Debugger function. All 5,919 linked C functions match with zero drift and the 132 assembly slots are unchanged.
