# Record mask teardown and camera entry match directly in C - 2026-12-24

Both padded objects matched production byte for byte before installation.

| Function | Words | Guards removed | Change |
| --- | ---: | ---: | --- |
| `func_1503E260` | 89 | 2 | Index `D_800C6660[slot]` directly during teardown so IDO uses the original saved registers. |
| `func_1511FC60` | 318 | 9 | Reorder the camera state and type declarations to recover the original stack layout. Keep the initial actor type across helper calls. |

## Verification

- Run `python3 -B scripts/verify-mask-camera-stack.py` from the repository root after linking. All 407 instructions match after relocation. Neither function needs a guard.
- The mask checks cover 526 guest cases, 64 connected caller cases and 20 lifetime checks. The camera checks cover 2,560 guest cases.
- Native checks passed at -O0, -O2 and -O3. Each profile exercises 2,048 camera cases including actor type changes during callbacks, overrides, distance limits and pitch. Helper effects are modeled. Gameplay was not tested.
- Make recompiled both owners. All 1,475 object hashes, the linked ELF, map, extracted binary, progress files and 189,088 protected Game data bytes remained unchanged. A follow-up dry run was current.
- All 541 original slots were verified with 136 retained assembly slots. The 5,915 linked C functions remain exact. The 67,108,864-byte US ROM passed direct comparison and SHA-1 `4cbadd3c4e0729dec46af64ad018050eada4f47a`. There are 97,569 word guards across 1,769 functions and 4,146 guard-free functions (70.09% of 5,915).
