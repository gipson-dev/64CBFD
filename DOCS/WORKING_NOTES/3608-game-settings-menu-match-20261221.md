# Settings menu

## Interface and behavior

The call at ROM 0x20C834 in `func_151DF1BC` uses mask 0x200200 for the vertical list with animated arrows. At 0x20DFD8, `func_151E09DC` supplies a mask from the menu table and requests the carousel. Both ignore the return register. The renderer reads an unsigned opacity byte and a signed fade byte. The earlier ABI placeholder occupied 28 bytes.

The alternate source stops at a missing indirect jump. The two original six-entry tables at 0x800AB9EC and 0x800ABA04 select the value formatting and descriptor length. The renderer walks 23 settings, draws enabled rows, clamps persisted values and updates selection, including wraparound and skipping disabled entries. Only icon labels move the text cursor down 22 pixels. The carousel closes the control-point arrays for cubic interpolation. Both callers provide a nonempty mask.

## Matching evidence

IDO -O2 -g3 reproduces the 328-byte frame, all 28 call positions and all 968 instruction words after relocation. Four relocation entries bind two compiler-local jump tables to their retail addresses. All 12 targets were checked against the ROM. The two tables move the existing `func_151E565C` table within the compiler object from 0x80 to 0xB0. Its linked address remains 0x800ABA38. The no-unroll pass still supplies `func_151E1744`.

The 3,872-byte slot at ROM 0x2107F4 has SHA-256 `891dd4509e9caa6c7388408dffbf5b25f0359144da3a3bd2fcc735659c66fd84`. All 59 neighboring functions passed comparison. The predicted image, isolated Make build and production build agree at ELF SHA-256 `607bc9aed79838b787db0e9c2e231fc23a2fc2e501c01900ed4f15bb77f8ea5c`. Checks preserved 5,914 other sized functions, 1,454 other objects and 189,088 protected bytes. Production reports zero address drift.

## Reproduction and limits

Run `python3 -m unittest tools.tests.test_game_settings_151e3344` on Linux with the built US checkout, Unicorn and 32-bit GCC. The 512 scenarios reached 952 of 968 instruction positions and all seven helper targets. Native C matched 352,000 bytes of menu state and helper traces at both -O0 and -O2. Changes to the spline spacing condition, icon label positioning, fade increment and score multiplier each broke parity. The linked round-ranking code, table and current C source also passed 1,024 frame comparisons.

The fixture uses deterministic sine and interpolation results and records the supplied control points. Live rendering, controller response and audio playback remain untested.
