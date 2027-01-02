# Init sequence table offset - 2027-01-02

The [sequence verifier](../../scripts/verify-init-sequence.py) now tracks
three stack values in [replacePlayerSequence](../../conker/src/init_8180.c#L329).
This corrects the pointer description in [Note 5380](5380-init-stack-and-channel-screens-20270101.md).
The guarded value is idx multiplied by four. The sequence ID pointer
already matches. Instruction offsets below are relative to func_10008CE8.

| Value | IDO slot | Retail slot | Store | Loads |
| --- | --- | --- | --- | --- |
| Player and buffer table byte offset | SP+0x28 | SP+0x34 | 0x40 | 0xF4 and 0x198 |
| Sequence ID address | SP+0x2C | SP+0x2C | 0xDC | 0x18C |
| Replacement source | SP+0x3C | SP+0x3C | 0x150 | 0x16C |

The trace checks the actual words stored and reloaded for each path.
Reusing a sequence skips the source spill. Allocation failure skips
the source and ID reloads and the final table offset reload. The first
offset reload executes in a branch delay slot even for reuse.

All 192 paired guest cases passed. Moving the complete offset lifetime
to SP+0x30 in a private copy preserved public behavior, but the trace
rejected it when expecting SP+0x28. Six native polling cases and two
negative controls passed at each of O0, O2 and O3.

Three private screens used explicit byte offsets, cached indices and
direct ID lookups. Their best alternatives at retail size differed in
14, 16 and 13 positions respectively. Retain the three guards. Future
trials should keep the independent ID pointer and source slots fixed
and target the common four-byte stride expression before the stop call.

Guard counts passed. All 1,475 fitted object hashes, ELF, map, binary
and progress CSV were unchanged before and after US ROM verification.
The full 67,108,864 bytes retained SHA-1
4cbadd3c4e0729dec46af64ad018050eada4f47a. No production source or
matching counts changed. This was an incremental verification.
