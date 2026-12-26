# Fixed and randomized spray builders directly from C

The two builders in game_EF410.c share a 136-byte descriptor and a 160-byte stack frame. Moving the remaining float initializers immediately after field36 brings the final constant load forward in each routine. Neither change moves a write across the random draw or emitter call.

| Function | Native alias | Raw words | Relocation sites | Guards removed |
| --- | --- | ---: | ---: | ---: |
| func_150C2290 | emitFixedSpray | 101 | 9 | 8 |
| func_150C2558 | emitRandomizedZSpray | 106 | 4 | 7 |

Run python3 -B scripts/verify-game-spray-builders.py with the tools submodule available. The verifier compares fresh IDO bytes and relocations with the fitted object and checks the bound words against the ELF and US image. It supplies the current source to both SDK32 fixtures. The historical fixture field source_installed compares against the older guarded file hash and is false for the revised owner.

Each of the four streams passed 1,024 fixed and 1,028 randomized cases, covering all 207 words. Guest checks include all 136 seeded descriptor bytes and three fixed and five randomized caller cases. The randomized window checks all 15 argument words. Fault checks compared 102 access prefixes per builder across the retail, fitted and linked streams. Four invalid float conversions were checked only up to the conversion boundary. Native tests passed the same case counts per profile at -O0, -O2 and -O3 and rejected six fixed and eight randomized mutations at -O2. These checks exercise caller windows and intercept emitter calls. They do not run complete parents or live gameplay.

The other 16 functions retained their raw code and relative relocations. Independent padding and assembly with D_800A02C0 reproduced the full fitted object. Focused Make preserved all 1,475 object hashes, ELF, map, binary and progress CSV. Existing duplicate recipe warnings remain. All 5,919 linked C functions match without drift. The retention audit passed for 132 assembly slots. The complete 67,108,864-byte US ROM matched SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a.

91,289 guard rows remain across 1,194 functions, including 1,135 Game, 58 Init and one Debugger function.
