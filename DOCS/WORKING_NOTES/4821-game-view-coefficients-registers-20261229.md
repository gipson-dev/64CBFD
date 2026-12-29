# Game view coefficient commands

[emitViewCoefficients](../../conker/src/game/generated_18A8F0.c#L139) (func_1515D6D0) now emits 104 of 145 words directly. The SDK _SHIFTL macro packs the low 16 bits of each coefficient. Each command reloads its inputs so stores that overlap the coefficient table retain the original ordering. The four removed corrections were at words 127, 128, 129 and 140. The 41 remaining guards cover temporary register allocation at previously guarded offsets. All seven relocations and the 24-byte frame are unchanged.

## Verification

After a US build, run `python3 -B scripts/verify-view-coefficients.py` in WSL. The [verifier](../../scripts/verify-view-coefficients.py) checks register definitions and uses from words 78 through 140, guard coverage, compiler and fitted bindings, linked and retail bytes and four calls with their delay slots. Five private mutations of source registers, shifts and addressing were detected.

A private replay of the [Note 2868](2868-game-view-coefficient-commands-guarded-match-20261204.md) test models compared raw and fitted code against the expected command stream. All 1,001 guest cases and 1,740 caller-window cases passed, including 1,728 entries into the routine. All 145 words were reached. Tests cover four original caller windows and modeled helper calls. No full renderer or live hardware test was performed.

Native SDK32 UBSan tests passed 640 executions each at -O0, -O2, -O3 and -O2 with LTO. Seven negative controls were rejected, including a 15-bit mask substituted for the new 16-bit low-half field.

Independent fitting reproduced the entire 35-function object and ELF. Production Make preserved all 1,475 object hashes, 20,292 ELF symbols, map, binary and progress. The inventory retained 132 assembly entries. All 5,919 converted functions match with zero drift. The 67,108,864-byte US ROM matched SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a.
