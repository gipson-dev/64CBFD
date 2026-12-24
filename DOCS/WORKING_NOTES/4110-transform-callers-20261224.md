# Direct IDO matches for two transform callers - 2026-12-24

Removed four expected-word guards. Both functions already counted as linked exact, so conversion totals stay unchanged.

| Function | Change | Raw words | Relocations |
| --- | --- | ---: | ---: |
| func_1505A184 | Capture pitch cosine before scaling distance. IDO now spills and reloads yaw at sp+0x20. | 51 | 8 |
| func_1511F31C | Declare the actor and selector index before the matrix and reuse a signed intermediate for coordinate truncation. IDO now allocates and releases 0x90 bytes. | 51 | 5 |

This supersedes the frame guards in [Note 1388](1388-special-object-position-matrix-frame-and-guarded-match-20261015.md). The matrix stays at sp+0x48 and the three outputs at +0x44, +0x40 and +0x3C. Both source changes use the existing compiler profiles.

## Shared entries

Game has 35 direct calls to 150AD780 and 45 to 150AD78C. The first entry adds pi/2 to f12 and falls into the sine implementation. Both addresses remain live. The angle caller enters the first twice and executes the second four times.

There are six direct Game calls to 150A7A00. It saves ra in t9 and sets ra to 150A7A14 before jumping to the XYZ transform at 150A7960. The continuation needs the matrix pointer and the original f0, f2 and f4 for W before returning through t9. Keep these shared assembly entries. No independent direct Game call to 150A6354 or 150AC9B0 was found. The former restores f20 and f21 from t1 and t2. The latter jumps to 150AC2D8. Direct-call counts alone cannot exclude indirect users.

## Checks

- Run `python3 -B scripts/verify-transform-callers.py` with the WSL toolchain and Unicorn. It checks raw compiler bytes and relocations against both production objects, then executes 90 angle cases, eight attachment cases and a four-output transform per image. Actor lookup and matrix construction are fixtures. The trigonometry and transforms execute as guest code.
- A separate native GCC harness with host trig and fixture callbacks passed 3,336 cases at each of -O0, -O2 and -O3 with undefined-behavior traps.
- Private padding and assembly reproduced both prior objects. Focused Make rebuilt both owners and linked the production image. All 1,475 object hashes, map, progress CSV, ELF and extracted image stayed identical. Existing Make recipe warnings and two unrelated pointer/integer warnings in game_83300.c remain.
- The 541-slot inventory passed. The ELF recount found 5,919/5,919 C matches. Independent US reproduction passed for 67,108,864 bytes with SHA-1 `4cbadd3c4e0729dec46af64ad018050eada4f47a`.
