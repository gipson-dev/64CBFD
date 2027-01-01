# Init integer formatter

[The formatter](../../conker/src/libultra/libc/xlitob.c#L30) accepts an int
from the conversion dispatcher. Only the low byte selects the format.
Assigning that byte to code before the existing byte comparisons recovers
the register allocation for digit generation, division, copying and padding.
All six use-site casts were needed to reproduce this particular IDO output
in a 64-combination trial. The compiler profile is unchanged.

The raw object has 165 instructions. Eight substitutions schedule the entry
and save the original format argument. One checked insertion restores the
octal comparison constant after digit-table selection. Raw offsets 0x40
through 0x290 then match fitted offsets 0x44 through 0x294, including the
four call relocations. Two padding words complete the 168-word slot.
This removes 148 of the 157 rows recorded in [Note 642](642-init-integer-formatter-match-20261001.md).
The formatter remains guarded.

## Verification

Run [verify-init-integer-format.py](../../scripts/verify-init-integer-format.py)
with the US build. It checks eight relocation sites, the linked slot and
three caller instructions with their delay slots. Each of retail, raw IDO
and native C at -O0, -O2 and -O3 passed 1,440 cases against independently
formatted digits and expected padding. The cases include signed limits,
unsigned 64-bit values, high format bits and zero precision. Native negative
controls changed the zero-padding flag. The guest models division, remainder,
lldiv and memcpy. It does not test those helpers in isolation.

Private linking reproduced the production ELF and binary. Targeted Make
retained all 1,475 object hashes, ELF, binary, map and progress.csv. All
5,919 linked functions matched. The full 67,108,864-byte US ROM matched
SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a. Independent clean-build
verification remains open.

## Search handoff

The compiler option sweep covered all 45 guarded Init routines, including
the two 64DD units after adding SDK headers to the private build. No option
alone gave a complete direct match. Raw distance can overstate the work
when insertions shift later words. Compare aligned sequences and relocation
targets before choosing another compiler profile. The attachment, sequence,
slot updater, recycler and sound request experiments remain private.
