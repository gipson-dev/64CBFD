# Actor byte selection - 2027-01-02

[applyActorByteSelection](../../conker/src/game_A28B0.c#L100)
(func_15075650) matches all 141 words and 17 relocation sites. In the
0xFE path a successful replacement writes the selection and reloads the
actor before clearing its state. The IDO expression multiplies the stored
selection by zero to keep it live during register allocation. The emitted
code uses v1 for the actor and stores zero without another memory read.
Native builds retain the plain clear. Removed both guards at +0x144 and
+0x14C. The 32-byte frame and 209 other primary functions stayed unchanged.

[Direct verifier](../../scripts/verify-actor-selection-direct.py) uses
the Note 2231 models. Fresh IDO matched the linked and US slots. All
5,536 MIPS cases passed, including 1,554 trap prefixes. The seven words
not reached were 84, 87, 88, 89, 111, 112 and 113. Three linked wrappers
passed 216 cases combined. The SDK32 native harness passed 3,961 cases
and 12 negative controls per optimization at -O0, -O2 and -O3. Guest
alias and division trap cases are excluded from native testing.

Private linking reproduced the ELF and binary. Targeted production Make
preserved all 1,475 object hashes, ELF, map, binary and progress CSV.
All 5,919 converted functions matched. The 67,108,864-byte US ROM retained
SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a.

## Register ranking

From conker run python -B ../tools/rank_guards.py --registers to refresh
the [report](5483-register-maps-20270102.csv). Tools commit e3b019a0
distinguishes general and floating-point fields, preserves displacements
and bindings, and requires a consistent one-to-one mapping at ledger
sites. Repeated instruction shapes pair in offset order. This conservative
choice can miss matches. Closed means the affected registers permute
among themselves. A comparison swap can look like a register swap, so
review the class and the full register lifetime before changing C.

The first of 56 candidates was this routine. After adoption, the report
contains 55 candidates with 605 rows. Of these, 41 have no moved sites
and 14 also require scheduling changes. All reported mappings replayed
the expected word and relocation multisets. All 12 ranking tests passed.
The existing default, stack, family and shift reports reproduced exactly.

Separate private screens for func_15189FF0, func_151B70B4, func_15125490,
func_15168B44 and func_15116110 did not produce direct matches. Keep
their guards. The next single-register candidates include the prior stage
in func_15162B28 and the masked neighbor in func_1508B2A8.
