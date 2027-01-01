# Resource allocation argument order

[createExtendedResourceActor](../../conker/src/game/generated_15F680.c#L224)
(`func_1513264C`) now emits 254 of 256 words directly. Keeping the pool
selection and allocation on the same line preserves their sequencing and
lets IDO load the size and pool arguments in retail order at +0xD8 and
+0xDC. The two ID comparisons at +0x224 and +0x23C from
[Note 5325](5325-game-extended-resource-actor-20270101.md) remain guarded.
This reduction earns no additional guard-free credit.

[The verifier](../../scripts/verify-extended-resource-actor.py) now requires
the original argument loads directly and checks both comparison swaps,
37 relocation sites, the full linked slot and 26 calls with their delay slots.
All 30 neighboring compiler bodies and relative relocations stayed fixed.
The guest replay compared 4,096 cases. Native runs reproduced the 14 values
per case at -O0, -O2 and -O3. Four mutations diverged at -O2.

All 1,475 production objects, the ELF, map, binary and progress CSV retained
their previous hashes. The linked recount reported 5,919 matches and zero
differences. The 67,108,864-byte US image retained SHA-1
`4cbadd3c4e0729dec46af64ad018050eada4f47a`.
