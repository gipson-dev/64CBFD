# Game keyed resource record - 2026-12-28

[findOrClaimResourceRecord](../../conker/src/game/generated_49D30.c#L2234) (func_150234A4) now emits 76 of 78 words directly. Two of the 13 guards from [Note 2196](2196-game-keyed-resource-record-lookup-match-20261108.md) remain. They exchange the independent HI16 instructions and their symbols at offsets +0x0C and +0x10. The 40-byte frame and 13 relocations are preserved.

Increment the unsigned key before initializing the two result pointers and table bounds. A flagged match resets the first entry even if the matching key was later in the table. Passing that address through the O32 unsigned word keeps the reset argument in a0 and recovers the following temporary registers. The signed halfword comparison, wrapped key and empty-record selection remain intact.

[Regression](../../scripts/verify-keyed-resource-record.py) checks the raw and fitted owner, linked US slot, reset helper and 13-word caller window. The reference model covered 3,986 guest cases, 24 alias cases, 41 fault prefixes, 72 connected reset cases and 180 bounded caller cases. The release provider is modeled. Each of -O0, -O2 and -O3 passed 88,000 native table and canary cases and rejected six controls with undefined behavior checks enabled.

Against fc3ee9e12 the other 55 raw functions retained their bytes and bindings under all three owner profiles. Independent linking and production preserved all 1,475 fitted objects, ELF with 20,292 symbols, map, binary and progress CSV. Verified 814 native names and seven effect definitions. All 5,919 linked functions match without drift and 132 assembly entries remain. The 67,108,864-byte US ROM verified against SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a.
