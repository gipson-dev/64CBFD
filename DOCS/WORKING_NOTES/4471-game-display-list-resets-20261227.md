# Four single-command graphics helpers match directly

| Function | Name | Raw words | Guards removed |
| --- | --- | ---: | ---: |
| [func_1510E634](../../conker/src/game/generated_13AE20.c#L301) | appendQuadModelViewReset | 13 | 8 |
| [func_15166FD8](../../conker/src/game/generated_193E50.c#L170) | appendEffectModelViewReset | 13 | 8 |
| [func_15094F40](../../conker/src/game/generated_C1D70.c#L173) | appendTextureImageResetList | 12 | 9 |
| [func_15096934](../../conker/src/game/generated_C1D70.c#L604) | appendPrimitiveColorResetList | 12 | 9 |

The two matrix callbacks retain their distinct parameter widths and use gSPMatrix to load D_80089470 into modelview without pushing. The two display-list calls keep their word and byte cursor types. APPEND_VIEW_LIST emits both stores and the eight-byte advance in one expansion. This restores the original cursor register, independent instruction order and return sequence. The first list clears the cached texture address. The second clears the flag that suppresses primitive color output.

## Verification

Run `python3 -B scripts/verify-display-list-resets.py` from the repository root with the linked US build, IDO, Unicorn and the 32-bit native toolchain. All 50 raw words and 12 relocations matched the installed objects with no guards. Both callback table entries and all six direct call sites were checked. The retail and linked Game sections agreed byte for byte. Each image passed 64 guest cases covering packet contents, adjacent memory, cursor results and global resets. Native 32-bit tests passed six UBSan profiles at -O0, -O2 and -O3 with strict aliasing on and off. No gameplay test ran.

The three private objects cover 29 functions. All 1,475 production object hashes, ELF, map, extracted binary and progress CSV stayed identical. The entire 67,108,864-byte US ROM matched by comparison and SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a. Existing Make recipe warnings remain.

The 88,242 guard rows cover 1,029 Game, 57 Init and one Debugger function. All 5,919 linked C functions match with zero drift. The retention audit still accounts for 132 assembly slots.
