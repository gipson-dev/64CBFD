# Game packed-point slot registers

[buildPackedPointSlots](../../conker/src/game/generated_C1D70.c#L109) (func_1509499C) fills sixteen slots for [the point transform](../../conker/src/game/generated_C1D70.c#L91). The low nibble gives the first slot and the high nibble gives the inclusive last slot. Reversed bounds leave all sixteen slots empty. See [Note 1442](1442-packed-point-slot-provider-byte-match-20261016.md) for the original interface and assembly audit.

Converting the high nibble to u16 before adding one leaves the exclusive bound in the range 1 through 16. IDO now emits 49 of 71 words directly. Eleven guards were removed and eight expected words were updated. The 22 remaining guards retain the original replacements. No new offsets, relocations, stack frame or compiler settings were introduced.

## Verification

After a US build in WSL, run `python3 -B scripts/verify-packed-point-slots.py --behavior`. The [verifier](../../scripts/verify-packed-point-slots.py) compiles the current owner, checks raw differences against guard offsets and compares the fitted function with the ELF and prepared image. It replays the original oracles with the current slot builder and caller.

- 6,144 guest cases covered all packed bytes and all 71 words, including overlapping source and output memory.
- 4,608 simulated access faults checked the partial writes at each possible interruption.
- 2,048 connected cases exercised the 55-word caller, slot builder and 40-word matrix transform.
- 2,560 native 32-bit cases passed at each of -O0 and -O2. Four incorrect variants were rejected. These tests do not establish hardware fault behavior or gameplay.

The private fit reproduced the entire 19-function object and ELF. Production Make preserved all 1,475 object hashes, 20,292 ELF symbols, map, binary and progress. The assembly inventory retained 132 entries. All 5,919 converted functions match with zero drift. The 67,108,864-byte US ROM matched SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a.
