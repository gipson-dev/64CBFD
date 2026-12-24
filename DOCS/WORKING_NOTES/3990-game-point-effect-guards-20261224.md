# Three point effects now match directly - 2026-12-24

The three callbacks from [Note 2325](2325-game-alternate-point-effect-triple-guarded-match-20261112.md) now compile directly from `conker/src/game/generated_173D40.c`. Each uses the original 0x58-byte frame. Removed all 19 word guards per callback, 57 total.

| Callback | Slot provider | Extra effect at amount >= 115 |
| --- | --- | --- |
| func_15147318 | D_8008FD04 | Slot 0 before the provider |
| func_15147478 | D_8008FD1C | Slot 6 after the main effect |
| func_151475D8 | D_8008FD30 | Slot 11 after the main effect |

The interface stays `(u8 *actor, s32 mode, s32 amount)`. Expressing the low byte as `(s32)(u8)mode` at both uses lets IDO share its promoted value at sp+0x20, with the result at sp+0x28 and position at sp+0x4C. A named selected local produced a 0x60-byte frame and a different spill location. Keep the provider call in a separate statement. It can change the actor and constants before the main effect reads them.

## Verification

Tools commit `caa9ffdf` updates the three source fixtures and rejects word patches on these callbacks. Run `python3 -B -m unittest tools.tests.test_game_alternate_point_effect_triple` in the US build environment. All nine tests passed.

- All 264 executable words and 27 relocations match before padding. The third slot also has two alignment words. Both padders agree on all 13 functions. The private compact comparison with the previous owner found precisely the 57 expected instruction changes and no metadata or relocation changes in the parsed functions.
- The guest tests covered 4,608 reference cases, 320 connected caller cases, 112 retail provider cases and 120 alias cases per callback. The raw, padded and retail bodies now read the same private mode slot. Corrupting one bit in each of the 264 instruction positions was detected.
- Each of -O0, -O2 and -O3 passed 4,320 native cases and 15 negative controls. The native conversion inputs are finite and in range. No host gameplay test was performed.
- Production Make recompiled one owner. All 1,475 object hashes, ELF, map, extracted binary, progress files and 189,088 protected Game data bytes stayed identical. The follow-up dry run was current. The 541 original inventory slots and all 5,915 linked C matches passed.
- The full 67,108,864-byte US ROM matched SHA-1 `4cbadd3c4e0729dec46af64ad018050eada4f47a`. The guard table now has 97,859 rows. Of 5,915 converted functions, 4,116 use no word guards and 1,799 still use guards. No conversion credit changed.
