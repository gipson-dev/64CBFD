# 3264 - Preset scroll

## Registration and state

Script preset 37 at 0x80088E4C selects `func_150C4E9C` in generated_F21D0.c. The installer `func_1509E900` writes the callback to record offset 0x38. Both paths in `func_15113E54` pass the record pointer. The callback occupies ROM [0xF234C, 0xF26DC).

The first call allocates 16 bytes and saves the source T coordinate. Modes 0 and 3 clear the speed and phase. Mode 2 increases speed by 25 times the tick count while below 300. Mode 1 slows towards 100, then takes the final step to the original T coordinate modulo 1024 and selects mode 3 when in range. The active vertex bank wraps by 10240 only when its first T coordinate falls below −10240. Odd modes select resource 0x1C0 and even modes select 0x2C1. The optional palette begins 512 bytes before the resource end.

## Matching and checks

The compiler emits 227 words with an 88-byte frame and 16 relocation sites. Eight expected-word guards exchange two independent instruction pairs at zero-based indices 76–77 and 79–80, insert a NOP after the comparison and adjust the four earlier branches crossing that NOP. The unguarded and corrected objects agree in guest execution. The final 228 words match retail. Five link comparisons passed, with all five neighboring functions and their constant pools preserved.

Guest comparisons used 128 fixtures covering first and cached calls, both banks, negative remainders, zero counts and the wrap threshold. Of 228 instructions, 224 executed. Indices 50 and 94 are skipped copies. The branch-likely delay slots at 109 and 120 would require a second correction after a signed remainder in [−1023, −1] already gained 1024. Native 32-bit GCC builds at -O0, -O2 and -O3 matched retail with modeled helpers and caught six deliberate mutations.

The production and isolated builds agreed across 1,455 objects. All 5,947 other function slots and 189,088 protected bytes stayed fixed. Six symbol table entries reordered without address changes. ELF SHA-256 `a1ffd00b765463459b866552f8fc2c061458d1d823ab4b84af204975d0f877c4`. The sibling port references this callback in recomp_scene. No port edit or visual gameplay test was performed.
