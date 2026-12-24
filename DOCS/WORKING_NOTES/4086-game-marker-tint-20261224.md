# Marker tint matches without guards - 2026-12-24

[Note 3744](3744-game-marker-tint-20261222.md) established the slot 8 marker callback and its callers. The C body of `func_151CBC60` now lives in `conker/src/game/marker_tint.c`. Compiling it separately places the reciprocal of 35 (0x3CEA0EA1) first in the literal pool. The Makefile binds this pool to D_800AAEBC. This removes both former HI16 and LO16 guards while preserving all 349 words and five ordered relocations.

Run `python3 scripts/verify-marker-tint.py` after building. It checks the callback pointer at 0x8008ACE8, the compact object against the padded function, and the literal against the ELF and US reference. A controlled sampler drives 32 cases each in MIPS and SDK32 at -O0, -O2 and -O3. These cover repeated and changed samples, disabled fades, fractional time steps, exact expiry and overshoot. The guest checks all 216 resource and surrounding bytes.

The production rebuild preserved all 1,475 object hashes, the ELF, map, progress files and 189,088 protected bytes. All 5,915 linked C functions and the complete 67,108,864-byte US ROM matched. SHA-1 was `4cbadd3c4e0729dec46af64ad018050eada4f47a`. There are 96,983 guards across 1,649 functions and 136 assembly functions remain.
