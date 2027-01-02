# Resource sweep argument registers

[The allocation screen](5424-ido-allocation-screen-20270101.md) found
that adding -noprecolor to the isolated -no_r23 profile recovers the
retail count and resource registers in func_15114A1C. Both call delay
slots now move the resource from a1 into a0 directly. The C body and
the other functions' profiles are unchanged. The 94-word sweep retains
19 guards, down from 34 in [Note 5421](5421-game-resource-sweep-20270101.md).
All 19 only rename saved registers. Testing 288 source forms under ten
profiles found no lower score.

Run `python3 -B scripts/verify-resource-sweep.py` under WSL to check the
closed register mapping, 18 bindings, fitted object and linked US slot.

The private symbolic check uses a0 as the live count at the loop head.
Both entry paths and 16 inductive paths passed. Guest checks passed 576
cases per stream, 48 caller windows per stream and 292 normalized fault
prefix comparisons. Words 51 and 68 remain outside dynamic coverage.
The exact source body passed 576 native cases per SDK32 profile at
-O0, -O2 and -O3 with seven effective negative controls.

The private fitted object, ELF and binary matched. Targeted Make preserved
all 1,475 production object hashes, ELF, map, binary and progress CSV.
All 5,919 linked functions matched. The 67,108,864-byte US ROM retained
SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a.

Private evidence is in conker/build/asm-5437-private.
