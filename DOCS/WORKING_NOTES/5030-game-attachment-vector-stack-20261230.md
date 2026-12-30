# Game attachment vector stack layout

[func_150FB324](../../conker/src/game/generated_126F60.c#L868) transforms three
attachment points, subtracts the origin from the direction point and sends
the result to the second effect. The [dispatcher](../../conker/src/game/generated_50D80.c#L2454)
passes the low selector byte and context 1 for actor type 0x86.

## Stack offsets

Declare the matrix pointer and active owner together before the four
initialized vectors. The matrix is still assigned only inside the
attachment check. No call, subtraction or argument expression changed.

The matrix now occupies stack offset 0x78. The four vector addresses
are 0x68, 0x5C, 0x50 and 0x44. IDO changed eight words in the 100-word
raw function. Words 5, 6, 7, 15, 60, 80 and 90 no longer need guards.
Word 79 uses the correct offset but still needs scheduling. All 11
relocations stayed in place. The 101-word retail slot retains one inserted
owner reload and 14 replacements, including the branch adjustment.

## Verification

The private replay used the current source and SDK header with the
[guest](../../tools/tests/game_attachment_vector_effect_150fb324_guest.py),
[caller](../../tools/tests/game_attachment_vector_effect_150fb324_callers.py)
and [native](../../tools/tests/game_attachment_vector_effect_150fb324_native.py)
harnesses. The guest required no private stack address translation.
It retained the instruction order mapping and accounted for the extra
retail owner reload. The 256 direct cases and 384 dispatcher cases
passed. All 214 raw fault prefixes preserved the expected consumed
operands, calls and packets under that mapping. This does not establish
identical intermediate state at every fault. Native checks passed 2,048
cases per profile at -O0, -O2 and -O3 and rejected all 12 negative
controls. Helper calls were simulated.

The private object and ELF matched baseline. The 16 other routines and
the literal pool were unchanged. Focused Make preserved all 1,475 object
hashes, ELF, map, binary and progress CSV. All 5,919 converted functions
matched without drift. The 67,108,864-byte US ROM retained SHA-1
`4cbadd3c4e0729dec46af64ad018050eada4f47a`.

## Separate renderer trial

A private variation of `func_151564F8` reduced 37 differences to 33
by reversing the camera coordinate reads. It was rejected to preserve
retail access order.
