# Color effect pool update

The frame routine `func_151749F8` calls `func_151880C0` at 0x15174A70 when `D_800BE616` is clear. The update takes no arguments and returns no value. It replaces the last placeholder in `conker/src/game/generated_1B5370.c`.

## Record layout and behavior

The pool at `D_800DF700` holds five 36-byte records. The last eight bytes hold a phase or step at +0x1C and a timer or blend limit at +0x20. The constructor clears the full 12-byte state block. The first word of that block remains unnamed in the retail evidence.

| Mode | Blend update |
| --- | --- |
| 0 | Keep the blend set by the caller. |
| 1 | Sample sine before advancing the phase and subtract one turn on wrap. |
| 2 | Flash for eight ticks, then take the next delay from the eight-byte table at `D_800A7390`. |
| 3 | Ramp toward a limit and use the retail random generator to choose holds and reversals. |

All paths cache the interpolated red, green and blue channels. Indexing the typed pool directly lets IDO derive the same pointer loop as retail. The expression order is start plus the difference multiplied by the blend.

## Verification

ROM 0x1B5570 through 0x1B5CB7 matches all 466 instructions after ordinary relocation. The final eight bytes through 0x1B5CBF are zero padding. The build binds the single-precision full turn to `D_800A7398`. No word guards were added. All five other functions in the owner retain their original bytes.

Tools commit `5c7d24d0` includes the probes. Run `python3 -B tools/tests/game_color_pool_151880c0_native.py /tmp/color-pool.bin` and then `python3 -B tools/tests/game_color_pool_151880c0_guest.py /tmp/color-pool.bin` on Linux with Unicorn. The 32-bit native probe passed at -O0 and -O2. The guest executed the retail call and delay slot with retail sine and random routines. All 1,200 paired cases agreed on pool bytes and random state. The probe also checked RGB interpolation, stack and register preservation, inactive entries and surrounding bytes. A removed red-channel store failed the negative test.

Independent image prediction, isolated Make and production agree at ELF SHA-256 `79c2f0d1ad83f53a7d878e22a4b07e3cef6eea32d3f63f4e93f9c23bc82091c4`. The checks preserved 5,925 other named functions, 1,454 other objects and 189,088 protected bytes. The host recompilation output already contains this routine. No host files were changed. In-game rendering remains unverified.
