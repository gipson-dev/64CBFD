# Extended resource actor guard reduction

[createExtendedResourceActor](../../conker/src/game/generated_15F680.c#L224)
(`func_1513264C`) initializes the 100-link budget inside the lookup branch
before reading the list head. The length calculation reads the descriptor's
three components through the existing struct17 view at +0x34, retaining
the original grouping of the squares.

The compiler produces 252 of 256 words directly, up from 222 in
[Note 5135](5135-game-extended-resource-actor-20261230.md). All 37 relocation
sites match. The [verifier](../../scripts/verify-extended-resource-actor.py)
checks the argument setup exchange at +0xD8 and +0xDC and the ID operand
exchanges at +0x224 and +0x23C. All four guards were already present.
The function remains guarded.

The linked slot and 26 direct calls with their delay slots match retail.
The resource replay compared 4,096 guest cases with simulated providers.
The native builds at -O0, -O2 and -O3 reproduced 14 observations per case.
Four negative controls diverged at -O2. All 30 neighboring compiler bodies
and their relative relocations were unchanged.

All 1,475 production objects, the ELF, map, binary and progress CSV retained
their previous hashes. The linked recount reported 5,919 matches and zero
differences. The 67,108,864-byte US image retained SHA-1
`4cbadd3c4e0729dec46af64ad018050eada4f47a`.
