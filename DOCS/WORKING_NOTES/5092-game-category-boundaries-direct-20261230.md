# Game category boundaries direct match

[buildCategoryHeightBoundaries](../../conker/src/game/translation_units/category_boundaries.c#L12)
now emits all 112 words directly with the retail 96-byte frame and 20
relocation sites. Sequencing the next index, lower bound, upper bound
and midpoint store in one comma expression restores both index registers
and the order of the two stack reads. The earlier two-guard candidate in
[Note 4935](4935-game-category-boundary-pool-20261229.md) reversed those reads.

The [verifier](../../scripts/verify-category-boundaries.py) now requires
zero ledger entries and identical raw and fitted code after validating
the three literals and their six address bindings. It passed 1,354
paired runs over 677 fixtures at two stack phases, all 364 modeled
access cuts, 80 returning caller pairs, 34 backed guest alias cases
and 144 executions across three GNU link maps. Native -O0, -O2 and
UBSan checks passed. Five source mutations were rejected. No upstream
loader, gameplay or hardware exception behavior was tested.

Private padding reproduced the complete B3020 object, including its 72
neighbors. The private link reproduced the ELF. Focused Make retained
all 1,475 object hashes, ELF, map, binary and progress CSV. The complete
US ROM retained SHA-1 `4cbadd3c4e0729dec46af64ad018050eada4f47a`.
The PC port uses separate generated sources. No port or Release files changed.

Private Init trials on `func_10008CE8` and `func_1000B3D4` retained at
least three different words each. No Init changes were installed.
