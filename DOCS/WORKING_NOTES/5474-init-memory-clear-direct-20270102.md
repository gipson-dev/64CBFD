# Init memory clear - 2027-01-02

[clearInitWorkArea](../../conker/src/init_1420.c#L15) now matches all nine
words at 0x10001420 directly from IDO. Both D_80043B40 relocations agree
with the former fitted object. All six guard rows were removed. This moves
Init to 450 of 492 guard-free functions and the total to 5,193 of 5,919.
There are 135 more to reach 90% at this denominator.

## Why the allocation changed

A separate start pointer keeps the cursor assignment after formation of
the end pointer. The [paired compile](../../conker/Makefile#L698) uses
-Wo,-no_const_in_reg,-nordstore for this function only. The high address
half now goes through t6, the exclusive end through a0 and the cursor
through a1. The primary build still supplies the six neighbors. The options
are a reproducing profile, not evidence of the original build flags.
The signature and callers in init_1050.c and init_1420.c are unchanged.
No assembly was converted or reclassified.

## Verification

Run the following from the project root with the US build and Unicorn.

    python3 -B scripts/verify-init-clear.py
    python3 -B -m unittest -v tools.tests.test_init_memory_clear tools.tests.test_init_diagnostic_cleanup

The [leaf check](../../scripts/verify-init-clear.py) reads the selected Make
command, compiles fresh, resolves the two relocations and compares 36 bytes
with the original image. The emulator traced 1,016 consecutive word stores
per execution from 0x80043B40 through 0x80044B1C inclusive. Six runs
covered three initial patterns, repeated clearing and both adjacent
sentinels. All seven native and diagnostic tests passed. The host fixture
uses a low address to model the 32-bit guest address calculation.

The private link reproduced the ELF and binary. Targeted production Make
preserved all 1,475 object hashes, ELF, map, binary and progress CSV.
All 5,919 converted functions matched. The 67,108,864-byte US ROM retained
SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a.
