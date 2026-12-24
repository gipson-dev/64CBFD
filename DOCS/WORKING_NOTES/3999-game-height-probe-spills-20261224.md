# Height probes use retail stack slots - 2026-12-24

In `generated_1D6E80.c`, declaring the actor before the position array and using the owner argument directly puts the saved hit pointer at SP+0x2C in `func_151A99D0`, `func_151A9FC8` and `func_151AA09C`. This removes two guards per callback. In `func_151A9BA0`, keeping the owner alias after the array puts the original actor at SP+0x3C across the query and effect calls. Four guards disappear and the sound still targets the original actor.

The remaining six words per effect probe and seven in the sound probe reorder the initial loads, constants and position setup. The linked instruction multisets agree. These four routines still require scheduling guards.

## Verification

- Run `python3 -B scripts/verify-height-probe-spills.py` from the repository root with the matching toolchain. The verifier compares bound IDO output and retail code against the same model for 648 cases per function per image (5,184 executions). Cases cover the threshold, NaNs, infinities, hits, misses, owner and position changes and actor replacement. Native 32-bit tests passed at -O0, -O2 and -O3.
- Make rebuilt one owner. All 1,475 object hashes, the linked ELF, map, extracted binary, progress files and 189,088 protected Game data bytes remained unchanged. A follow-up dry run was current.
- All 541 original slots were verified with 136 retained assembly slots. The 5,915 linked C functions remain exact. The 67,108,864-byte US ROM passed direct comparison and SHA-1 `4cbadd3c4e0729dec46af64ad018050eada4f47a`. There are 97,659 word guards across 1,784 functions and 4,131 guard-free functions.
